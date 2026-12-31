; ===========================================================================
; src/include/vendor.inc - 厂商 ID 比对表、厂商标识名称表、厂商相关变量
;
; 表项沿用 FEATURE_ENTRY 布局（bit = 厂商标识，namePtr = CPUID 0x00 返回的
; 12 字节厂商标识字面量），因此复用 FEATURE 宏，无需额外结构。
; 厂商标识常量（VENDOR_*）与其它编译期常量一起定义在 cpuid_check.asm；
; 码名表（MODEL_ENTRY.vendor）中 vendor = 0 表示"任意厂商"。
; ===========================================================================

section .data

; ---------------------------------------------------------------------------
; CPUID 0x00 EBX-EDX-ECX 拼出的 12 字节厂商 ID → 内部厂商标识
; ---------------------------------------------------------------------------
    vendorTable:
        FEATURE VENDOR_INTEL,   szVendorIntelStr
        FEATURE VENDOR_AMD,     szVendorAmdStr
        FEATURE VENDOR_HYGON,   szVendorHygonStr
        FEATURE VENDOR_CENTAUR, szVendorCentaurStr
        FEATURE VENDOR_CENTAUR, szVendorShanghaiStr
    VENDOR_TABLE_COUNT equ ($ - vendorTable) / FEATURE_ENTRY_size

; ---------------------------------------------------------------------------
; 厂商标识 → 可读名称（按 VENDOR_* 序号索引，0 = 未知）
; 0 号槽位是界面文本，切换语言时由 LangSetBase（src/cli/lang.asm）填入
; ---------------------------------------------------------------------------
    vendorNameTable:
        dq 0
        dq szVendorNameIntel
        dq szVendorNameAmd
        dq szVendorNameHygon
        dq szVendorNameCentaur

section .bss

vendorId    resd 1                  ; 当前采样处理器的厂商标识
