#===============================================================================
# Makefile - cpuid_check 构建脚本（Windows x64 / NASM + MinGW gcc）
#
# 目录结构：
#   src/             入口 cpuid_check.asm（含 global main）
#   src/cpu/         采集与识别：collect / vendor / topology / multicore
#   src/report/      输出：report / report_vendor / report_topology / report_scan / raw
#   src/cli/         命令行解析与运行时语言选择：args / lang
#   src/util/        输出与工具子程序：lib
#   src/include/     .inc 头文件：常量、结构、数据表、语言块
#   src/include/i18n/ 语言包：zh.inc / en.inc / ja.inc / keys.inc / blocks.inc / common.inc
#   build/           生成物：.obj / .exe
#
# 用法：
#   make              # 构建 build\cpuid_check.exe（内置中/英/日三语，运行时切换）
#   make run          # 构建并运行
#   make clean        # 删除 build/ 目录
#   make rebuild      # clean + all
#
# 自动感知：
#   - 依赖递归收集 src 下全部 .asm/.inc（含 include/ 与语言包），新增文件无需改本文件；
#   - 入口文件固定为 src 下包含 "global main" 的 .asm；
#   - 目标名由入口文件名推导（cpuid_check.asm -> build\cpuid_check.exe）。
#
# 仅面向 Windows：汇编器输出 win64 目标、显式使用 cmd.exe 作为配方 shell，
# 不提供 Linux/ELF 构建路径。
# 前提：nasm 与 gcc (MinGW-w64) 在 PATH 中。
#===============================================================================

# 固定使用 cmd.exe 作为配方 shell（Windows 环境，避免依赖 sh）
SHELL := cmd.exe
.SHELLFLAGS := /c

ASM       := nasm
CC        := gcc

.DEFAULT_GOAL := all

SRC_DIR   := src
BUILD_DIR := build

# ---------------------------- 版本信息（构建期生成） --------------------------
# 版本号只改仓库根目录的 version 文件；其余信息从 git 与工具链自动读取。
# 注意：本 make 会吞掉单个 %，供 git / nasm 使用的 % 必须写成 %%
VERSION      := $(strip $(shell type version 2>nul))
GIT_HASH     := $(shell git rev-parse --short=7 HEAD 2>nul)
GIT_DATE     := $(shell git log -1 --format=%%cd --date=short 2>nul)
GIT_STAMP    := $(shell git log -1 --format=%%ci 2>nul)
BUILDER      := $(strip $(shell git config user.name 2>nul))
BUILDER_MAIL := $(strip $(shell git config user.email 2>nul))
LICENSE      := WTFPL
PLATFORM     := windows-x86_64

# 缺失时给出占位值，保证非 git 环境（如源码包）仍可构建
ifeq ($(VERSION),)
VERSION := 0.0.0
endif
ifeq ($(GIT_HASH),)
GIT_HASH := nogit
endif
ifeq ($(GIT_DATE),)
GIT_DATE := unknown
endif
ifeq ($(GIT_STAMP),)
GIT_STAMP := unknown
endif
ifeq ($(BUILDER),)
BUILDER := unknown
endif

BUILDER_FULL := $(BUILDER)$(if $(BUILDER_MAIL), <$(BUILDER_MAIL)>)
NASM_VER     := $(word 3,$(shell $(ASM) -v))
TOOLCHAIN    := $(ASM) $(NASM_VER), $(CC) $(shell $(CC) -dumpversion)

VERSION_INC := $(BUILD_DIR)/version.inc
VERSION_INC_WIN := $(subst /,\,$(VERSION_INC))

ASMFLAGS  := -f win64 -I $(SRC_DIR)/ -I $(BUILD_DIR)/
LDFLAGS   := -nostdlib -nostartfiles -Wl,-e,main -no-pie
LIBS      := -lkernel32 -ladvapi32

# 依赖：src 下所有源文件（同一编译单元，含 include/ 与语言包）
# 递归收集（最多 4 层子目录），新增子目录或文件无需改本文件
SRCS      := $(wildcard $(SRC_DIR)/*.asm)   $(wildcard $(SRC_DIR)/*.inc)   \
             $(wildcard $(SRC_DIR)/*/*.asm) $(wildcard $(SRC_DIR)/*/*.inc) \
             $(wildcard $(SRC_DIR)/*/*/*.asm) $(wildcard $(SRC_DIR)/*/*/*.inc) \
             $(wildcard $(SRC_DIR)/*/*/*/*.asm) $(wildcard $(SRC_DIR)/*/*/*/*.inc)

# 入口：src 下包含 "global main" 的 .asm（findstr 输出为 Windows 路径，统一转成 /）
ENTRY_SRC := $(strip $(subst \,/,$(shell findstr /m /c:"global main" $(SRC_DIR)\*.asm)))

ifeq ($(strip $(ENTRY_SRC)),)
$(error $(SRC_DIR)/ 下未找到包含 "global main" 的 .asm 入口文件)
endif

ENTRY_BASE := $(basename $(notdir $(ENTRY_SRC)))

TARGET    := $(BUILD_DIR)/$(ENTRY_BASE).exe
OBJ       := $(BUILD_DIR)/$(ENTRY_BASE).obj

TARGET_WIN := $(subst /,\,$(TARGET))

# build 目录按需创建（order-only 依赖保证先于汇编）
$(BUILD_DIR):
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"

.PHONY: all clean run rebuild

# .obj 作为链式规则的中间产物，保留它（否则 make 链接后会自动删除）
.SECONDARY: $(OBJ)
.PRECIOUS: $(OBJ)

all: $(TARGET)

# 版本信息头文件：内容不变时不更新文件，避免无谓的重编
.PHONY: FORCE
FORCE:

$(VERSION_INC): FORCE | $(BUILD_DIR)
	@echo %%define APP_VERSION "$(VERSION)"> "$(VERSION_INC_WIN).tmp"
	@echo %%define APP_HASH "$(GIT_HASH)">> "$(VERSION_INC_WIN).tmp"
	@echo %%define APP_DATE "$(GIT_DATE)">> "$(VERSION_INC_WIN).tmp"
	@echo %%define APP_STAMP "$(GIT_STAMP)">> "$(VERSION_INC_WIN).tmp"
	@echo %%define APP_BUILDER "$(BUILDER_FULL)">> "$(VERSION_INC_WIN).tmp"
	@echo %%define APP_TOOLCHAIN "$(TOOLCHAIN)">> "$(VERSION_INC_WIN).tmp"
	@echo %%define APP_PLATFORM "$(PLATFORM)">> "$(VERSION_INC_WIN).tmp"
	@echo %%define APP_LICENSE "$(LICENSE)">> "$(VERSION_INC_WIN).tmp"
	@fc /b "$(VERSION_INC_WIN)" "$(VERSION_INC_WIN).tmp" >nul 2>&1 || move /y "$(VERSION_INC_WIN).tmp" "$(VERSION_INC_WIN)" >nul
	@if exist "$(VERSION_INC_WIN).tmp" del /q "$(VERSION_INC_WIN).tmp"

# 链接：.obj -> .exe（无 CRT，入口点 main）
$(TARGET): $(OBJ)
	$(CC) $(LDFLAGS) $< $(LIBS) -o $@

# 汇编：入口 .asm（连同 %include 的文件）-> .obj
$(OBJ): $(SRC_DIR)/$(ENTRY_BASE).asm $(SRCS) $(VERSION_INC) | $(BUILD_DIR)
	$(ASM) $(ASMFLAGS) $< -o $@

run: all
	@$(TARGET_WIN)

clean:
	@if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"

rebuild: clean all
