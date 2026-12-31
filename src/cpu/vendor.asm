; ===========================================================================
; src/cpu/vendor.asm - 厂商识别（.text）
; 所有子程序遵守 Win64 调用约定：RCX/RDX/R8/R9 传参，RBX/RBP/RDI/RSI/R12-R15 保持
; ===========================================================================
section .text

; ---------------------------------------------------------------------------
; DetectVendorById - 把 CPUID 0x00 的 12 字节厂商 ID 归一化为内部标识
; 输入: RCX = 以 null 结尾的厂商 ID 字符串
; 输出: EAX = VENDOR_*（未收录时为 VENDOR_UNKNOWN）
; ---------------------------------------------------------------------------
DetectVendorById:
    push rbx
    push r12
    push r13
    sub rsp, 20h

    mov r13, rcx                    ; 厂商 ID 字符串
    lea rbx, [rel vendorTable]
    mov r12d, VENDOR_TABLE_COUNT
.dv_loop:
    test r12d, r12d
    jz .dv_unknown
    mov rcx, r13
    mov rdx, [rbx + FEATURE_ENTRY.namePtr]
    call StrEq
    test eax, eax
    jnz .dv_hit
    add rbx, FEATURE_ENTRY_size
    dec r12d
    jmp .dv_loop

.dv_hit:
    mov eax, [rbx + FEATURE_ENTRY.bit]
    jmp .dv_exit
.dv_unknown:
    xor eax, eax
.dv_exit:
    add rsp, 20h
    pop r13
    pop r12
    pop rbx
    ret
