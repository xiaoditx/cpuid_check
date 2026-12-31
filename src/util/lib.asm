; ===========================================================================
; lib.asm - 输出与工具子程序（.text）
; 所有子程序遵守 Win64 调用约定：RCX/RDX/R8/R9 传参，RBX/RBP/RDI/RSI/R12-R15 保持
; ===========================================================================
section .text

; ---------------------------------------------------------------------------
; StrLen - 计算以 null 结尾字符串的长度
; 输入: RCX = 字符串地址   输出: RAX = 字节长度
; ---------------------------------------------------------------------------
StrLen:
    xor eax, eax
.sl_loop:
    cmp byte [rcx+rax], 0
    je .sl_done
    inc rax
    jmp .sl_loop
.sl_done:
    ret

; ---------------------------------------------------------------------------
; WriteStr - 向指定句柄输出以 null 结尾的 UTF-8 字符串（地址/句柄核心实现）
; 参数: RCX = 字符串地址, RDX = 文件句柄
; ---------------------------------------------------------------------------
WriteStr:
    push r12
    push r13
    sub rsp, 28h                    ; 32 字节 shadow space + 8 字节第 5 参数 + 对齐
    mov r12, rcx
    mov r13, rdx
    xor edx, edx
.ws_len:
    cmp byte [r12+rdx], 0
    je .ws_len_done
    inc rdx
    jmp .ws_len
.ws_len_done:
    mov rcx, r13                    ; hFile
    mov r8, rdx                     ; nNumberOfBytesToWrite
    mov rdx, r12                    ; lpBuffer
    xor r9d, r9d                    ; lpNumberOfBytesWritten
    mov qword [rsp+20h], NULL       ; lpOverlapped
    call WriteFile
    add rsp, 28h
    pop r13
    pop r12
    ret

; ---------------------------------------------------------------------------
; PrintStr - 输出到标准输出
; 参数: RCX = 字符串地址
; ---------------------------------------------------------------------------
PrintStr:
    mov rdx, [hStdOut]
    jmp WriteStr

; ---------------------------------------------------------------------------
; PrintStrErr - 输出到标准错误
; 参数: RCX = 字符串地址
; ---------------------------------------------------------------------------
PrintStrErr:
    mov rdx, [hStdErr]
    jmp WriteStr

; ---------------------------------------------------------------------------
; PrintHexN - 输出 ECX 中低 EDX 个十六进制数字（不含 0x 前缀）
; 参数: ECX = 数值, EDX = 位数（1..8）
; ---------------------------------------------------------------------------
PrintHexN:
    push rbx
    push r12
    push r13
    push r14
    sub rsp, 28h
    mov r13d, ecx                   ; 数值
    mov ebx, edx                    ; 位数
    lea r12, [rel hexBuf]
    lea r14, [rel hexDigits]
    mov byte [r12+rbx], 0           ; 结尾 null
    mov ecx, ebx
.phn_loop:
    test ecx, ecx
    jz .phn_done
    dec ecx
    mov eax, r13d
    and eax, 0Fh
    mov al, [r14+rax]
    mov [r12+rcx], al
    shr r13d, 4
    jmp .phn_loop
.phn_done:
    mov rcx, r12
    call PrintStr
    add rsp, 28h
    pop r14
    pop r13
    pop r12
    pop rbx
    ret

; ---------------------------------------------------------------------------
; PrintHex0x - 输出 "0x" + EDX 位十六进制
; 参数: ECX = 数值, EDX = 位数
; ---------------------------------------------------------------------------
PrintHex0x:
    push r12
    push r13
    sub rsp, 28h
    mov r12d, ecx
    mov r13d, edx
    lea rcx, [rel szHexPrefix]
    call PrintStr
    mov ecx, r12d
    mov edx, r13d
    call PrintHexN
    add rsp, 28h
    pop r13
    pop r12
    ret

; ---------------------------------------------------------------------------
; PrintDec - 输出 ECX 的十进制表示（32 位）
; ---------------------------------------------------------------------------
PrintDec:
    push rbx
    push r12
    push r13
    push r14
    sub rsp, 28h
    mov r13d, ecx
    lea r12, [rel decBuf]
    mov byte [r12+10], 0
    lea r14, [r12+9]
    xor ebx, ebx
.pd_loop:
    mov eax, r13d
    xor edx, edx
    mov ecx, 10
    div ecx                         ; EDX:EAX / 10
    mov r13d, eax
    add dl, '0'
    mov [r14], dl
    dec r14
    inc ebx
    test r13d, r13d
    jnz .pd_loop
    inc r14
    mov rcx, r14
    call PrintStr
    add rsp, 28h
    pop r14
    pop r13
    pop r12
    pop rbx
    ret

; ---------------------------------------------------------------------------
; PrintDec64 - 输出 RCX 的十进制表示（64 位）
; ---------------------------------------------------------------------------
PrintDec64:
    push rbx
    push r12
    push r13
    push r14
    sub rsp, 28h
    mov r13, rcx
    lea r12, [rel decBuf]
    mov byte [r12+23], 0
    lea r14, [r12+22]
    xor ebx, ebx
.pd64_loop:
    mov rax, r13
    xor edx, edx
    mov rcx, 10
    div rcx
    mov r13, rax
    add dl, '0'
    mov [r14], dl
    dec r14
    inc ebx
    test r13, r13
    jnz .pd64_loop
    inc r14
    mov rcx, r14
    call PrintStr
    add rsp, 28h
    pop r14
    pop r13
    pop r12
    pop rbx
    ret

; ---------------------------------------------------------------------------
; PrintDecPad - 输出 ECX 的十进制表示，右对齐到 EDX 指定的最小宽度
; 参数: ECX = 数值, EDX = 宽度（1..12，不足补前导空格）
; ---------------------------------------------------------------------------
PrintDecPad:
    push rbx
    push r12
    push r13
    push r14
    sub rsp, 28h
    mov r13d, ecx                   ; 数值
    mov r12d, edx                   ; 宽度
    lea r14, [rel decBuf]
    mov byte [r14+23], 0
    lea rbx, [r14+22]
    xor r8d, r8d                    ; 已写位数
.pdp_digits:
    mov eax, r13d
    xor edx, edx
    mov ecx, 10
    div ecx
    mov r13d, eax
    add dl, '0'
    mov [rbx], dl
    dec rbx
    inc r8d
    test r13d, r13d
    jnz .pdp_digits
.pdp_pad:
    cmp r8d, r12d
    jae .pdp_out
    mov byte [rbx], ' '
    dec rbx
    inc r8d
    jmp .pdp_pad
.pdp_out:
    inc rbx
    mov rcx, rbx
    call PrintStr
    add rsp, 28h
    pop r14
    pop r13
    pop r12
    pop rbx
    ret

; ---------------------------------------------------------------------------
; PrintFeatures - 输出特性表中所有置位的特性名（按 LINE_WIDTH 自动折行）
; 参数: RCX = 特性表首地址, EDX = 表项数, R8D = 特性位掩码
; ---------------------------------------------------------------------------
PrintFeatures:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15
    sub rsp, 28h + 8                ; shadow space + 8 字节局部变量
    mov rbx, rcx                    ; 表指针
    mov r12d, edx                   ; 剩余表项
    mov r13d, r8d                   ; 特性位
    xor ebp, ebp                    ; 当前行宽
    xor r14d, r14d                  ; 已输出个数
.pf_loop:
    test r12d, r12d
    jz .pf_done
    mov eax, [rbx + FEATURE_ENTRY.bit]
    test r13d, eax
    jz .pf_skip
    mov r15, [rbx + FEATURE_ENTRY.namePtr]
    mov rcx, r15
    call StrLen
    mov [rsp+32], rax               ; 保存名称长度
    test ebp, ebp
    jz .pf_print                    ; 行首不折行
    mov ecx, ebp
    add ecx, eax
    inc ecx
    cmp ecx, LINE_WIDTH
    jbe .pf_print
    NL
    xor ebp, ebp
.pf_print:
    test ebp, ebp
    jz .pf_nospace                  ; 行首不加前导空格
    lea rcx, [rel szSpace]
    call PrintStr
    inc ebp
.pf_nospace:
    mov rcx, r15
    call PrintStr
    mov rax, [rsp+32]
    add ebp, eax
    inc r14d
.pf_skip:
    add rbx, FEATURE_ENTRY_size
    dec r12d
    jmp .pf_loop
.pf_done:
    test r14d, r14d
    jnz .pf_exit
    PRINTL LK_szNone
.pf_exit:
    add rsp, 28h + 8
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret

; ---------------------------------------------------------------------------
; TrimBrand - 去掉 brandStr 的前导/尾随空格，结果地址存入 brandPtr
; ---------------------------------------------------------------------------
TrimBrand:
    push rbx
    push r12
    lea r12, [rel brandStr]
.trim_lead:
    mov al, [r12]
    test al, al
    jz .trim_exit                   ; 全空，保持默认值
    cmp al, ' '
    jne .trim_tail
    inc r12
    jmp .trim_lead
.trim_tail:
    mov rbx, r12
.trim_find_end:
    cmp byte [rbx], 0
    je .trim_back
    inc rbx
    jmp .trim_find_end
.trim_back:
    cmp rbx, r12
    jbe .trim_store
    cmp byte [rbx-1], ' '
    jne .trim_store
    dec rbx
    jmp .trim_back
.trim_store:
    mov byte [rbx], 0
    mov [brandPtr], r12
.trim_exit:
    pop r12
    pop rbx
    ret

; ---------------------------------------------------------------------------
; LookupModelName - 按 厂商 + Family/Model 查微架构码名
; 输入: ECX = 显示 Family, EDX = 显示 Model, R8D = 厂商标识（VENDOR_*）
; 输出: RAX = 码名地址（未命中返回 0）
; ---------------------------------------------------------------------------
LookupModelName:
    push rbx
    lea rbx, [rel modelTable]
    mov r9d, MODEL_COUNT
.lmn_loop:
    test r9d, r9d
    jz .lmn_none
    mov eax, [rbx + MODEL_ENTRY.vendor]
    test eax, eax                   ; 0 = 不限定厂商
    jz .lmn_family
    cmp eax, r8d
    jne .lmn_next
.lmn_family:
    mov eax, [rbx + MODEL_ENTRY.family]
    cmp eax, ecx
    jne .lmn_next
    mov eax, [rbx + MODEL_ENTRY.model]
    cmp eax, -1
    je .lmn_hit
    cmp eax, edx
    je .lmn_hit
.lmn_next:
    add rbx, MODEL_ENTRY_size
    dec r9d
    jmp .lmn_loop
.lmn_hit:
    mov rax, [rbx + MODEL_ENTRY.namePtr]
    pop rbx
    ret
.lmn_none:
    xor eax, eax
    pop rbx
    ret
