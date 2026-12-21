// 自动生成：UPTK 统一入口。工程只包含本文件，编译时用 -DUPTK_BACKEND_<平台> 选择后端。
#pragma once
#if defined(UPTK_BACKEND_HYGON)
#include "../backends/hygon/uptk_hygon.h"
#elif defined(UPTK_BACKEND_METAX)
#include "../backends/metax/uptk_metax.h"
#else
#error "请指定 UPTK 后端，可选：-DUPTK_BACKEND_HYGON、-DUPTK_BACKEND_METAX"
#endif
// 调试扩展（只用 UPTK 接口，与平台无关）：手工的 UPTK_CHECK；用 -DUPTK_DEBUG_TRACK 编译时记录显存申请、支持自动定位（C++）
#ifdef __cplusplus
#include "uptk_debug.h"
#endif
