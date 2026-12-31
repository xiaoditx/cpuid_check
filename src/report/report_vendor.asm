; ===========================================================================
; src/report/report_vendor.asm - 报告：厂商相关的扩展信息小节（.text）
; 内容：厂商类别、0x80000008 EBX 的厂商化解释、AMD/Hygon 专属缓存描述符
; ===========================================================================
section .text

; ---------------------------------------------------------------------------
; PrintVendorSection - 输出厂商相关小节（stdout）
; ---------------------------------------------------------------------------
PrintVendorSection:
    sub rsp, 28h

    PRINTL LK_szSecVendorInfo

    ; ---------------- 厂商类别 ----------------
    PRINTL LK_szVendorClass
    mov eax, [vendorId]
    cmp eax, VENDOR_CENTAUR
    jbe .rv_class_ok
    xor eax, eax
.rv_class_ok:
    lea rdx, [rel vendorNameTable]
    mov rcx, [rdx + rax*8]
    call PrintStr
    NL

    cmp dword [vendorId], VENDOR_UNKNOWN
    jne .rv_addr_leaf
    PRINTL LK_szVendorNone
    jmp .rv_amd_cache

    ; ---------------- 0x80000008 EBX ----------------
.rv_addr_leaf:
    cmp dword [hasAddrLeaf], 0
    je .rv_amd_cache
    mov eax, [vendorId]
    cmp eax, VENDOR_AMD
    je .rv_amd_e8
    cmp eax, VENDOR_HYGON
    je .rv_amd_e8

    ; 其他厂商：按原始值输出
    PRINT szE8EBX
    mov ecx, [e8EBX]
    mov edx, 8
    call PrintHex0x
    NL
    jmp .rv_amd_cache

.rv_amd_e8:
    ; AMD/Hygon：EBX[7:0] = 核心数 - 1（NC）；EBX[15:12] = APIC ID 位宽
    PRINTL LK_szAmdCoreCount
    mov ecx, [e8EBX]
    and ecx, 0FFh
    inc ecx
    call PrintDec
    NL

    PRINTL LK_szAmdApicIdBits
    mov ecx, [e8EBX]
    shr ecx, 12
    and ecx, 0Fh
    test ecx, ecx
    jz .rv_apic_auto
    call PrintDec
    NL
    jmp .rv_amd_cache
.rv_apic_auto:
    call PrintDec                        ; 输出 0
    PRINTL LK_szAmdApicIdAuto
    NL

    ; ---------------- AMD / Hygon 缓存描述符 ----------------
.rv_amd_cache:
    cmp dword [hasAmdCache], 0
    je .rv_exit

    PRINTL LK_szSecAmdCache
    mov eax, [e5ECX]
    or eax, [e5EDX]
    or eax, [e6ECX]
    or eax, [e6EDX]
    test eax, eax
    jnz .rv_amd_show
    PRINTL LK_szAmdCacheNone
    NL
    jmp .rv_exit

.rv_amd_show:
    ; L1 数据缓存：ECX[31:24]=KB，[23:16]=相联，[7:0]=行大小
    cmp dword [e5ECX], 0
    je .rv_amd_l1i
    PRINTL LK_szAmdL1D
    mov ecx, [e5ECX]
    shr ecx, 24
    call PrintDec
    PRINT szKBComma
    mov ecx, [e5ECX]
    shr ecx, 16
    and ecx, 0FFh
    call PrintDec
    PRINTL LK_szWays
    mov ecx, [e5ECX]
    and ecx, 0FFh
    call PrintDec
    PRINTL LK_szBytesUnit
    NL

.rv_amd_l1i:
    ; L1 指令缓存：EDX 同样布局
    cmp dword [e5EDX], 0
    je .rv_amd_l2
    PRINTL LK_szAmdL1I
    mov ecx, [e5EDX]
    shr ecx, 24
    call PrintDec
    PRINT szKBComma
    mov ecx, [e5EDX]
    shr ecx, 16
    and ecx, 0FFh
    call PrintDec
    PRINTL LK_szWays
    mov ecx, [e5EDX]
    and ecx, 0FFh
    call PrintDec
    PRINTL LK_szBytesUnit
    NL

.rv_amd_l2:
    ; L2 缓存：ECX[31:16]=KB，[7:0]=行大小；相联度为旧式编码，仅给出原始描述符
    cmp dword [e6ECX], 0
    je .rv_amd_l3
    PRINTL LK_szAmdL2
    mov ecx, [e6ECX]
    shr ecx, 16
    call PrintDec
    PRINT szKBComma
    mov ecx, [e6ECX]
    and ecx, 0FFh
    call PrintDec
    PRINTL LK_szBytesUnit
    PRINT szDescEcx
    mov ecx, [e6ECX]
    mov edx, 8
    call PrintHex0x
    PRINT szRParen
    NL

.rv_amd_l3:
    ; L3 缓存：EDX[31:18]=512KB 单位，[7:0]=行大小
    cmp dword [e6EDX], 0
    je .rv_exit
    PRINTL LK_szAmdL3
    mov ecx, [e6EDX]
    shr ecx, 18
    shl ecx, 9                       ; ×512 KB
    call PrintDec
    PRINT szKBComma
    mov ecx, [e6EDX]
    and ecx, 0FFh
    call PrintDec
    PRINTL LK_szBytesUnit
    PRINT szDescEdx
    mov ecx, [e6EDX]
    mov edx, 8
    call PrintHex0x
    PRINT szRParen
    NL

.rv_exit:
    add rsp, 28h
    ret
