// 自动生成（UPTK 中间层，tools/gen_lib_headers.py），请勿手工修改。
// CUDA 的 <cub/device/device_scan.cuh> 在后端 hygon 上对应平台的 <hipcub/device/device_scan.hpp>。
// 依据：/opt/dtk-26.04/include/hipcub/device/device_scan.hpp:36: #include "../backend/cub/device/device_scan.hpp"
// 核实：平台编译器编译通过，工程用到的 cub:: 名字（DeviceScan）全部找到
#pragma once
#include <hip/hip_runtime.h>  // 平台运行时头文件在前（与检查时相同；hipcub 等按它定义的平台宏选择实现）
#include <hipcub/device/device_scan.hpp>
#include <uptk_namespace_cub.h>
