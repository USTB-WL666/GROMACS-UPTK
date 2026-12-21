#pragma once
#include "uptk_metax.h"
static inline UPTKError_t UPTKProfilerStart() { return mcProfilerStart(); }
static inline UPTKError_t UPTKProfilerStop() { return mcProfilerStop(); }
static constexpr UPTKError_t UPTKErrorDevicesUnavailable = mcErrorDevicesUnavailable;
