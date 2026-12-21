#!/bin/bash
# 自动生成：UPTK 后端 沐曦 曦云 C500（MACA 3.5.3） 的运行环境。用法：source <层目录>/backends/metax/uptk_env.sh
source /opt/maca-3.5.3/env.sh
# 工程自己需要的环境（如 OpenFOAM 的 etc/bashrc），由转换时的 --build-env 给出
if [ -n "$UPTK_BUILD_ENV" ] && [ -f "$UPTK_BUILD_ENV" ]; then source "$UPTK_BUILD_ENV" >/dev/null 2>&1; fi
