; ===========================================================================
; args.asm - 命令行参数解析、处理器绑定、帮助/版本/错误输出（.text）
; 所有子程序遵守 Win64 调用约定：RCX/RDX/R8/R9 传参，RBX/RBP/RDI/RSI/R12-R15 保持
; ===========================================================================
section .text

; ---------------------------------------------------------------------------
; StrEq - 比较两个以 null 结尾的字符串
; 输入: RCX, RDX = 字符串地址   输出: EAX = 1 相等 / 0 不等
; ---------------------------------------------------------------------------
StrEq:
    push rsi
    push rdi
    mov rsi, rcx
    mov rdi, rdx
.se_loop:
    mov al, [rsi]
    cmp al, [rdi]
    jne .se_no
    test al, al
    jz .se_yes
    inc rsi
    inc rdi
    jmp .se_loop
.se_no:
    xor eax, eax
    pop rdi
    pop rsi
    ret
.se_yes:
    mov eax, 1
    pop rdi
    pop rsi
    ret

; ---------------------------------------------------------------------------
; ParseUint - 解析无符号整数（十进制，或 0x 前缀的十六进制）
; 输入: RCX = 字符串   输出: EAX = 数值, EDX = 1 成功 / 0 非法
; ---------------------------------------------------------------------------
ParseUint:
    push rbx
    mov r8, rcx
    mov ebx, 10                     ; 进制
    cmp byte [r8], '0'
    jne .pu_digits
    mov al, [r8+1]
    and al, 0DFh                    ; 兼容大写 X
    cmp al, 'X'
    jne .pu_digits
    mov ebx, 16
    add r8, 2
.pu_digits:
    xor eax, eax                    ; 累加值
    xor r9d, r9d                    ; 已处理字符数
.pu_loop:
    movzx ecx, byte [r8]
    test cl, cl
    jz .pu_finish
    cmp cl, '0'
    jb .pu_bad
    cmp cl, '9'
    ja .pu_alpha
    sub cl, '0'
    jmp .pu_acc
.pu_alpha:
    and cl, 0DFh
    cmp cl, 'A'
    jb .pu_bad
    cmp cl, 'F'
    ja .pu_bad
    sub cl, 'A'-10
.pu_acc:
    cmp ebx, 16
    je .pu_add
    cmp cl, 9                       ; 十进制下不接受字母
    ja .pu_bad
.pu_add:
    imul eax, ebx
    movzx ecx, cl
    add eax, ecx
    inc r9d
    inc r8
    cmp r9d, 12                     ; 长度上限，防溢出
    ja .pu_bad
    jmp .pu_loop
.pu_finish:
    test r9d, r9d
    jz .pu_bad
    mov edx, 1
    pop rbx
    ret
.pu_bad:
    xor edx, edx
    pop rbx
    ret

; ---------------------------------------------------------------------------
; GetToken - 从命令行缓冲区取下一个 token（原地去掉成对引号与结尾空格）
; 输入: RSI = 扫描位置   输出: RAX = token 地址（0 = 没有更多）, RSI = 新扫描位置
; ---------------------------------------------------------------------------
GetToken:
    push rbx
    push r12
    push r13
.gt_skip:
    mov al, [rsi]
    cmp al, ' '
    je .gt_adv
    cmp al, 9
    je .gt_adv
    test al, al
    jz .gt_none
    jmp .gt_start
.gt_adv:
    inc rsi
    jmp .gt_skip
.gt_start:
    mov r13, rsi                    ; token 起点
    cmp byte [rsi], '"'
    jne .gt_plain
    ; 引号包裹：内容左移到引号位置，去掉两侧引号
    mov rbx, rsi
    lea r12, [rsi+1]
.gt_qcopy:
    mov al, [r12]
    test al, al
    jz .gt_qdone
    cmp al, '"'
    je .gt_qend
    mov [rbx], al
    inc rbx
    inc r12
    jmp .gt_qcopy
.gt_qend:
    inc r12                         ; 跳过结尾引号
.gt_qdone:
    mov byte [rbx], 0
    mov rsi, r12
    jmp .gt_ret
.gt_plain:
    mov rdx, rsi
.gt_scan:
    mov al, [rdx]
    test al, al
    jz .gt_end                      ; 结尾：RSI 停在 0 处，下次调用即结束
    cmp al, ' '
    je .gt_term
    cmp al, 9
    je .gt_term
    inc rdx
    jmp .gt_scan
.gt_term:
    mov byte [rdx], 0
    inc rdx
.gt_end:
    mov rsi, rdx
.gt_ret:
    mov rax, r13
    pop r13
    pop r12
    pop rbx
    ret
.gt_none:
    xor eax, eax
    pop r13
    pop r12
    pop rbx
    ret

; ---------------------------------------------------------------------------
; PrintHelp - 输出帮助（stdout）
; ---------------------------------------------------------------------------
PrintHelp:
    sub rsp, 28h
    PRINTL LK_szHelpTitle
    PRINTL LK_szHelpUsage
    PRINTL LK_szHelpRaw
    PRINTL LK_szHelpCpu
    PRINTL LK_szHelpOneCpu
    PRINTL LK_szHelpScan
    PRINTL LK_szHelpVersion
    PRINTL LK_szHelpLang
    PRINTL LK_szHelpSetLang
    PRINTL LK_szHelpResetLang
    PRINTL LK_szHelpHelp
    PRINTL LK_szHelpNote1
    PRINTL LK_szHelpNote2
    PRINTL LK_szHelpNote3
    add rsp, 28h
    ret

; ---------------------------------------------------------------------------
; PrintVersion - 输出版本信息（stdout）
; ---------------------------------------------------------------------------
PrintVersion:
    sub rsp, 28h
    PRINTL LK_szVerTitle
    PRINTL LK_szVerLicense
    PRINTL LK_szVerBuilder
    PRINTL LK_szVerDate
    PRINTL LK_szVerToolchain
    PRINTL LK_szVerPlatform
    add rsp, 28h
    ret

; ---------------------------------------------------------------------------
; ParseArgs - 解析命令行参数
; 输出: EAX = ARG_MODE_REPORT 继续正常流程
;              ARG_MODE_EXIT0  已输出帮助/版本，退出码 0
;              ARG_MODE_EXIT1  参数错误（已写 stderr），退出码 1
; ---------------------------------------------------------------------------
ParseArgs:
    push rbx
    push rbp
    push rsi
    push rdi
    push r12
    push r13
    sub rsp, 28h

    ; 默认值：单处理器模式，绑定 0 号逻辑处理器
    mov dword [argRaw], 0
    mov dword [argCpu], 0
    mov dword [argOneCpu], 0
    mov dword [argScan], 0

    ; 取命令行并复制到自有缓冲区（原地分词需要可写内存）
    lea rcx, [rel cmdLineBuf]
    mov edx, 512
    call CopyCmdLine
    lea rsi, [rel cmdLineBuf]

    ; 第一个 token 是程序名，跳过
    call GetToken
    test rax, rax
    jz .pa_ok

.pa_next:
    call GetToken
    test rax, rax
    jz .pa_ok
    mov r12, rax                    ; 当前选项 token
    mov r13, rsi                    ; 保存扫描位置

    mov rcx, r12                    ; --raw
    lea rdx, [rel szOptRaw]
    call StrEq
    test eax, eax
    jnz .pa_set_raw
    mov rcx, r12                    ; -r
    lea rdx, [rel szOptRawShort]
    call StrEq
    test eax, eax
    jnz .pa_set_raw
    mov rcx, r12                    ; --help
    lea rdx, [rel szOptHelp]
    call StrEq
    test eax, eax
    jnz .pa_help
    mov rcx, r12                    ; -h
    lea rdx, [rel szOptHelpShort]
    call StrEq
    test eax, eax
    jnz .pa_help
    mov rcx, r12                    ; --version
    lea rdx, [rel szOptVersion]
    call StrEq
    test eax, eax
    jnz .pa_version
    mov rcx, r12                    ; --one-cpu
    lea rdx, [rel szOptOneCpu]
    call StrEq
    test eax, eax
    jnz .pa_onecpu
    mov rcx, r12                    ; --cpu <index>
    lea rdx, [rel szOptCpu]
    call StrEq
    test eax, eax
    jnz .pa_cpu
    mov rcx, r12                    ; --scan
    lea rdx, [rel szOptScan]
    call StrEq
    test eax, eax
    jnz .pa_scan
    mov rcx, r12                    ; --lang <code>
    lea rdx, [rel szOptLang]
    call StrEq
    test eax, eax
    jnz .pa_lang
    mov rcx, r12                    ; --set-lang <code>
    lea rdx, [rel szOptSetLang]
    call StrEq
    test eax, eax
    jnz .pa_setlang
    mov rcx, r12                    ; --reset-lang
    lea rdx, [rel szOptResetLang]
    call StrEq
    test eax, eax
    jnz .pa_resetlang

    ; 其余一律视为无法识别
    PRINTLE LK_szErrUnknown
    mov rcx, r12
    call PrintStrErr
    jmp .pa_err_line

.pa_set_raw:
    mov dword [argRaw], 1
    jmp .pa_cont
.pa_onecpu:
    mov dword [argOneCpu], 1
    mov dword [argCpu], 0           ; --one-cpu 等价于 --cpu 0
    jmp .pa_cont
.pa_scan:
    mov dword [argScan], 1
    jmp .pa_cont
.pa_help:
    call PrintHelp
    mov eax, ARG_MODE_EXIT0
    jmp .pa_exit
.pa_version:
    call PrintVersion
    mov eax, ARG_MODE_EXIT0
    jmp .pa_exit

; ---- 界面语言：本次生效 / 写入偏好 / 清除偏好 ----
.pa_lang:
    mov rsi, r13
    call GetToken
    test rax, rax
    jz .pa_missing
    mov rbx, rax
    mov r13, rsi
    mov rcx, rbx
    call LangSetByCode
    test eax, eax
    jnz .pa_badlang
    jmp .pa_cont

.pa_setlang:
    mov rsi, r13
    call GetToken
    test rax, rax
    jz .pa_missing
    mov rbx, rax
    mov r13, rsi
    mov rcx, rbx
    call LangSetByCode
    test eax, eax
    jnz .pa_badlang
    mov rcx, rbx
    call LangWritePref
    test eax, eax
    jnz .pa_regfail
    PRINTL LK_szLangSet
    mov rcx, rbx
    lea rdx, [rel szLangCodeAuto]
    call StrEq
    test eax, eax
    jz .pa_setlang_code
    PRINTL LK_szLangAuto
    jmp .pa_setlang_nl
.pa_setlang_code:
    mov rcx, rbx
    call PrintStr
.pa_setlang_nl:
    NL
    mov eax, ARG_MODE_EXIT0
    jmp .pa_exit

.pa_resetlang:
    call LangDeletePref
    call LangApplySystem
    PRINTL LK_szLangReset
    mov eax, ARG_MODE_EXIT0
    jmp .pa_exit

.pa_badlang:
    PRINTLE LK_szErrLang
    mov rcx, rbx
    call PrintStrErr
    jmp .pa_err_line

.pa_regfail:
    PRINTLE LK_szErrRegWrite
    jmp .pa_err_line

.pa_cpu:
    mov rsi, r13
    call GetToken
    test rax, rax
    jz .pa_missing
    mov rbx, rax                    ; 数值 token
    mov r13, rsi
    mov rcx, rbx
    call ParseUint
    test edx, edx
    jz .pa_badnum
    cmp eax, 63
    ja .pa_range
    mov [argCpu], eax
    jmp .pa_cont

.pa_missing:
    PRINTLE LK_szErrMissing
    mov rcx, r12
    call PrintStrErr
    jmp .pa_err_line
.pa_badnum:
    PRINTLE LK_szErrNumber
    mov rcx, rbx
    call PrintStrErr
    jmp .pa_err_line
.pa_range:
    PRINTLE LK_szErrCpuRange
.pa_err_line:
    lea rcx, [rel szNewLine]
    call PrintStrErr
    mov eax, ARG_MODE_EXIT1
    jmp .pa_exit

.pa_cont:
    mov rsi, r13
    jmp .pa_next

.pa_ok:
    mov eax, ARG_MODE_REPORT
.pa_exit:
    add rsp, 28h
    pop r13
    pop r12
    pop rdi
    pop rsi
    pop rbp
    pop rbx
    ret

; ---------------------------------------------------------------------------
; BindCpu - 把当前线程绑定到 argCpu 指定的逻辑处理器
; 输出: EAX = 0 成功 / 1 失败（已写 stderr）
; ---------------------------------------------------------------------------
BindCpu:
    push rbx
    push r12
    sub rsp, 28h

    ; 取进程可用处理器掩码
    call GetCurrentProcess
    mov rcx, rax
    lea rdx, [rel procMask]
    lea r8, [rel sysMask]
    call GetProcessAffinityMask
    test eax, eax
    jz .bc_fail                    ; 查询失败则放弃绑定，不视为错误

    ; 目标位 = 1 << argCpu
    mov r12d, [argCpu]
    mov rax, 1
    mov ecx, r12d
    shl rax, cl
    test [procMask], rax
    jz .bc_unavail

    mov rbx, rax
    call GetCurrentThread
    mov rcx, rax
    mov rdx, rbx
    call SetThreadAffinityMask
    test rax, rax
    jz .bc_unavail
    xor eax, eax
    jmp .bc_exit
.bc_unavail:
    PRINTLE LK_szErrCpuUnavail
    lea rcx, [rel szNewLine]
    call PrintStrErr
    mov eax, 1
    jmp .bc_exit
.bc_fail:
    xor eax, eax
.bc_exit:
    add rsp, 28h
    pop r12
    pop rbx
    ret
