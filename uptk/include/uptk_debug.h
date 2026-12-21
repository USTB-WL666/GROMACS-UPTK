// UPTK 调试扩展（与平台无关，只用 UPTK 接口；由 gen_layer.py 复制到中间层的 include 目录，uptk.h 末尾自动包含）。
// 用途：在没有任何参照结果的情况下，定位“第一个算出坏值的地方”。两种用法：
//   1. 手工：在主机代码中某个核函数调用之后写 UPTK_CHECK(设备指针, 元素个数, "标签");
//      运行时把设备数组拷回主机，打印 NaN、Inf、绝对值超过 1e30 的个数以及最小值、最大值；
//   2. 自动（运行修复的 autolocate 工具）：用 -DUPTK_DEBUG_TRACK 编译时，UPTKMalloc / UPTKFree 记下每块显存的地址与大小；
//      每个核函数调用之后插入 uptk_debug::check_args("核函数@文件:行", 参数...)，对指向已申请显存的浮点数组逐一检查：
//      第一次出现 NaN / Inf 时打印 UPTK_AUTO FIRST_NONFINITE 并结束程序；最大绝对值比以往暴涨 1000 倍以上时打印 UPTK_AUTO JUMP。
//      检查范围是指针所在的整块显存，程序可能只用了其中一部分：新申请的显存先填满 0xFF，从未写入的元素（每个字节都是 0xFF）
//      单独计为 unwritten，不算坏值（否则没用到的部分中残留的旧数据会被误报为 NaN）。
// 只用于排查，修复完成前须去掉手工插入的检查。
#pragma once
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <map>
#include <string>
#include <type_traits>
#include <vector>

namespace uptk_debug {
template <class T> struct comp { typedef T type; enum { n = 1 }; };
template <> struct comp<float2> { typedef float type; enum { n = 2 }; };
template <> struct comp<float3> { typedef float type; enum { n = 3 }; };
template <> struct comp<float4> { typedef float type; enum { n = 4 }; };
template <> struct comp<double2> { typedef double type; enum { n = 2 }; };
template <> struct comp<double3> { typedef double type; enum { n = 3 }; };
template <> struct comp<double4> { typedef double type; enum { n = 4 }; };
template <> struct comp<int2> { typedef int type; enum { n = 2 }; };
template <> struct comp<int3> { typedef int type; enum { n = 3 }; };
template <> struct comp<int4> { typedef int type; enum { n = 4 }; };
template <> struct comp<uint2> { typedef unsigned type; enum { n = 2 }; };
template <> struct comp<uint3> { typedef unsigned type; enum { n = 3 }; };
template <> struct comp<uint4> { typedef unsigned type; enum { n = 4 }; };

inline unsigned long long& counter() { static unsigned long long c = 0; return c; }
inline std::string& int_args();

// ---------- 手工检查 ----------
template <class T>
inline long long check(const T* dptr, size_t n, const char* label, double limit = 1e30) {
  typedef typename std::remove_cv<T>::type U;
  typedef typename comp<U>::type C;
  const size_t k = (size_t)comp<U>::n;
  unsigned long long id = ++counter();
  if (!dptr || n == 0) {
    std::printf("UPTK_CHECK #%llu %s: 空指针或 0 个元素\n", id, label);
    std::fflush(stdout);
    return 0;
  }
  UPTKDeviceSynchronize();
  UPTKError_t pending = UPTKGetLastError();
  std::vector<U> host(n);
  // Default：按指针自己判断在显存还是主机内存（曾有人把主机变量的地址 &numEntry 传进来，按“从显存拷回”会失败）
  // 中间层只为工程用到的名字生成定义，不一定有 UPTKMemcpyDefault（曾让 AmgX4Foam 中的实验全部编译失败）：
  // 用一定有的 UPTKMemcpyDeviceToHost 得到枚举类型，取 Default 的值 4（CUDA 与 UPTK 的定义相同）
  UPTKError_t e = UPTKMemcpy(host.data(), dptr, n * sizeof(U), static_cast<decltype(UPTKMemcpyDeviceToHost)>(4));
  if (e != UPTKSuccess) {
    UPTKGetLastError();  // 检查自己的失败不能留下错误状态，否则程序后面检查错误的语句会把它当成程序的错误报出来
  }
  if (e != UPTKSuccess || pending != UPTKSuccess) {
    std::printf("UPTK_CHECK #%llu %s: 拷回失败或之前有错误（%s / %s）\n", id, label, UPTKGetErrorString(e), UPTKGetErrorString(pending));
    std::fflush(stdout);
    return -1;
  }
  std::vector<C> v(n * k);
  std::memcpy(v.data(), host.data(), n * sizeof(U));
  long long nan = 0, inf = 0, big = 0, first = -1;
  double mn = 0, mx = 0;
  bool init = false;
  for (size_t i = 0; i < v.size(); ++i) {
    double x = (double)v[i];
    bool bad = false;
    if (std::is_floating_point<C>::value) {
      if (std::isnan(x)) { ++nan; bad = true; }
      else if (std::isinf(x)) { ++inf; bad = true; }
      else if (std::fabs(x) > limit) { ++big; bad = true; }
    }
    if (bad) { if (first < 0) first = (long long)(i / k); continue; }
    if (!init) { mn = mx = x; init = true; }
    if (x < mn) mn = x;
    if (x > mx) mx = x;
  }
  std::printf("UPTK_CHECK #%llu %s: n=%zu nan=%lld inf=%lld big=%lld min=%g max=%g first_bad=%lld\n", id, label, n, nan, inf, big, mn, mx, first);
  std::fflush(stdout);
  return nan + inf + big;
}

// ---------- 自动检查（-DUPTK_DEBUG_TRACK）----------
inline std::map<const char*, size_t>& allocs() { static std::map<const char*, size_t> m; return m; }

// 指针 p 落在哪块已申请的显存中：返回从 p 到这块显存末尾的字节数（不在任何一块中返回 0）
inline size_t bytes_from(const void* p) {
  std::map<const char*, size_t>& m = allocs();
  const char* q = (const char*)p;
  std::map<const char*, size_t>::iterator it = m.upper_bound(q);
  if (it == m.begin()) return 0;
  --it;
  return (q < it->first + it->second) ? (size_t)(it->first + it->second - q) : 0;
}

struct Site { double max_abs; unsigned long long calls; };
inline std::map<std::string, Site>& sites() { static std::map<std::string, Site> s; return s; }
inline int& jumps_printed() { static int j = 0; return j; }

// 只检查浮点数组：整数数组没有 NaN 这种明确的坏值；结构体数组、指针数组不知道内部布局。编译期分派，其他类型不生成检查代码
template <class T>
inline void check_ptr_impl(const char*, int, const T*, std::false_type) {}
template <class T>
inline void check_ptr_impl(const char* label, int idx, const T* p, std::true_type);
template <class T>
inline void check_ptr(const char* label, int idx, const T* p) {
  typedef typename std::remove_cv<T>::type U;
  check_ptr_impl(label, idx, p, std::integral_constant<bool, std::is_floating_point<typename comp<U>::type>::value>());
}

template <class T>
inline void check_ptr_impl(const char* label, int idx, const T* p, std::true_type) {
  typedef typename std::remove_cv<T>::type U;
  typedef typename comp<U>::type C;
  if (!p) return;
  size_t bytes = bytes_from(p);
  size_t n = bytes / sizeof(U);
  if (n == 0) return;
  char key0[600];
  std::snprintf(key0, sizeof(key0), "%s#%d", label, idx);
  std::map<std::string, Site>::iterator found = sites().find(key0);
  if (found != sites().end() && found->second.calls >= 400) {  // 每个检查点只查前 400 次调用：问题多出现在前面，全程检查太慢
    found->second.calls++;
    return;
  }
  if (n > ((size_t)1 << 24)) n = (size_t)1 << 24;
  std::vector<U> host(n);
  if (UPTKMemcpy(host.data(), p, n * sizeof(U), UPTKMemcpyDeviceToHost) != UPTKSuccess) return;
  const C* v = (const C*)host.data();
  size_t m = n * (size_t)comp<U>::n;
  long long nan = 0, inf = 0, first = -1, unwritten = 0;
  double mx = 0;
  long long mx_at = -1;  // 最大绝对值所在的元素下标：与程序实际用到的元素个数比较，可看出是否在没用到的部分
  C fill;
  std::memset(&fill, 0xFF, sizeof(C));
  for (size_t i = 0; i < m; ++i) {
    if (std::memcmp(&v[i], &fill, sizeof(C)) == 0) { ++unwritten; continue; }  // 申请后从未写入（tracked_malloc 填的 0xFF）
    double x = (double)v[i];
    if (std::isnan(x)) { ++nan; if (first < 0) first = (long long)(i / comp<U>::n); }
    else if (std::isinf(x)) { ++inf; if (first < 0) first = (long long)(i / comp<U>::n); }
    else if (std::fabs(x) > mx) { mx = std::fabs(x); mx_at = (long long)(i / comp<U>::n); }
  }
  char key[600];
  std::snprintf(key, sizeof(key), "%s#%d", label, idx);
  std::map<std::string, Site>& ss = sites();
  bool fresh = ss.find(key) == ss.end();
  Site& s = ss[key];
  if (fresh) { s.max_abs = mx; s.calls = 0; }
  s.calls++;
  unsigned long long seq = ++counter();
  if (nan || inf) {
    std::printf("UPTK_AUTO FIRST_NONFINITE seq=%llu site=%s arg=%d call=%llu n=%zu nan=%lld inf=%lld first_index=%lld unwritten=%lld max_abs_before=%g int_args=%s\n",
                seq, label, idx, s.calls, n, nan, inf, first, unwritten / (long long)comp<U>::n, s.max_abs, int_args().c_str());
    std::fflush(stdout);
    std::exit(97);
  }
  if (s.calls > 3 && mx > 1000.0 * (s.max_abs > 1e-30 ? s.max_abs : 1e-30) && mx > 1e-6 && jumps_printed() < 30) {
    ++jumps_printed();
    std::printf("UPTK_AUTO JUMP seq=%llu site=%s arg=%d call=%llu n=%zu max_abs=%g at_index=%lld previous_max_abs=%g int_args=%s\n", seq, label, idx, s.calls, n, mx, mx_at, s.max_abs,
                int_args().c_str());
    std::fflush(stdout);
  }
  if (mx > s.max_abs) s.max_abs = mx;
  if (s.calls <= 2) {
    std::printf("UPTK_AUTO SEEN seq=%llu site=%s arg=%d call=%llu n=%zu unwritten=%lld max_abs=%g\n", seq, label, idx, s.calls, n,
                unwritten / (long long)comp<U>::n, mx);
    std::fflush(stdout);
  }
}

template <class T> inline void arg(const char*, int, const T&) {}  // 非指针参数：不检查
template <class T> inline void arg(const char* label, int idx, T* const& p) { check_ptr(label, idx, (const T*)p); }
inline void arg(const char*, int, void* const&) {}                   // 类型不明的指针：不检查
inline void arg(const char*, int, const void* const&) {}

// 这次调用的整数参数（下标:值），随 JUMP / FIRST_NONFINITE 一起打印：其中常有元素个数（如 n、np），可与坏值的下标比较
inline std::string& int_args() { static std::string s; return s; }
template <class T> inline void collect_int(int idx, const T& v, std::true_type) {
  char b[64];
  std::snprintf(b, sizeof(b), "%s%d:%lld", int_args().empty() ? "" : ",", idx, (long long)v);
  int_args() += b;
}
template <class T> inline void collect_int(int, const T&, std::false_type) {}

template <class... A>
inline void check_args(const char* label, const A&... a) {
  int_args().clear();
  {
    int j = 0;
    (void)std::initializer_list<int>{(collect_int(j++, a, std::integral_constant<bool, std::is_integral<A>::value>()), 0)...};
  }
  UPTKDeviceSynchronize();
  if (UPTKGetLastError() != UPTKSuccess) {
    std::printf("UPTK_AUTO LAUNCH_ERROR site=%s\n", label);
    std::fflush(stdout);
  }
  int i = 0;
  (void)std::initializer_list<int>{(arg(label, i++, a), 0)...};
}

#ifdef UPTK_DEBUG_TRACK
template <class T> inline UPTKError_t tracked_malloc(T** p, size_t s) {
  UPTKError_t e = UPTKMalloc((void**)p, s);
  if (e == UPTKSuccess && p && *p) {
    allocs()[(const char*)(*p)] = s;
    UPTKMemset(*p, 0xFF, s);  // 填满 0xFF：检查时能把“申请后从未写入”的元素与算出的 NaN 区分开（0xFF 按浮点读是 NaN）
  }
  return e;
}
inline UPTKError_t tracked_free(void* p) {
  allocs().erase((const char*)p);
  return UPTKFree(p);
}
#endif
}  // namespace uptk_debug

#define UPTK_CHECK(ptr, n, label) uptk_debug::check((ptr), (size_t)(n), (label))
#ifdef UPTK_DEBUG_TRACK
#define UPTKMalloc(p, s) uptk_debug::tracked_malloc((p), (s))
#define UPTKFree(p) uptk_debug::tracked_free(p)
#endif
