; ===========================================================================
; cpuid_check.asm - Windows x64 CPUID 信息检查程序（主文件）
;
; 汇编: nasm -f win64 -I src/ src/cpuid_check.asm -o build/cpuid_check.obj
; 链接: gcc -nostdlib -nostartfiles -Wl,-e,main -no-pie build/cpuid_check.obj
;       -lkernel32 -ladvapi32 -o build/cpuid_check.exe
; 界面语言：中文/英语/日语三套语言包同时编入同一个可执行文件，运行时切换
;   （优先级：--lang / --set-lang 参数 > 注册表偏好 > 系统 UI 语言 > 英语）
;
; 源文件组织（均位于 src/ 下，由本文件 %include 进同一编译单元）：
;   含指令的代码文件用 .asm 并按功能分目录，纯常量/数据文件用 .inc 放 include/
;   cpuid_check.asm    入口：常量、结构、宏、段布局、main 骨架
;   util/lib.asm       .text 输出与工具子程序
;   cpu/collect.asm    在 main 内展开：第一阶段 CPUID 采集
;   cpu/vendor.asm     .text 厂商识别（CPUID 0x00 → VENDOR_*）
;   cpu/topology.asm   .text 拓扑采集（CPUID 0x1F / 0x0B）
;   cpu/multicore.asm  .text 多逻辑处理器扫描与一致性对比
;   report/report.asm  在 main 内展开：第二阶段输出
;   report/report_vendor.asm   .text 报告：厂商相关扩展信息
;   report/report_topology.asm .text 报告：拓扑结构
;   report/report_scan.asm     .text 报告：多逻辑处理器一致性
;   report/raw.asm             .text --raw：原始 CPUID 寄存器转储
;   cli/args.asm       .text 命令行解析、处理器绑定、帮助/版本/错误
;   cli/lang.asm       .text 运行时语言选择与注册表持久化
;   include/vars.inc          .bss  全局变量
;   include/vendor.inc        .data 厂商标识比对表 / .bss 厂商标识
;   include/topology.inc      .bss  拓扑结构与结果缓冲
;   include/multicore.inc     .bss  逻辑处理器记录结构与扫描结果
;   include/strings.inc       .data 文本资源聚合（定义 STR 宏并按语言包含语言包）
;   include/i18n.inc          .data 运行时多语言：语言包与语言指针块
;   include/i18n/common.inc   .data 与语言无关的文本（特性名、码名、格式符号）
;   include/i18n/keys.inc     .data 语言块键偏移常量（LK_*）
;   include/i18n/blocks.inc   .data 各语言指针块（langBlockZh/En/Ja）
;   include/i18n/zh|en|ja.inc .data 各语言的界面文本（符号带 _zh/_en/_ja 后缀）
;   include/tables.inc        .data 特性表、码名表、XSAVE 组件表
;
; 覆盖的 CPUID 叶：
;   0x00000000    最高基础功能号 / 厂商 ID
;   0x00000001    处理器签名 / EBX 拓扑字段 / ECX-EDX 基础特性
;   0x00000004    确定性缓存参数（子叶枚举）
;   0x00000006    热与电源管理（仅 Intel 厂商解析）
;   0x00000007:0  结构化扩展特性（AVX2 / AVX-512 / AMX 标志等）
;   0x00000007:1  AMX-FP16 / AMX-COMPLEX
;   0x0000000B    扩展拓扑（0x1F 不可用时的回退）
;   0x0000000D    XSAVE 区域（XCR0 支持位、启用/最大尺寸、各组件大小）
;   0x0000001D    AMX Tile 配置
;   0x0000001E    AMX TMUL 信息
;   0x0000001F    V2 扩展拓扑（封装 / 晶粒 / 核心 / 线程层级）
;   0x80000000    最高扩展功能号
;   0x80000001    扩展特性（LM / NX / SYSCALL / RDTSCP / 1GB-PAGE ...）
;   0x80000002-4  处理器品牌字符串（裁剪前导/尾随空格）
;   0x80000005     AMD L1 缓存 / TLB 描述符（仅 AMD / Hygon）
;   0x80000006     AMD L2 / L3 缓存描述符（仅 AMD / Hygon）
;   0x80000008    物理 / 线性地址宽度（EBX 按厂商解释）
; 另用 XGETBV 读取 XCR0 判定 AVX 系列实际可用性，
; 并用 RDTSC + QueryPerformanceCounter 粗测 TSC 频率。
;
; 命令行选项：
;   -r, --raw         直接输出原始 CPUID 寄存器，不做解析
;       --cpu <index> 只解析指定逻辑处理器的 CPUID（0-63，默认 0，启动时绑核）
;       --one-cpu     只解析单个处理器（等价于 --cpu 0）
;       --scan        只输出全部逻辑处理器的签名/特性一致性对比
;       --lang <code> 本次运行使用指定界面语言（zh / en / ja / auto）
;       --set-lang <code>
;                     保存界面语言偏好到 HKCU\Software\cpuid_check
;       --reset-lang  清除已保存的偏好，恢复跟随系统语言
;       --version     显示版本信息
;   -h, --help        显示帮助
;
; 提示：控制台需为 UTF-8 代码页（chcp 65001）才能正确显示中文。
; ===========================================================================

BITS 64
DEFAULT REL                         ; 所有 [] 内存引用默认 RIP 相对寻址

; ---------------------------- Windows API --------------------------------
extern GetStdHandle
extern WriteFile
extern SetConsoleOutputCP
extern ExitProcess
extern Sleep
extern QueryPerformanceCounter
extern QueryPerformanceFrequency
extern GetCommandLineA
extern GetCurrentProcess
extern GetCurrentThread
extern SetThreadAffinityMask
extern GetProcessAffinityMask
extern GetActiveProcessorGroupCount
extern GetActiveProcessorCount
extern GetThreadGroupAffinity
extern SetThreadGroupAffinity
extern GetUserDefaultUILanguage
extern RegGetValueA
extern RegSetKeyValueA
extern RegDeleteKeyValueA

; ---------------------------- 常量 --------------------------------------
%define STD_OUTPUT_HANDLE   -11
%define STD_ERROR_HANDLE    -12
%define CP_UTF8             65001
%define NULL                0

%define MAX_CACHE_ENTRIES   8       ; 最多记录的缓存条目数
%define LINE_WIDTH          78      ; 特性列表折行宽度
%define TSC_SLEEP_MS        200     ; TSC 估算的采样窗口

; ParseArgs 的返回值
%define ARG_MODE_REPORT     0       ; 正常输出解析报告
%define ARG_MODE_EXIT0      1       ; 已处理 --help / --version
%define ARG_MODE_EXIT1      2       ; 参数错误

; 厂商标识（由 CPUID 0x00 的厂商 ID 归一化，见 src/cpu/vendor.asm）
%define VENDOR_UNKNOWN      0       ; 未识别的厂商 ID
%define VENDOR_INTEL        1
%define VENDOR_AMD          2
%define VENDOR_HYGON        3       ; 海光，Family 18h，CPUID 语义与 AMD 兼容
%define VENDOR_CENTAUR      4       ; VIA / Centaur / 兆芯

; ---------------------------------------------------------------------------
; 特性表项：bitMask(4) + padding(4) + namePtr(8) = 16 字节
; 同时用于：特性位表、XSAVE 组件表（bit 字段当作组件 ID）
; ---------------------------------------------------------------------------
struc FEATURE_ENTRY
    .bit:       resd 1
    .pad:       resd 1
    .namePtr:   resq 1
endstruc

%macro FEATURE 2
    dd %1                           ; 位掩码 / 组件 ID
    dd 0                            ; padding（使 namePtr 8 字节对齐）
    dq %2                           ; 名称字符串地址
%endmacro

; ---------------------------------------------------------------------------
; 缓存条目：来自 CPUID 0x04 的解析结果
; ---------------------------------------------------------------------------
struc CACHE_ENTRY
    .type:          resd 1          ; 1=数据 2=指令 3=统一
    .level:         resd 1          ; 缓存级别
    .sharedBy:      resd 1          ; 共享该缓存的逻辑处理器数
    .coresPkg:      resd 1          ; 封装内物理核心数
    .lineSize:      resd 1          ; 一致性行大小（字节）
    .partitions:    resd 1          ; 物理分区数
    .ways:          resd 1          ; 相联度
    .sets:          resd 1          ; 组数
    .sizeKB:        resq 1          ; 容量（KB）
    .flags:         resd 1          ; EDX[2:0] 标志
    .eaxFlags:      resd 1          ; EAX[9:8]：自初始化 / 全相联
endstruc

; ---------------------------------------------------------------------------
; 微架构码名表项：vendor(4) + family(4) + model(4) + padding(4) + namePtr(8)
; vendor = 0 表示不限定厂商，model = -1 表示通配
; ---------------------------------------------------------------------------
struc MODEL_ENTRY
    .vendor:    resd 1
    .family:    resd 1
    .model:     resd 1
    .pad:       resd 1
    .namePtr:   resq 1
endstruc

%macro MODEL 4
    dd %1                           ; 厂商标识（0 = 任意）
    dd %2                           ; Family
    dd %3                           ; Model（-1 = 通配）
    dd 0                            ; padding（使 namePtr 8 字节对齐）
    dq %4                           ; 码名
%endmacro

; ---------------------------- 宏 ----------------------------------------
; 语言无关文本：直接取符号地址
%macro PRINT 1
    lea rcx, [rel %1]
    call PrintStr
%endmacro

; 界面文本：运行时按 langBase + 键偏移取地址（%1 为 LK_* 键偏移）
%macro PRINTL 1
    mov rax, [langBase]
    mov rcx, [rax + %1]
    call PrintStr
%endmacro

; 界面文本：输出到标准错误（%1 为 LK_* 键偏移）
%macro PRINTLE 1
    mov rax, [langBase]
    mov rcx, [rax + %1]
    call PrintStrErr
%endmacro

%macro NL 0
    lea rcx, [rel szNewLine]
    call PrintStr
%endmacro

; ===========================================================================
; 数据段
; ===========================================================================
%include "include/strings.inc"
%include "include/tables.inc"
%include "include/vendor.inc"

; ===========================================================================
; 未初始化数据段
; ===========================================================================
%include "include/vars.inc"
%include "include/topology.inc"
%include "include/multicore.inc"

; ===========================================================================
; 代码段
; ===========================================================================
%include "util/lib.asm"
%include "cpu/vendor.asm"
%include "cpu/topology.asm"
%include "cpu/multicore.asm"
%include "report/report_vendor.asm"
%include "report/report_topology.asm"
%include "report/report_scan.asm"
%include "cli/lang.asm"
%include "cli/args.asm"
%include "report/raw.asm"

global main

; ---------------------------------------------------------------------------
; 入口
; ---------------------------------------------------------------------------
main:
    push rbx
    push rbp
    push rdi
    push rsi
    push r12
    push r13
    push r14
    push r15
    sub rsp, 28h                    ; RSP 16 字节对齐 + 32 字节 shadow space + 8 字节局部变量

    ; 控制台代码页设为 UTF-8，保证中文正常显示
    mov ecx, CP_UTF8
    call SetConsoleOutputCP

    mov ecx, STD_OUTPUT_HANDLE
    call GetStdHandle
    mov [hStdOut], rax
    mov ecx, STD_ERROR_HANDLE
    call GetStdHandle
    mov [hStdErr], rax

    ; 界面语言：系统语言 → 注册表偏好 → 命令行参数
    call InitLanguage

    ; 命令行参数（--raw / --cpu / --one-cpu / --version / --help / --lang ...）
    call ParseArgs
    cmp eax, ARG_MODE_EXIT0
    je .m_exit0
    cmp eax, ARG_MODE_EXIT1
    je .m_exit1

    ; 缺省值（最终语言下的“未知”），识别失败时使用
    mov rax, [langBase]
    mov rax, [rax + LK_szUnknown]
    mov [brandPtr], rax
    mov [modelNamePtr], rax

    ; 绑定到目标逻辑处理器：多路系统中只解析指定 CPU 的 CPUID
    call BindCpu
    test eax, eax
    jnz .m_exit1

    cmp dword [argRaw], 0
    jne .m_raw

    cmp dword [argScan], 0
    jne .m_scan

    %include "cpu/collect.asm"      ; 第一阶段：采集
    %include "report/report.asm"    ; 第二阶段：输出
    jmp .m_exit0

.m_scan:
    call PrintScanReport            ; --scan：只输出多处理器一致性对比
    jmp .m_exit0

.m_raw:
    call DumpRaw                    ; --raw：只输出原始寄存器

.m_exit0:
    xor ecx, ecx
    call ExitProcess
.m_exit1:
    mov ecx, 1
    call ExitProcess

    ; ExitProcess 不返回，以下不可达
    add rsp, 28h
    pop r15
    pop r14
    pop r13
    pop r12
    pop rsi
    pop rdi
    pop rbp
    pop rbx
    ret
