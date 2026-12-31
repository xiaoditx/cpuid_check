; ===========================================================================
; src/include/vars.inc - 全局变量（.bss）
; ===========================================================================
section .bss

hStdOut         resq 1
hStdErr         resq 1

; ---------------- 命令行参数 ----------------
cmdLineBuf      resb 512
langScanBuf     resb 512        ; 语言预扫描用的命令行副本（避免与 ParseArgs 互相干扰）
argRaw          resd 1          ; --raw：只输出原始寄存器
argCpu          resd 1          ; --cpu / --one-cpu：目标逻辑处理器号
argOneCpu       resd 1          ; --one-cpu 是否出现
argScan         resd 1          ; --scan：只输出多处理器一致性对比
procMask        resq 1          ; 进程可用处理器掩码
sysMask         resq 1          ; 系统处理器掩码

; ---------------- 运行时界面语言 ----------------
langBase        resq 1          ; 当前语言指针块基址（指向 langBlockZh/En/Ja）
langPrefBuf     resb 16         ; 从注册表读回的偏好语言代码
langRegSize     resd 1          ; RegGetValueA 的缓冲区字节数（传入/传出）

; ---------------- 原始转储（--raw）寄存器暂存 ----------------
rawEAX          resd 1
rawEBX          resd 1
rawECX          resd 1
rawEDX          resd 1

; 字符串缓冲
vendorStr       resb 16
brandStr        resb 64
brandPtr        resq 1
modelNamePtr    resq 1
hexBuf          resb 24
decBuf          resb 24

; CPUID 0x00 / 0x80000000
maxBasic        resd 1
maxExt          resd 1
hasExt          resd 1
hasAddrLeaf     resd 1

; CPUID 0x01
sigEAX          resd 1
l1EBX           resd 1
l1ECX           resd 1
l1EDX           resd 1
familyBase      resd 1
familyExt       resd 1
familyDisp      resd 1
modelBase       resd 1
modelExt        resd 1
modelDisp       resd 1
steppingVal     resd 1
procType        resd 1

; CPUID 0x04
c4EAX           resd 1
c4EBX           resd 1
c4ECX           resd 1
c4EDX           resd 1
cacheCount      resd 1
cacheBuf        resb MAX_CACHE_ENTRIES * CACHE_ENTRY_size

; CPUID 0x06（Intel 专属语义）
l6EAX           resd 1
l6ECX           resd 1
hasThermal      resd 1          ; 厂商为 Intel 且提供 0x06 时为 1

; CPUID 0x07
l7EBX           resd 1
l7ECX           resd 1
l7EDX           resd 1
l7s1EAX         resd 1
l7s1EBX         resd 1
l7s1ECX         resd 1
l7s1EDX         resd 1

; CPUID 0x0D（XSAVE）
d0EAX           resd 1          ; XCR0 支持位低 32 位
d0EBX           resd 1          ; 已启用区域大小
d0ECX           resd 1          ; 最大区域大小
d0EDX           resd 1          ; XCR0 支持位高 32 位
d1EAX           resd 1          ; XSAVEOPT 区域大小
d1EBX           resd 1          ; XSAVE 特性标志
xcompData       resb FEATURE_COUNT_XCOMP * 8    ; 每项：大小(4) + 偏移(4)

; CPUID 0x1D / 0x1E（AMX）
hasAmx1D        resd 1
hasAmx1E        resd 1
l1DEAX          resd 1
l1DTileValid    resd 1
l1DTileBytes    resd 1
l1DBytesPerTile resd 1
l1DMaxNames     resd 1
l1EEAX          resd 1
l1EEBX          resd 1

; CPUID 0x80000001 / 0x80000005 / 0x80000006 / 0x80000008
e1ECX           resd 1
e1EDX           resd 1
hasAmdCache     resd 1
e5ECX           resd 1          ; L1D 缓存描述符
e5EDX           resd 1          ; L1I 缓存描述符
e6ECX           resd 1          ; L2 缓存描述符
e6EDX           resd 1          ; L3 缓存描述符
e8EAX           resd 1
e8EBX           resd 1

; XGETBV
hasXcr0         resd 1
xcr0Lo          resd 1
xcr0Hi          resd 1
avxUsable       resd 1
avx2Usable      resd 1
avx512Usable    resd 1

; TSC 频率估算
hasTsc          resd 1
qpcFreq         resq 1
qpc1            resq 1
qpc2            resq 1
tsc1            resq 1
tsc2            resq 1
tscMHz          resq 1
