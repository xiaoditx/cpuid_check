#===============================================================================
# Makefile - cpuid_check 构建脚本（Windows x64 / NASM + MinGW gcc）
#
# 目录结构：
#   src/            源文件：含指令的代码用 .asm，纯常量/数据用 .inc
#   src/i18n.inc    语言分派（汇编期按 -DLANG=<lang> 选择语言包）
#   src/i18n/       语言包：zh.inc / en.inc / ja.inc / common.inc
#   build/          生成物：.obj / .exe
#
# 用法：
#   make              # 构建中文版（默认语言）build\cpuid_check.exe
#   make zh           # 同上，显式指定中文
#   make en           # 构建英语版 build\cpuid_check_en.exe
#   make ja           # 构建日语版 build\cpuid_check_ja.exe
#   make all_lang     # 构建全部语言版本
#   make run          # 构建并运行中文版
#   make clean        # 删除 build/ 目录
#   make rebuild      # clean + all
#
# 自动感知：
#   - 依赖由 wildcard 收集 src 下全部 .asm/.inc（含 i18n 子目录），新增文件无需改本文件；
#   - 入口文件自动识别为 src 下包含 "global main" 的 .asm；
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

ASMFLAGS  := -f win64 -I $(SRC_DIR)/
LDFLAGS   := -nostdlib -nostartfiles -Wl,-e,main -no-pie
LIBS      := -lkernel32

# 依赖：src 下所有源文件（同一编译单元，含语言包）
SRCS      := $(wildcard $(SRC_DIR)/*.asm) $(wildcard $(SRC_DIR)/*.inc) \
             $(wildcard $(SRC_DIR)/i18n/*.inc)

# 入口：src 下包含 "global main" 的 .asm（findstr 输出为 Windows 路径，统一转成 /）
ENTRY_SRC := $(strip $(subst \,/,$(shell findstr /m /c:"global main" $(SRC_DIR)\*.asm)))

ifeq ($(strip $(ENTRY_SRC)),)
$(error $(SRC_DIR)/ 下未找到包含 "global main" 的 .asm 入口文件)
endif

ENTRY_BASE := $(basename $(notdir $(ENTRY_SRC)))

# 各语言产物：zh（默认）不带后缀，其余语言加 _<lang> 后缀避免互相覆盖
TARGET_ZH := $(BUILD_DIR)/$(ENTRY_BASE).exe
TARGET_EN := $(BUILD_DIR)/$(ENTRY_BASE)_en.exe
TARGET_JA := $(BUILD_DIR)/$(ENTRY_BASE)_ja.exe

OBJS := $(BUILD_DIR)/$(ENTRY_BASE).obj \
        $(BUILD_DIR)/$(ENTRY_BASE)_en.obj \
        $(BUILD_DIR)/$(ENTRY_BASE)_ja.obj

TARGET_WIN := $(subst /,\,$(TARGET_ZH))

# build 目录按需创建（order-only 依赖保证先于汇编）
$(BUILD_DIR):
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"

.PHONY: all zh en ja all_lang clean run rebuild

# .obj 作为链式规则的中间产物，保留它（否则 make 链接后会自动删除）
.SECONDARY: $(OBJS)
.PRECIOUS: $(OBJS)

all: zh
zh: $(TARGET_ZH)
en: $(TARGET_EN)
ja: $(TARGET_JA)
all_lang: zh en ja

# 链接：.obj -> .exe（无 CRT，入口点 main）
$(BUILD_DIR)/%.exe: $(BUILD_DIR)/%.obj
	$(CC) $(LDFLAGS) $< $(LIBS) -o $@

# 汇编：入口 .asm（连同 %include 的文件）-> .obj，-DLANG 选定界面语言
$(BUILD_DIR)/%.obj: $(SRC_DIR)/%.asm $(SRCS) | $(BUILD_DIR)
	$(ASM) $(ASMFLAGS) -DLANG=zh $< -o $@

$(BUILD_DIR)/%_en.obj: $(SRC_DIR)/%.asm $(SRCS) | $(BUILD_DIR)
	$(ASM) $(ASMFLAGS) -DLANG=en $< -o $@

$(BUILD_DIR)/%_ja.obj: $(SRC_DIR)/%.asm $(SRCS) | $(BUILD_DIR)
	$(ASM) $(ASMFLAGS) -DLANG=ja $< -o $@

run: zh
	@$(TARGET_WIN)

clean:
	@if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"

rebuild: clean all
