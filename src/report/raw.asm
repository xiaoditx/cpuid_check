; ===========================================================================
; raw.asm - --raw 模式：输出未经解析的原始 CPUID 寄存器（.text）
; 枚举全部基础叶与扩展叶；对有子叶语义的叶按 CPUID 规范逐个子叶枚举
; ===========================================================================
section .text

; ---------------------------------------------------------------------------
; DumpRaw - 输出原始 CPUID 转储
; ---------------------------------------------------------------------------
DumpRaw:
    push rbx
    push rbp
    push rsi
    push rdi
    push r12
    push r13
    sub rsp, 28h

    PRINTL LK_szRawTitle
    PRINTL LK_szRawScope

    ; 最高基础功能号
    xor eax, eax
    xor ecx, ecx
    cpuid
    mov r12d, eax
    xor ebx, ebx                    ; leaf = 0
.dr_basic:
    cmp ebx, r12d
    ja .dr_ext
    mov edi, ebx
    call DumpLeaf
    inc ebx
    jmp .dr_basic

.dr_ext:
    mov eax, 80000000h
    xor ecx, ecx
    cpuid
    mov r12d, eax
    cmp r12d, 80000000h
    jb .dr_done                     ; 无扩展叶
    mov ebx, 80000000h
.dr_ext_loop:
    cmp ebx, r12d
    ja .dr_done
    mov edi, ebx
    call DumpLeaf
    inc ebx
    jmp .dr_ext_loop

.dr_done:
    NL
    add rsp, 28h
    pop r13
    pop r12
    pop rdi
    pop rsi
    pop rbp
    pop rbx
    ret

; ---------------------------------------------------------------------------
; DumpLeaf - 输出单个叶（含其子叶）的原始寄存器
; 输入: EDI = 叶号
; 子叶枚举方式（EBP 模式）：
;   0 = 只取子叶 0
;   1 = CPUID 0x04：EAX[4:0] == 0 表示结束
;   2 = CPUID 0x0B / 0x1F：EBX == 0 表示结束
;   3 = CPUID 0x0D：EAX|EBX == 0 表示结束
; CPUID 0x07 / 0x14 / 0x1D 由子叶 0 的 EAX 给出最大子叶号
; ---------------------------------------------------------------------------
DumpLeaf:
    push rbx
    push rbp
    push rsi
    push rdi
    push r12
    push r13
    sub rsp, 28h

    mov r12d, edi                   ; 叶号
    xor ebp, ebp                    ; 枚举模式
    xor esi, esi                    ; 最大子叶号

    cmp r12d, 04h
    jne .dl_c7
    mov ebp, 1
    mov esi, 63
    jmp .dl_begin
.dl_c7:
    cmp r12d, 07h
    jne .dl_c14
    mov eax, 07h
    xor ecx, ecx
    cpuid
    and eax, 1                      ; EAX[0] = 最大子叶号
    mov esi, eax
    jmp .dl_begin
.dl_c14:
    cmp r12d, 14h
    je .dl_maxsub
    cmp r12d, 1Dh
    je .dl_maxsub
    cmp r12d, 0Bh
    je .dl_c0b
    cmp r12d, 1Fh
    je .dl_c0b
    cmp r12d, 0Dh
    jne .dl_begin
    mov ebp, 3
    mov esi, 63
    jmp .dl_begin
.dl_c0b:
    mov ebp, 2
    mov esi, 63
    jmp .dl_begin
.dl_maxsub:
    mov eax, r12d
    xor ecx, ecx
    cpuid
    and eax, 3Fh                    ; 子叶 0 的 EAX = 最大子叶号
    mov esi, eax

.dl_begin:
    xor r13d, r13d                  ; subleaf
.dl_loop:
    mov eax, r12d
    mov ecx, r13d
    cpuid
    mov [rawEAX], eax
    mov [rawEBX], ebx
    mov [rawECX], ecx
    mov [rawEDX], edx

    ; 结束判断：到达终止项时不输出
    cmp ebp, 1
    jne .dl_t2
    mov eax, [rawEAX]
    and eax, 1Fh
    jz .dl_done
    jmp .dl_print
.dl_t2:
    cmp ebp, 2
    jne .dl_t3
    cmp dword [rawEBX], 0
    je .dl_done
    jmp .dl_print
.dl_t3:
    cmp ebp, 3
    jne .dl_print
    mov eax, [rawEAX]
    or eax, [rawEBX]
    jz .dl_done

.dl_print:
    PRINT szRawLeaf
    mov ecx, r12d
    mov edx, 8
    call PrintHexN
    PRINT szRawSubleaf
    mov ecx, r13d
    mov edx, 2
    call PrintHexN
    PRINT szRawEAX
    mov ecx, [rawEAX]
    mov edx, 8
    call PrintHexN
    PRINT szRawEBX
    mov ecx, [rawEBX]
    mov edx, 8
    call PrintHexN
    PRINT szRawECX
    mov ecx, [rawECX]
    mov edx, 8
    call PrintHexN
    PRINT szRawEDX
    mov ecx, [rawEDX]
    mov edx, 8
    call PrintHexN
    NL

    inc r13d
    cmp r13d, esi
    jbe .dl_loop
.dl_done:
    add rsp, 28h
    pop r13
    pop r12
    pop rdi
    pop rsi
    pop rbp
    pop rbx
    ret
