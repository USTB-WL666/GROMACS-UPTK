// 自动生成：UPTK 中间层 沐曦 曦云 C500（MACA 3.5.3） 后端。生成工具 tools/gen_layer.py，请勿手工修改。
// 每个对应关系都只是候选，须经验证；验证结果见迁移报告。
#pragma once

// ---- 设备代码一遍的架构号（对应 nvcc 的 __CUDA_ARCH__；取值为工程交给 nvcc 的架构，见 cuda_defaults.uptk_defines）----
#if defined(__MACA_ARCH__) && defined(__UPTK_ARCH_DEVICE__) && !defined(__UPTK_ARCH__)
#define __UPTK_ARCH__ __UPTK_ARCH_DEVICE__
#endif

// ---- 平台配置中的宏（只在中间层内部生效，工程无需感知）----
#ifdef __cplusplus
#include <mc_runtime.h>
#include <mcComplex.h>
#include <mcfft.h>

// ---- 版本号 ----
// 版本号按本平台的实际能力确定（CUDA 编号）：所有版本判断的新写法分支都能满足，取名字目录对应的 CUDA 版本
#define UPTKRT_VERSION 12060
#define UPTK_VERSION 12060

// ---- 类型 ----
using UPTKdevice = MCdevice;  // CUdevice → MCdevice（前缀规则）
using UPTKdevice_attribute = MCdevice_attribute;  // CUdevice_attribute → MCdevice_attribute（前缀规则）
using UPTKdeviceptr = MCdeviceptr;  // CUdeviceptr → MCdeviceptr（前缀规则）
using UPTKfunction = MCfunction;  // CUfunction → MCfunction（前缀规则）
using UPTKjit_option = mcJitOption;  // CUjit_option → mcJitOption（签名对齐（2 个函数的同位置参数））
using UPTKmodule = MCmodule;  // CUmodule → MCmodule（前缀规则）
using UPTKresult = mcError_t;  // CUresult → mcError_t（签名对齐（203 个函数的同位置参数））
using UPTKComplex = mcComplex;  // cuComplex → mcComplex（前缀规则）
using UPTKFloatComplex = mcFloatComplex;  // cuFloatComplex → mcFloatComplex（前缀规则）
using UPTKChannelFormatDesc = mcChannelFormatDesc;  // cudaChannelFormatDesc → mcChannelFormatDesc（前缀规则）
using UPTKChannelFormatKind = mcChannelFormatKind;  // cudaChannelFormatKind → mcChannelFormatKind（前缀规则）
using UPTKDeviceProp = mcDeviceProp_t;  // cudaDeviceProp → mcDeviceProp_t（签名对齐（1 个函数的同位置参数））
using UPTKError_t = mcError_t;  // cudaError_t → mcError_t（前缀规则）
using UPTKEvent_t = mcEvent_t;  // cudaEvent_t → mcEvent_t（前缀规则）
using UPTKFuncAttributes = mcFuncAttributes;  // cudaFuncAttributes → mcFuncAttributes（前缀规则）
using UPTKFuncCache = mcFuncCache_t;  // cudaFuncCache → mcFuncCache_t（签名对齐（3 个函数的同位置参数））
using UPTKGraphExecUpdateResult = mcGraphExecUpdateResult;  // cudaGraphExecUpdateResult → mcGraphExecUpdateResult（前缀规则）
using UPTKGraphExecUpdateResultInfo = mcGraphExecUpdateResultInfo;  // cudaGraphExecUpdateResultInfo → mcGraphExecUpdateResultInfo（前缀规则）
using UPTKGraphExec_t = mcGraphExec_t;  // cudaGraphExec_t → mcGraphExec_t（前缀规则）
using UPTKGraphNode_t = mcGraphNode_t;  // cudaGraphNode_t → mcGraphNode_t（前缀规则）
using UPTKGraph_t = mcGraph_t;  // cudaGraph_t → mcGraph_t（前缀规则）
using UPTKMemcpyKind = mcMemcpyKind;  // cudaMemcpyKind → mcMemcpyKind（前缀规则）
using UPTKMemoryType = mcMemoryType;  // cudaMemoryType → mcMemoryType（前缀规则）
using UPTKPointerAttributes = mcPointerAttribute_t;  // cudaPointerAttributes → mcPointerAttribute_t（签名对齐（1 个函数的同位置参数））
using UPTKResourceDesc = mcResourceDesc;  // cudaResourceDesc → mcResourceDesc（前缀规则）
using UPTKResourceViewDesc = mcResourceViewDesc;  // cudaResourceViewDesc → mcResourceViewDesc（前缀规则）
using UPTKStreamCaptureMode = mcStreamCaptureMode;  // cudaStreamCaptureMode → mcStreamCaptureMode（前缀规则）
using UPTKStream_t = mcStream_t;  // cudaStream_t → mcStream_t（前缀规则）
using UPTKTextureAddressMode = mcTextureAddressMode;  // cudaTextureAddressMode → mcTextureAddressMode（前缀规则）
using UPTKTextureDesc = mcTextureDesc;  // cudaTextureDesc → mcTextureDesc（前缀规则）
using UPTKTextureFilterMode = mcTextureFilterMode;  // cudaTextureFilterMode → mcTextureFilterMode（前缀规则）
using UPTKTextureObject_t = mcTextureObject_t;  // cudaTextureObject_t → mcTextureObject_t（前缀规则）
using UPTKTextureReadMode = mcTextureReadMode;  // cudaTextureReadMode → mcTextureReadMode（前缀规则）
using UPTKfftComplex = mcfftComplex;  // cufftComplex → mcfftComplex（前缀规则）
using UPTKfftHandle = mcfftHandle;  // cufftHandle → mcfftHandle（前缀规则）
using UPTKfftReal = mcfftReal;  // cufftReal → mcfftReal（前缀规则）
using UPTKfftResult = mcfftResult;  // cufftResult → mcfftResult（前缀规则）
using UPTKfftResult_t = mcfftResult_t;  // cufftResult_t → mcfftResult_t（前缀规则）
using UPTKfftType = mcfftType;  // cufftType → mcfftType（前缀规则）
using UPTKuuid_st = MCuuid_st;  // CUuuid_st → MCuuid_st（前缀规则）

// ---- UPTK 自有类型（按 CUDA 定义生成：平台类型接口不一致或平台没有对应类型）----
// 布局相同的类型在函数边界按位转换（大小须相同）
template <class To, class From> static inline __host__ __device__ To uptk_bitcast(const From &f) {
    static_assert(sizeof(To) == sizeof(From), "UPTK: 布局不同的类型不能按位转换");
    To t; __builtin_memcpy(&t, &f, sizeof(To)); return t;
}

using UPTKUUID_t = UPTKuuid_st;  // cudaUUID_t → CUuuid_st（CUDA 中为 typedef，跟随）

using UPTKtxStringHandle_t = struct UPTKtxStringHandle *;  // nvtxStringHandle_t：平台没有对应，按 CUDA 的定义

// nvtxMessageValue_t：平台没有对应类型，CUDA 中是纯数据结构
union alignas(8) UPTKtxMessageValue_t { const char * ascii; const wchar_t * unicode; UPTKtxStringHandle_t registered; };
static_assert(sizeof(UPTKtxMessageValue_t) == 8, "UPTKtxMessageValue_t 的大小须与 CUDA 相同");

// nvtxEventAttributes_v2：平台没有对应类型，CUDA 中是纯数据结构
struct alignas(8) UPTKtxEventAttributes_v2 { uint16_t version; uint16_t size; uint32_t category; int32_t colorType; uint32_t color; int32_t payloadType; int32_t reserved0; union { uint64_t ullValue; int64_t llValue; double dValue; uint32_t uiValue; int32_t iValue; float fValue; } payload; int32_t messageType; UPTKtxMessageValue_t message; };
static_assert(sizeof(UPTKtxEventAttributes_v2) == 48, "UPTKtxEventAttributes_v2 的大小须与 CUDA 相同");

using UPTKtxEventAttributes_t = UPTKtxEventAttributes_v2;  // nvtxEventAttributes_t → nvtxEventAttributes_v2（CUDA 中为 typedef，跟随）


// ---- 字段转换函数（布局不同的自有类型与平台类型之间，见 type_maps.json）----

// ---- 枚举值 ----
static constexpr auto UPTK_SUCCESS = MCFFT_SUCCESS;  // CUDA_SUCCESS → MCFFT_SUCCESS（相似名字（种类相同、签名形状一致，相似度最高））
static constexpr auto UPTKFFT_C2R = MCFFT_C2R;  // CUFFT_C2R → MCFFT_C2R（前缀规则）
static constexpr auto UPTKFFT_R2C = MCFFT_R2C;  // CUFFT_R2C → MCFFT_R2C（前缀规则）
static constexpr auto UPTKFFT_SUCCESS = MCFFT_SUCCESS;  // CUFFT_SUCCESS → MCFFT_SUCCESS（前缀规则）
static constexpr auto UPTK_DEVICE_ATTRIBUTE_MAX_THREADS_PER_BLOCK = MC_FUNC_ATTRIBUTE_MAX_THREADS_PER_BLOCK;  // CU_DEVICE_ATTRIBUTE_MAX_THREADS_PER_BLOCK → MC_FUNC_ATTRIBUTE_MAX_THREADS_PER_BLOCK（相似名字（种类相同、签名形状一致，相似度最高））
static constexpr auto UPTK_FUNC_ATTRIBUTE_MAX_DYNAMIC_SHARED_SIZE_BYTES = MC_FUNC_ATTRIBUTE_MAX_DYNAMIC_SHARED_SIZE_BYTES;  // CU_FUNC_ATTRIBUTE_MAX_DYNAMIC_SHARED_SIZE_BYTES → MC_FUNC_ATTRIBUTE_MAX_DYNAMIC_SHARED_SIZE_BYTES（前缀规则）
static constexpr auto UPTKErrorGraphExecUpdateFailure = mcErrorGraphExecUpdateFailure;  // cudaErrorGraphExecUpdateFailure → mcErrorGraphExecUpdateFailure（前缀规则）
static constexpr auto UPTKErrorInvalidDevice = mcErrorInvalidDevice;  // cudaErrorInvalidDevice → mcErrorInvalidDevice（前缀规则）
static constexpr auto UPTKErrorInvalidDeviceFunction = mcErrorInvalidDeviceFunction;  // cudaErrorInvalidDeviceFunction → mcErrorInvalidDeviceFunction（前缀规则）
static constexpr auto UPTKErrorInvalidResourceHandle = mcErrorInvalidResourceHandle;  // cudaErrorInvalidResourceHandle → mcErrorInvalidResourceHandle（前缀规则）
static constexpr auto UPTKErrorInvalidValue = mcErrorInvalidValue;  // cudaErrorInvalidValue → mcErrorInvalidValue（前缀规则）
static constexpr auto UPTKErrorNotReady = mcErrorNotReady;  // cudaErrorNotReady → mcErrorNotReady（前缀规则）
static constexpr auto UPTKErrorPeerAccessAlreadyEnabled = mcErrorPeerAccessAlreadyEnabled;  // cudaErrorPeerAccessAlreadyEnabled → mcErrorPeerAccessAlreadyEnabled（前缀规则）
static constexpr auto UPTKFuncCachePreferEqual = mcFuncCachePreferEqual;  // cudaFuncCachePreferEqual → mcFuncCachePreferEqual（前缀规则）
static constexpr auto UPTKGraphExecUpdateErrorTopologyChanged = mcGraphExecUpdateErrorTopologyChanged;  // cudaGraphExecUpdateErrorTopologyChanged → mcGraphExecUpdateErrorTopologyChanged（前缀规则）
static constexpr auto UPTKGraphInstantiateFlagUseNodePriority = mcGraphInstantiateFlagUseNodePriority;  // cudaGraphInstantiateFlagUseNodePriority → mcGraphInstantiateFlagUseNodePriority（前缀规则）
static constexpr auto UPTKMemcpyDefault = mcMemcpyDefault;  // cudaMemcpyDefault → mcMemcpyDefault（前缀规则）
static constexpr auto UPTKMemcpyDeviceToDevice = mcMemcpyDeviceToDevice;  // cudaMemcpyDeviceToDevice → mcMemcpyDeviceToDevice（前缀规则）
static constexpr auto UPTKMemcpyDeviceToHost = mcMemcpyDeviceToHost;  // cudaMemcpyDeviceToHost → mcMemcpyDeviceToHost（前缀规则）
static constexpr auto UPTKMemcpyHostToDevice = mcMemcpyHostToDevice;  // cudaMemcpyHostToDevice → mcMemcpyHostToDevice（前缀规则）
static constexpr auto UPTKMemoryTypeHost = mcMemoryTypeHost;  // cudaMemoryTypeHost → mcMemoryTypeHost（前缀规则）
static constexpr auto UPTKReadModeElementType = mcReadModeElementType;  // cudaReadModeElementType → mcReadModeElementType（前缀规则）
static constexpr auto UPTKResourceTypeLinear = mcResourceTypeLinear;  // cudaResourceTypeLinear → mcResourceTypeLinear（前缀规则）
static constexpr auto UPTKStreamCaptureModeGlobal = mcStreamCaptureModeGlobal;  // cudaStreamCaptureModeGlobal → mcStreamCaptureModeGlobal（前缀规则）
static constexpr auto UPTKSuccess = mcSuccess;  // cudaSuccess → mcSuccess（前缀规则）

// ---- 宏 ----
#define UPTKRT_PI_F 3.141592654F  // CUDART_PI_F：平台没有对应，按 CUDA 的定义（与平台无关的常量表达式）
#define UPTKFFT_FORWARD MCFFT_FORWARD  // CUFFT_FORWARD → MCFFT_FORWARD（前缀规则）
#define UPTKFFT_INVERSE MCFFT_INVERSE  // CUFFT_INVERSE → MCFFT_INVERSE（前缀规则）
#define UPTKFFT_VERSION MCFFT_VERSION  // CUFFT_VERSION → MCFFT_VERSION（前缀规则）
#define UPTKTX_EVENT_ATTRIB_STRUCT_SIZE ( ( uint16_t ) ( sizeof ( UPTKtxEventAttributes_t ) ) )  // NVTX_EVENT_ATTRIB_STRUCT_SIZE：平台没有对应，按 CUDA 的定义（与平台无关的常量表达式）
#define UPTKTX_VERSION MCFFT_VERSION  // NVTX_VERSION → MCFFT_VERSION（相似名字（种类相同、签名形状一致，相似度最高））
#define UPTKMemcpyHtoD mcMemcpyHtoD  // cuMemcpyHtoD → mcMemcpyHtoD（前缀规则）
#define UPTKModuleGetGlobal mcModuleGetGlobal  // cuModuleGetGlobal → mcModuleGetGlobal（前缀规则）
#define UPTKEventDefault mcEventDefault  // cudaEventDefault → mcEventDefault（前缀规则）
#define UPTKEventDisableTiming mcEventDisableTiming  // cudaEventDisableTiming → mcEventDisableTiming（前缀规则）
#define UPTKEventRecordExternal mcEventRecordExternal  // cudaEventRecordExternal → mcEventRecordExternal（前缀规则）
#define UPTKEventWaitExternal mcEventWaitExternal  // cudaEventWaitExternal → mcEventWaitExternal（前缀规则）
#define UPTKGetDeviceProperties mcGetDeviceProperties  // cudaGetDeviceProperties → mcGetDeviceProperties（前缀规则）
#define UPTKHostAllocDefault 0x00  // cudaHostAllocDefault：平台没有对应，按 CUDA 的定义（与平台无关的常量表达式）
#define UPTKStreamDefault mcStreamDefault  // cudaStreamDefault → mcStreamDefault（前缀规则）

// ---- 内联函数（宏转发）----

// ---- 函数 ----
// cuDeviceGetAttribute → mcDeviceGetAttribute（前缀规则）
static inline UPTKresult UPTKDeviceGetAttribute(int * pi, UPTKdevice_attribute attrib, UPTKdevice dev) { return mcDeviceGetAttribute(pi, static_cast<mcDeviceAttribute_t>(attrib), dev); }
// cuModuleGetFunction → mcModuleGetFunction（前缀规则）
static inline UPTKresult UPTKModuleGetFunction(UPTKfunction * hfunc, UPTKmodule hmod, const char * name) { return mcModuleGetFunction(hfunc, hmod, name); }
// cuModuleLoadDataEx → mcModuleLoadDataEx（前缀规则）
static inline UPTKresult UPTKModuleLoadDataEx(UPTKmodule * module, const void * image, unsigned int numOptions, UPTKjit_option * options, void ** optionValues) { return mcModuleLoadDataEx(module, image, numOptions, options, optionValues); }
// cuModuleUnload → mcModuleUnload（前缀规则）
static inline UPTKresult UPTKModuleUnload(UPTKmodule hmod) { return mcModuleUnload(hmod); }
// cudaCreateChannelDesc → mcCreateChannelDesc（前缀规则）
static inline UPTKChannelFormatDesc UPTKCreateChannelDesc(int x, int y, int z, int w, UPTKChannelFormatKind f) { return mcCreateChannelDesc(x, y, z, w, f); }
// cudaCreateTextureObject → mcCreateTextureObject（前缀规则）
static inline UPTKError_t UPTKCreateTextureObject(UPTKTextureObject_t * pTexObject, const UPTKResourceDesc * pResDesc, const UPTKTextureDesc * pTexDesc, const UPTKResourceViewDesc * pResViewDesc) { return mcCreateTextureObject(pTexObject, pResDesc, pTexDesc, pResViewDesc); }
// cudaDestroyTextureObject → mcDestroyTextureObject（前缀规则）
static inline UPTKError_t UPTKDestroyTextureObject(UPTKTextureObject_t texObject) { return mcDestroyTextureObject(texObject); }
// cudaDeviceCanAccessPeer → mcDeviceCanAccessPeer（前缀规则）
static inline UPTKError_t UPTKDeviceCanAccessPeer(int * canAccessPeer, int device, int peerDevice) { return mcDeviceCanAccessPeer(canAccessPeer, device, peerDevice); }
// cudaDeviceEnablePeerAccess → mcDeviceEnablePeerAccess（前缀规则）
static inline UPTKError_t UPTKDeviceEnablePeerAccess(int peerDevice, unsigned int flags) { return mcDeviceEnablePeerAccess(peerDevice, flags); }
// cudaDeviceGetStreamPriorityRange → mcDeviceGetStreamPriorityRange（前缀规则）
static inline UPTKError_t UPTKDeviceGetStreamPriorityRange(int * leastPriority, int * greatestPriority) { return mcDeviceGetStreamPriorityRange(leastPriority, greatestPriority); }
// cudaDeviceReset → mcDeviceReset（前缀规则）
static inline UPTKError_t UPTKDeviceReset() { return mcDeviceReset(); }
// cudaDeviceSynchronize → mcDeviceSynchronize（前缀规则）
static inline UPTKError_t UPTKDeviceSynchronize() { return mcDeviceSynchronize(); }
// cudaDriverGetVersion → mcDriverGetVersion（前缀规则）
static inline UPTKError_t UPTKDriverGetVersion(int * driverVersion) { return mcDriverGetVersion(driverVersion); }
// cudaEventCreate → mcEventCreate（前缀规则）
static inline UPTKError_t UPTKEventCreate(UPTKEvent_t * event) { return mcEventCreate(event); }
// cudaEventCreateWithFlags → mcEventCreateWithFlags（前缀规则）
static inline UPTKError_t UPTKEventCreateWithFlags(UPTKEvent_t * event, unsigned int flags) { return mcEventCreateWithFlags(event, flags); }
// cudaEventDestroy → mcEventDestroy（前缀规则）
static inline UPTKError_t UPTKEventDestroy(UPTKEvent_t event) { return mcEventDestroy(event); }
// cudaEventElapsedTime → mcEventElapsedTime（前缀规则）
static inline UPTKError_t UPTKEventElapsedTime(float * ms, UPTKEvent_t start, UPTKEvent_t end) { return mcEventElapsedTime(ms, start, end); }
// cudaEventQuery → mcEventQuery（前缀规则）
static inline UPTKError_t UPTKEventQuery(UPTKEvent_t event) { return mcEventQuery(event); }
// cudaEventRecord → mcEventRecord（前缀规则）
static inline UPTKError_t UPTKEventRecord(UPTKEvent_t event, UPTKStream_t stream = 0) { return mcEventRecord(event, stream); }
// cudaEventRecordWithFlags → mcEventRecordWithFlags（前缀规则）
static inline UPTKError_t UPTKEventRecordWithFlags(UPTKEvent_t event, UPTKStream_t stream = 0, unsigned int flags = 0) { return mcEventRecordWithFlags(event, stream, flags); }
// cudaEventSynchronize → mcEventSynchronize（前缀规则）
static inline UPTKError_t UPTKEventSynchronize(UPTKEvent_t event) { return mcEventSynchronize(event); }
// cudaFree → mcFree（前缀规则）
static inline UPTKError_t UPTKFree(void * devPtr) { return mcFree(devPtr); }
// cudaFreeHost → mcFreeHost（前缀规则）
static inline UPTKError_t UPTKFreeHost(void * ptr) { return mcFreeHost(ptr); }
// cudaFuncGetAttributes → mcFuncGetAttributes（前缀规则）
static inline UPTKError_t UPTKFuncGetAttributes(UPTKFuncAttributes * attr, const void * func) { return mcFuncGetAttributes(attr, func); }
// cudaFuncGetAttributes<T> 的 C++ 模板重载（CUDA 头文件中有，按规则生成）
template <class T> static inline UPTKError_t UPTKFuncGetAttributes(UPTKFuncAttributes * attr, T * entry) { return UPTKFuncGetAttributes(attr, (const void *)entry); }
// cudaFuncSetCacheConfig → mcFuncSetCacheConfig（前缀规则）
static inline UPTKError_t UPTKFuncSetCacheConfig(const void * func, UPTKFuncCache cacheConfig) { return mcFuncSetCacheConfig(func, cacheConfig); }
// cudaFuncSetCacheConfig<T> 的 C++ 模板重载（CUDA 头文件中有，按规则生成）
template <class T> static inline UPTKError_t UPTKFuncSetCacheConfig(T * func, UPTKFuncCache cacheConfig) { return UPTKFuncSetCacheConfig((const void *)func, cacheConfig); }
// cudaGetDevice → mcGetDevice（前缀规则）
static inline UPTKError_t UPTKGetDevice(int * device) { return mcGetDevice(device); }
// cudaGetDeviceCount → mcGetDeviceCount（前缀规则）
static inline UPTKError_t UPTKGetDeviceCount(int * count) { return mcGetDeviceCount(count); }
// cudaGetErrorName → mcGetErrorName（前缀规则）
static inline const char * UPTKGetErrorName(UPTKError_t error) { return mcGetErrorName(error); }
// cudaGetErrorString → mcGetErrorString（前缀规则）
static inline const char * UPTKGetErrorString(UPTKError_t error) { return mcGetErrorString(error); }
// cudaGetLastError → mcGetLastError（前缀规则）
static inline UPTKError_t UPTKGetLastError() { return mcGetLastError(); }
// cudaGraphDestroy → mcGraphDestroy（前缀规则）
static inline UPTKError_t UPTKGraphDestroy(UPTKGraph_t graph) { return mcGraphDestroy(graph); }
// cudaGraphExecDestroy → mcGraphExecDestroy（前缀规则）
static inline UPTKError_t UPTKGraphExecDestroy(UPTKGraphExec_t graphExec) { return mcGraphExecDestroy(graphExec); }
// cudaGraphExecUpdate → mcGraphExecUpdate（前缀规则）
static inline UPTKError_t UPTKGraphExecUpdate(UPTKGraphExec_t hGraphExec, UPTKGraph_t hGraph, UPTKGraphExecUpdateResultInfo * resultInfo) { if (!resultInfo) return mcErrorInvalidValue; *resultInfo = {}; return mcGraphExecUpdate(hGraphExec, hGraph, &resultInfo->errorNode, &resultInfo->result); }
// cudaGraphInstantiate → mcGraphInstantiate（前缀规则）
static inline UPTKError_t UPTKGraphInstantiate(UPTKGraphExec_t * pGraphExec, UPTKGraph_t graph, unsigned long long flags = 0) { return mcGraphInstantiateWithFlags(pGraphExec, graph, flags); }
// cudaGraphLaunch → mcGraphLaunch（前缀规则）
static inline UPTKError_t UPTKGraphLaunch(UPTKGraphExec_t graphExec, UPTKStream_t stream) { return mcGraphLaunch(graphExec, stream); }
// cudaLaunchKernel → mcLaunchKernel（前缀规则）
static inline UPTKError_t UPTKLaunchKernel(const void * func, dim3 gridDim, dim3 blockDim, void ** args, size_t sharedMem, UPTKStream_t stream) { return mcLaunchKernel(func, gridDim, blockDim, args, sharedMem, stream); }
// cudaLaunchKernel<T> 的 C++ 模板重载（CUDA 头文件中有，按规则生成）
template <class T> static inline UPTKError_t UPTKLaunchKernel(T * func, dim3 gridDim, dim3 blockDim, void ** args, size_t sharedMem = 0, UPTKStream_t stream = 0) { return UPTKLaunchKernel((const void *)func, gridDim, blockDim, args, sharedMem, stream); }
// cudaMalloc → mcMalloc（前缀规则）
static inline UPTKError_t UPTKMalloc(void ** devPtr, size_t size) { return mcMalloc(devPtr, size); }
// cudaMalloc<T> 的 C++ 模板重载（CUDA 头文件中有，按规则生成）
template <class T> static inline UPTKError_t UPTKMalloc(T ** devPtr, size_t size) { return UPTKMalloc((void **)devPtr, size); }
// cudaMallocHost → mcMallocHost（前缀规则）
static inline UPTKError_t UPTKMallocHost(void ** ptr, size_t size) { return mcMallocHost(ptr, size); }
// cudaMemcpy → mcMemcpy（前缀规则）
static inline UPTKError_t UPTKMemcpy(void * dst, const void * src, size_t count, UPTKMemcpyKind kind) { return mcMemcpy(dst, src, count, kind); }
// cudaMemcpyAsync → mcMemcpyAsync（前缀规则）
static inline UPTKError_t UPTKMemcpyAsync(void * dst, const void * src, size_t count, UPTKMemcpyKind kind, UPTKStream_t stream = 0) { return mcMemcpyAsync(dst, src, count, kind, stream); }
// cudaMemset → mcMemset（前缀规则）
static inline UPTKError_t UPTKMemset(void * devPtr, int value, size_t count) { return mcMemset(devPtr, value, count); }
// cudaMemsetAsync → mcMemsetAsync（前缀规则）
static inline UPTKError_t UPTKMemsetAsync(void * devPtr, int value, size_t count, UPTKStream_t stream = 0) { return mcMemsetAsync(devPtr, value, count, stream); }
// cudaPeekAtLastError → mcPeekAtLastError（前缀规则）
static inline UPTKError_t UPTKPeekAtLastError() { return mcPeekAtLastError(); }
// cudaPointerGetAttributes → mcPointerGetAttributes（前缀规则）
static inline UPTKError_t UPTKPointerGetAttributes(UPTKPointerAttributes * attributes, const void * ptr) { return mcPointerGetAttributes(attributes, ptr); }
// cudaRuntimeGetVersion → mcRuntimeGetVersion（前缀规则）
static inline UPTKError_t UPTKRuntimeGetVersion(int * runtimeVersion) { return mcRuntimeGetVersion(runtimeVersion); }
// cudaSetDevice → mcSetDevice（前缀规则）
static inline UPTKError_t UPTKSetDevice(int device) { return mcSetDevice(device); }
// cudaStreamBeginCapture → mcStreamBeginCapture（前缀规则）
static inline UPTKError_t UPTKStreamBeginCapture(UPTKStream_t stream, UPTKStreamCaptureMode mode) { return mcStreamBeginCapture(stream, mode); }
// cudaStreamCreate → mcStreamCreate（前缀规则）
static inline UPTKError_t UPTKStreamCreate(UPTKStream_t * pStream) { return mcStreamCreate(pStream); }
// cudaStreamCreateWithPriority → mcStreamCreateWithPriority（前缀规则）
static inline UPTKError_t UPTKStreamCreateWithPriority(UPTKStream_t * pStream, unsigned int flags, int priority) { return mcStreamCreateWithPriority(pStream, flags, priority); }
// cudaStreamDestroy → mcStreamDestroy（前缀规则）
static inline UPTKError_t UPTKStreamDestroy(UPTKStream_t stream) { return mcStreamDestroy(stream); }
// cudaStreamEndCapture → mcStreamEndCapture（前缀规则）
static inline UPTKError_t UPTKStreamEndCapture(UPTKStream_t stream, UPTKGraph_t * pGraph) { return mcStreamEndCapture(stream, pGraph); }
// cudaStreamQuery → mcStreamQuery（前缀规则）
static inline UPTKError_t UPTKStreamQuery(UPTKStream_t stream) { return mcStreamQuery(stream); }
// cudaStreamSynchronize → mcStreamSynchronize（前缀规则）
static inline UPTKError_t UPTKStreamSynchronize(UPTKStream_t stream) { return mcStreamSynchronize(stream); }
// cudaStreamWaitEvent → mcStreamWaitEvent（前缀规则）
static inline UPTKError_t UPTKStreamWaitEvent(UPTKStream_t stream, UPTKEvent_t event, unsigned int flags = 0) { return mcStreamWaitEvent(stream, event, flags); }
// cufftCreate → mcfftCreate（前缀规则）
static inline UPTKfftResult UPTKfftCreate(UPTKfftHandle * handle) { return mcfftCreate(handle); }
// cufftDestroy → mcfftDestroy（前缀规则）
static inline UPTKfftResult UPTKfftDestroy(UPTKfftHandle plan) { return mcfftDestroy(plan); }
// cufftExecC2R → mcfftExecC2R（前缀规则）
static inline UPTKfftResult UPTKfftExecC2R(UPTKfftHandle plan, UPTKfftComplex * idata, UPTKfftReal * odata) { return mcfftExecC2R(plan, idata, odata); }
// cufftExecR2C → mcfftExecR2C（前缀规则）
static inline UPTKfftResult UPTKfftExecR2C(UPTKfftHandle plan, UPTKfftReal * idata, UPTKfftComplex * odata) { return mcfftExecR2C(plan, idata, odata); }
// cufftMakePlan3d → mcfftMakePlan3d（前缀规则）
static inline UPTKfftResult UPTKfftMakePlan3d(UPTKfftHandle plan, int nx, int ny, int nz, UPTKfftType type, size_t * workSize) { return mcfftMakePlan3d(plan, nx, ny, nz, type, workSize); }
// cufftPlanMany → mcfftPlanMany（前缀规则）
static inline UPTKfftResult UPTKfftPlanMany(UPTKfftHandle * plan, int rank, int * n, int * inembed, int istride, int idist, int * onembed, int ostride, int odist, UPTKfftType type, int batch) { return mcfftPlanMany(plan, rank, n, inembed, istride, idist, onembed, ostride, odist, type, batch); }
// cufftSetStream → mcfftSetStream（前缀规则）
static inline UPTKfftResult UPTKfftSetStream(UPTKfftHandle plan, UPTKStream_t stream) { return mcfftSetStream(plan, stream); }

// ---- 接口测试中修正的实现（由智能体的大模型生成，经该接口的测试在本平台上验证，见 api_fixes.json）----

// ---- UPTK 扩展：本平台原生的 warp ----
// 在本平台 GPU 0 上运行 UPTKGetDeviceProperties，warpSize=64
#define UPTK_WARP_SIZE 64
typedef unsigned long long UPTKLaneMask_t;  // 每个线程一位
#define UPTK_FULL_LANE_MASK (~(UPTKLaneMask_t)0)

// ---- 平台缺口的补齐实现（由智能体的大模型生成）----

// ---- 编译修复（由智能体的大模型生成，见 build_fixes.json）----
#else  // C 编译器
// C 编译器下实测能编译的平台头文件与声明（模板、重载、类型转换包装和大模型写的实现只在 C++ 中提供，其中的整数常量在这里等价写成枚举常量）
#include <stddef.h>
#include <stdbool.h>
#include <mc_runtime.h>
#include <mcComplex.h>
#include <mcfft.h>
// 版本号按本平台的实际能力确定（CUDA 编号）：所有版本判断的新写法分支都能满足，取名字目录对应的 CUDA 版本
#define UPTKRT_VERSION 12060
#define UPTK_VERSION 12060
#define UPTKRT_PI_F 3.141592654F  // CUDART_PI_F：平台没有对应，按 CUDA 的定义（与平台无关的常量表达式）
#define UPTKFFT_FORWARD MCFFT_FORWARD  // CUFFT_FORWARD → MCFFT_FORWARD（前缀规则）
#define UPTKFFT_INVERSE MCFFT_INVERSE  // CUFFT_INVERSE → MCFFT_INVERSE（前缀规则）
#define UPTKFFT_VERSION MCFFT_VERSION  // CUFFT_VERSION → MCFFT_VERSION（前缀规则）
#define UPTKTX_EVENT_ATTRIB_STRUCT_SIZE ( ( uint16_t ) ( sizeof ( UPTKtxEventAttributes_t ) ) )  // NVTX_EVENT_ATTRIB_STRUCT_SIZE：平台没有对应，按 CUDA 的定义（与平台无关的常量表达式）
#define UPTKTX_VERSION MCFFT_VERSION  // NVTX_VERSION → MCFFT_VERSION（相似名字（种类相同、签名形状一致，相似度最高））
#define UPTKMemcpyHtoD mcMemcpyHtoD  // cuMemcpyHtoD → mcMemcpyHtoD（前缀规则）
#define UPTKModuleGetGlobal mcModuleGetGlobal  // cuModuleGetGlobal → mcModuleGetGlobal（前缀规则）
#define UPTKEventDefault mcEventDefault  // cudaEventDefault → mcEventDefault（前缀规则）
#define UPTKEventDisableTiming mcEventDisableTiming  // cudaEventDisableTiming → mcEventDisableTiming（前缀规则）
#define UPTKEventRecordExternal mcEventRecordExternal  // cudaEventRecordExternal → mcEventRecordExternal（前缀规则）
#define UPTKEventWaitExternal mcEventWaitExternal  // cudaEventWaitExternal → mcEventWaitExternal（前缀规则）
#define UPTKGetDeviceProperties mcGetDeviceProperties  // cudaGetDeviceProperties → mcGetDeviceProperties（前缀规则）
#define UPTKHostAllocDefault 0x00  // cudaHostAllocDefault：平台没有对应，按 CUDA 的定义（与平台无关的常量表达式）
#define UPTKStreamDefault mcStreamDefault  // cudaStreamDefault → mcStreamDefault（前缀规则）
// 在本平台 GPU 0 上运行 UPTKGetDeviceProperties，warpSize=64
#define UPTK_WARP_SIZE 64
typedef unsigned long long UPTKLaneMask_t;  // 每个线程一位
#define UPTK_FULL_LANE_MASK (~(UPTKLaneMask_t)0)
typedef MCdevice UPTKdevice;
typedef MCdevice_attribute UPTKdevice_attribute;
typedef MCdeviceptr UPTKdeviceptr;
typedef MCfunction UPTKfunction;
typedef mcJitOption UPTKjit_option;
typedef MCmodule UPTKmodule;
typedef mcError_t UPTKresult;
typedef mcComplex UPTKComplex;
typedef mcFloatComplex UPTKFloatComplex;
typedef mcChannelFormatDesc UPTKChannelFormatDesc;
typedef mcChannelFormatKind UPTKChannelFormatKind;
typedef mcDeviceProp_t UPTKDeviceProp;
typedef mcError_t UPTKError_t;
typedef mcEvent_t UPTKEvent_t;
typedef mcGraphExecUpdateResult UPTKGraphExecUpdateResult;
typedef mcGraphExecUpdateResultInfo UPTKGraphExecUpdateResultInfo;
typedef mcGraphExec_t UPTKGraphExec_t;
typedef mcGraphNode_t UPTKGraphNode_t;
typedef mcGraph_t UPTKGraph_t;
typedef mcMemcpyKind UPTKMemcpyKind;
typedef mcMemoryType UPTKMemoryType;
typedef mcPointerAttribute_t UPTKPointerAttributes;
typedef mcStreamCaptureMode UPTKStreamCaptureMode;
typedef mcStream_t UPTKStream_t;
typedef mcTextureDesc UPTKTextureDesc;
typedef mcTextureObject_t UPTKTextureObject_t;
typedef mcfftComplex UPTKfftComplex;
typedef mcfftHandle UPTKfftHandle;
typedef mcfftReal UPTKfftReal;
typedef mcfftResult UPTKfftResult;
typedef mcfftType UPTKfftType;
typedef struct UPTKtxStringHandle * UPTKtxStringHandle_t;
typedef union __attribute__((aligned(8))) UPTKtxMessageValue_t { const char * ascii; const wchar_t * unicode; UPTKtxStringHandle_t registered; } UPTKtxMessageValue_t; _Static_assert(sizeof(UPTKtxMessageValue_t) == 8, "UPTKtxMessageValue_t");
typedef struct __attribute__((aligned(8))) UPTKtxEventAttributes_v2 { uint16_t version; uint16_t size; uint32_t category; int32_t colorType; uint32_t color; int32_t payloadType; int32_t reserved0; union { uint64_t ullValue; int64_t llValue; double dValue; uint32_t uiValue; int32_t iValue; float fValue; } payload; int32_t messageType; UPTKtxMessageValue_t message; } UPTKtxEventAttributes_v2; _Static_assert(sizeof(UPTKtxEventAttributes_v2) == 48, "UPTKtxEventAttributes_v2");
typedef UPTKtxEventAttributes_v2 UPTKtxEventAttributes_t;
#define UPTK_SUCCESS MCFFT_SUCCESS
#define UPTKFFT_C2R MCFFT_C2R
#define UPTKFFT_R2C MCFFT_R2C
#define UPTKFFT_SUCCESS MCFFT_SUCCESS
#define UPTK_DEVICE_ATTRIBUTE_MAX_THREADS_PER_BLOCK MC_FUNC_ATTRIBUTE_MAX_THREADS_PER_BLOCK
#define UPTK_FUNC_ATTRIBUTE_MAX_DYNAMIC_SHARED_SIZE_BYTES MC_FUNC_ATTRIBUTE_MAX_DYNAMIC_SHARED_SIZE_BYTES
#define UPTKErrorGraphExecUpdateFailure mcErrorGraphExecUpdateFailure
#define UPTKErrorInvalidDevice mcErrorInvalidDevice
#define UPTKErrorInvalidDeviceFunction mcErrorInvalidDeviceFunction
#define UPTKErrorInvalidResourceHandle mcErrorInvalidResourceHandle
#define UPTKErrorInvalidValue mcErrorInvalidValue
#define UPTKErrorNotReady mcErrorNotReady
#define UPTKErrorPeerAccessAlreadyEnabled mcErrorPeerAccessAlreadyEnabled
#define UPTKFuncCachePreferEqual mcFuncCachePreferEqual
#define UPTKGraphExecUpdateErrorTopologyChanged mcGraphExecUpdateErrorTopologyChanged
#define UPTKGraphInstantiateFlagUseNodePriority mcGraphInstantiateFlagUseNodePriority
#define UPTKMemcpyDefault mcMemcpyDefault
#define UPTKMemcpyDeviceToDevice mcMemcpyDeviceToDevice
#define UPTKMemcpyDeviceToHost mcMemcpyDeviceToHost
#define UPTKMemcpyHostToDevice mcMemcpyHostToDevice
#define UPTKMemoryTypeHost mcMemoryTypeHost
#define UPTKReadModeElementType mcReadModeElementType
#define UPTKResourceTypeLinear mcResourceTypeLinear
#define UPTKStreamCaptureModeGlobal mcStreamCaptureModeGlobal
#define UPTKSuccess mcSuccess
static inline UPTKresult UPTKDeviceGetAttribute(int * pi, UPTKdevice_attribute attrib, UPTKdevice dev) { return mcDeviceGetAttribute(pi, static_cast<mcDeviceAttribute_t>(attrib), dev); }
static inline UPTKresult UPTKModuleGetFunction(UPTKfunction * hfunc, UPTKmodule hmod, const char * name) { return mcModuleGetFunction(hfunc, hmod, name); }
static inline UPTKresult UPTKModuleLoadDataEx(UPTKmodule * module, const void * image, unsigned int numOptions, UPTKjit_option * options, void ** optionValues) { return mcModuleLoadDataEx(module, image, numOptions, options, optionValues); }
static inline UPTKresult UPTKModuleUnload(UPTKmodule hmod) { return mcModuleUnload(hmod); }
static inline UPTKChannelFormatDesc UPTKCreateChannelDesc(int x, int y, int z, int w, UPTKChannelFormatKind f) { return mcCreateChannelDesc(x, y, z, w, f); }
static inline UPTKError_t UPTKDestroyTextureObject(UPTKTextureObject_t texObject) { return mcDestroyTextureObject(texObject); }
static inline UPTKError_t UPTKDeviceCanAccessPeer(int * canAccessPeer, int device, int peerDevice) { return mcDeviceCanAccessPeer(canAccessPeer, device, peerDevice); }
static inline UPTKError_t UPTKDeviceEnablePeerAccess(int peerDevice, unsigned int flags) { return mcDeviceEnablePeerAccess(peerDevice, flags); }
static inline UPTKError_t UPTKDeviceGetStreamPriorityRange(int * leastPriority, int * greatestPriority) { return mcDeviceGetStreamPriorityRange(leastPriority, greatestPriority); }
static inline UPTKError_t UPTKDeviceReset(void) { return mcDeviceReset(); }
static inline UPTKError_t UPTKDeviceSynchronize(void) { return mcDeviceSynchronize(); }
static inline UPTKError_t UPTKDriverGetVersion(int * driverVersion) { return mcDriverGetVersion(driverVersion); }
static inline UPTKError_t UPTKEventCreate(UPTKEvent_t * event) { return mcEventCreate(event); }
static inline UPTKError_t UPTKEventCreateWithFlags(UPTKEvent_t * event, unsigned int flags) { return mcEventCreateWithFlags(event, flags); }
static inline UPTKError_t UPTKEventDestroy(UPTKEvent_t event) { return mcEventDestroy(event); }
static inline UPTKError_t UPTKEventElapsedTime(float * ms, UPTKEvent_t start, UPTKEvent_t end) { return mcEventElapsedTime(ms, start, end); }
static inline UPTKError_t UPTKEventQuery(UPTKEvent_t event) { return mcEventQuery(event); }
static inline UPTKError_t UPTKEventRecord(UPTKEvent_t event, UPTKStream_t stream) { return mcEventRecord(event, stream); }
static inline UPTKError_t UPTKEventRecordWithFlags(UPTKEvent_t event, UPTKStream_t stream, unsigned int flags) { return mcEventRecordWithFlags(event, stream, flags); }
static inline UPTKError_t UPTKEventSynchronize(UPTKEvent_t event) { return mcEventSynchronize(event); }
static inline UPTKError_t UPTKFree(void * devPtr) { return mcFree(devPtr); }
static inline UPTKError_t UPTKFreeHost(void * ptr) { return mcFreeHost(ptr); }
static inline UPTKError_t UPTKGetDevice(int * device) { return mcGetDevice(device); }
static inline UPTKError_t UPTKGetDeviceCount(int * count) { return mcGetDeviceCount(count); }
static inline const char * UPTKGetErrorName(UPTKError_t error) { return mcGetErrorName(error); }
static inline const char * UPTKGetErrorString(UPTKError_t error) { return mcGetErrorString(error); }
static inline UPTKError_t UPTKGetLastError(void) { return mcGetLastError(); }
static inline UPTKError_t UPTKGraphDestroy(UPTKGraph_t graph) { return mcGraphDestroy(graph); }
static inline UPTKError_t UPTKGraphExecDestroy(UPTKGraphExec_t graphExec) { return mcGraphExecDestroy(graphExec); }
static inline UPTKError_t UPTKGraphLaunch(UPTKGraphExec_t graphExec, UPTKStream_t stream) { return mcGraphLaunch(graphExec, stream); }
static inline UPTKError_t UPTKLaunchKernel(const void * func, dim3 gridDim, dim3 blockDim, void ** args, size_t sharedMem, UPTKStream_t stream) { return mcLaunchKernel(func, gridDim, blockDim, args, sharedMem, stream); }
static inline UPTKError_t UPTKMalloc(void ** devPtr, size_t size) { return mcMalloc(devPtr, size); }
static inline UPTKError_t UPTKMemcpy(void * dst, const void * src, size_t count, UPTKMemcpyKind kind) { return mcMemcpy(dst, src, count, kind); }
static inline UPTKError_t UPTKMemcpyAsync(void * dst, const void * src, size_t count, UPTKMemcpyKind kind, UPTKStream_t stream) { return mcMemcpyAsync(dst, src, count, kind, stream); }
static inline UPTKError_t UPTKMemset(void * devPtr, int value, size_t count) { return mcMemset(devPtr, value, count); }
static inline UPTKError_t UPTKMemsetAsync(void * devPtr, int value, size_t count, UPTKStream_t stream) { return mcMemsetAsync(devPtr, value, count, stream); }
static inline UPTKError_t UPTKPeekAtLastError(void) { return mcPeekAtLastError(); }
static inline UPTKError_t UPTKPointerGetAttributes(UPTKPointerAttributes * attributes, const void * ptr) { return mcPointerGetAttributes(attributes, ptr); }
static inline UPTKError_t UPTKRuntimeGetVersion(int * runtimeVersion) { return mcRuntimeGetVersion(runtimeVersion); }
static inline UPTKError_t UPTKSetDevice(int device) { return mcSetDevice(device); }
static inline UPTKError_t UPTKStreamBeginCapture(UPTKStream_t stream, UPTKStreamCaptureMode mode) { return mcStreamBeginCapture(stream, mode); }
static inline UPTKError_t UPTKStreamCreate(UPTKStream_t * pStream) { return mcStreamCreate(pStream); }
static inline UPTKError_t UPTKStreamCreateWithPriority(UPTKStream_t * pStream, unsigned int flags, int priority) { return mcStreamCreateWithPriority(pStream, flags, priority); }
static inline UPTKError_t UPTKStreamDestroy(UPTKStream_t stream) { return mcStreamDestroy(stream); }
static inline UPTKError_t UPTKStreamEndCapture(UPTKStream_t stream, UPTKGraph_t * pGraph) { return mcStreamEndCapture(stream, pGraph); }
static inline UPTKError_t UPTKStreamQuery(UPTKStream_t stream) { return mcStreamQuery(stream); }
static inline UPTKError_t UPTKStreamSynchronize(UPTKStream_t stream) { return mcStreamSynchronize(stream); }
static inline UPTKError_t UPTKStreamWaitEvent(UPTKStream_t stream, UPTKEvent_t event, unsigned int flags) { return mcStreamWaitEvent(stream, event, flags); }
static inline UPTKfftResult UPTKfftCreate(UPTKfftHandle * handle) { return mcfftCreate(handle); }
static inline UPTKfftResult UPTKfftDestroy(UPTKfftHandle plan) { return mcfftDestroy(plan); }
static inline UPTKfftResult UPTKfftExecC2R(UPTKfftHandle plan, UPTKfftComplex * idata, UPTKfftReal * odata) { return mcfftExecC2R(plan, idata, odata); }
static inline UPTKfftResult UPTKfftExecR2C(UPTKfftHandle plan, UPTKfftReal * idata, UPTKfftComplex * odata) { return mcfftExecR2C(plan, idata, odata); }
static inline UPTKfftResult UPTKfftMakePlan3d(UPTKfftHandle plan, int nx, int ny, int nz, UPTKfftType type, size_t * workSize) { return mcfftMakePlan3d(plan, nx, ny, nz, type, workSize); }
static inline UPTKfftResult UPTKfftPlanMany(UPTKfftHandle * plan, int rank, int * n, int * inembed, int istride, int idist, int * onembed, int ostride, int odist, UPTKfftType type, int batch) { return mcfftPlanMany(plan, rank, n, inembed, istride, idist, onembed, ostride, odist, type, batch); }
static inline UPTKfftResult UPTKfftSetStream(UPTKfftHandle plan, UPTKStream_t stream) { return mcfftSetStream(plan, stream); }
#endif  // __cplusplus

// Native template overload required by GROMACS texture resources.
template <typename T> static inline UPTKChannelFormatDesc UPTKCreateChannelDesc() { return mcCreateChannelDesc<T>(); }

// Source-neutral optional flags retained by the original UPTK migration.
static inline UPTKError_t UPTKEventCreate(UPTKEvent_t* event, unsigned int flags) { return mcEventCreateWithFlags(event, flags); }
static inline UPTKError_t UPTKMallocHost(void** ptr, size_t size, unsigned int flags) { return mcMallocHost(ptr, size, flags); }
template <class T> static inline UPTKError_t UPTKMallocHost(T** ptr, size_t size) { return mcMallocHost(reinterpret_cast<void**>(ptr), size); }
template <class T> static inline UPTKError_t UPTKMallocHost(T** ptr, size_t size, unsigned int flags) { return mcMallocHost(reinterpret_cast<void**>(ptr), size, flags); }
