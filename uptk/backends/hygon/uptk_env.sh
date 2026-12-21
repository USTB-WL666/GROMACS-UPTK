#!/bin/bash
# 自动生成：UPTK 后端 海光 BW100（DTK 26.04） 的运行环境。用法：source <层目录>/backends/hygon/uptk_env.sh
source /opt/dtk-26.04/env.sh
# 工程自己需要的环境（如 OpenFOAM 的 etc/bashrc），由转换时的 --build-env 给出
if [ -n "$UPTK_BUILD_ENV" ] && [ -f "$UPTK_BUILD_ENV" ]; then source "$UPTK_BUILD_ENV" >/dev/null 2>&1; fi
