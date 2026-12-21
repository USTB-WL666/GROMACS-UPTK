# 自动生成：UPTK 工具链文件（所有平台通用）。生成工具 tools/gen_cmake.py，请勿手工修改。
# 用法：cmake .. -DCMAKE_TOOLCHAIN_FILE=<本文件> -DUPTK_BACKEND=<平台>
if(NOT UPTK_BACKEND)
  message(FATAL_ERROR "请用 -DUPTK_BACKEND=<平台> 指定 UPTK 后端，可选：hygon、metax")
endif()
get_filename_component(_uptk_root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
include("${_uptk_root}/backends/${UPTK_BACKEND}/uptk_${UPTK_BACKEND}.cmake")
set(CMAKE_CXX_COMPILER "${UPTK_PLATFORM_CXX_COMPILER}" CACHE FILEPATH "UPTK 后端 ${UPTK_BACKEND} 的编译器" FORCE)
set(UPTK_DIR "${CMAKE_CURRENT_LIST_DIR}" CACHE PATH "UPTK CMake 模块目录")
# 原 CUDA 工程中，C++ 编译器（也是 nvcc 的宿主编译器）是系统默认的 C++ 编译器，工程中按编译器类型的判断
# （如 CMAKE_CXX_COMPILER_ID STREQUAL "GNU"）针对的是它。改用平台编译器后，这类判断改为读取 UPTK_HOST_CXX_COMPILER_ID
# （系统默认 C++ 编译器的类型，由 rewrite_cmake.py 改写），判断结果与原工程相同
if(NOT DEFINED UPTK_HOST_CXX_COMPILER_ID)
  execute_process(COMMAND c++ --version OUTPUT_VARIABLE _uptk_hv ERROR_QUIET)
  if(_uptk_hv MATCHES "Free Software Foundation|\\(GCC\\)")
    set(UPTK_HOST_CXX_COMPILER_ID "GNU" CACHE STRING "原 CUDA 工程的宿主 C++ 编译器类型")
  elseif(_uptk_hv MATCHES "clang")
    set(UPTK_HOST_CXX_COMPILER_ID "Clang" CACHE STRING "原 CUDA 工程的宿主 C++ 编译器类型")
  else()
    set(UPTK_HOST_CXX_COMPILER_ID "Unknown" CACHE STRING "原 CUDA 工程的宿主 C++ 编译器类型")
  endif()
endif()
# 工具链文件会在 CMake 内部被多次读取，UPTK_BACKEND 需要传给每一次
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES UPTK_BACKEND UPTK_HOST_CXX_COMPILER_ID)
