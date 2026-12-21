# 自动生成：UPTK 后端 沐曦 曦云 C500（MACA 3.5.3） 的 CMake 配置。生成工具 tools/gen_cmake.py，请勿手工修改。
# 本文件的全部内容来自自动探查（build/platform/metax.json），是唯一包含平台信息的 CMake 文件。
set(UPTK_PLATFORM_CXX_COMPILER "${CMAKE_CURRENT_LIST_DIR}/uptk-cxx")
set(UPTK_PLATFORM_INCLUDE_DIRS "/opt/maca-3.5.3/include/mcr;/opt/maca-3.5.3/include/common;/opt/maca-3.5.3/include/mcfft")
set(UPTK_PLATFORM_LINK_DIRS "/opt/maca-3.5.3/lib")
set(UPTK_PLATFORM_RPATH_OPTIONS "-Wl,-rpath,/opt/maca-3.5.3/lib")
set(UPTK_DEVICE_COMPILE_OPTIONS "-x;maca;--offload-arch=native")
# 本后端对标的 CUDA 版本（按平台能力推断，与 UPTKRT_VERSION 一致），替代工程中的 CUDA 编译器/工具包版本
set(UPTK_CUDA_VERSION "12.6")
# 原 nvcc 参数的对照表（由智能体生成）
set(UPTK_CUDA_FLAG_MAP "--relocatable-device-code|drop_next|;--compiler-options|replace|;-fpic|replace|-fPIC;--use_fast_math|replace|;--Werror|drop_next|;--extended-lambda|replace|;-use_fast_math|replace|;-Wno-deprecated-gpu-targets|replace|;-Xcompiler|pass_next|;-gencode|drop_next|;--generate-code|drop_next|;-arch|drop_next|;--gpu-architecture|drop_next|")
# nvcc 编译 .cu 时预定义的宏的 UPTK 名字（cuda_defaults.py 用官方 nvcc 实测，版本号按本后端对标的 CUDA 版本）；
# 没有架构参数时 nvcc 的默认架构；由参数打开的宏（"参数|宏"）
set(UPTK_NVCC_CU_DEFINES "__UPTK_NV_LEGACY_LAUNCH;__UPTKCC__;__UPTK_NVCC__;__UPTKCC_VER_MAJOR__=12;__UPTKCC_VER_MINOR__=6;__UPTKCC_VER_BUILD__=85;__UPTK_API_VER_MAJOR__=12;__UPTK_API_VER_MINOR__=6;__UPTK_NVCC_DIAG_PRAGMA_SUPPORT__=1")
set(UPTK_NVCC_DEFAULT_ARCH "520")
set(UPTK_NVCC_FLAG_DEFINES "--expt-extended-lambda|__UPTKCC_EXTENDED_LAMBDA__;--expt-relaxed-constexpr|__UPTKCC_RELAXED_CONSTEXPR__;--extended-lambda|__UPTKCC_EXTENDED_LAMBDA__;-G|__UPTKCC_DEBUG__;-rdc=true|__UPTKCC_RDC__;--device-c|__UPTKCC_RDC__;--device-debug|__UPTKCC_DEBUG__;--relocatable-device-code=true|__UPTKCC_RDC__;-dc|__UPTKCC_RDC__;-expt-extended-lambda|__UPTKCC_EXTENDED_LAMBDA__;-expt-relaxed-constexpr|__UPTKCC_RELAXED_CONSTEXPR__;-extended-lambda|__UPTKCC_EXTENDED_LAMBDA__")
set(UPTK_PLATFORM_LIB_fft "mcfft")  # cuFFT → mcfft
