; ===========================================================================
; cli/lang.asm - 运行时界面语言：选择、命令行预扫描、注册表持久化（.text）
;
; 语言来源优先级（高到低）：
;   --lang / --set-lang 参数  >  HKCU\Software\cpuid_check\Lang  >  系统 UI 语言  >  英语
; 语言切换只需把 langBase 指向对应语言的指针块，并同步含界面文本的索引表。
; ===========================================================================
section .text

; ---------------------------------------------------------------------------
; CopyCmdLine - 把 GetCommandLineA 的结果复制到自有缓冲区
; 输入: RCX = 目标缓冲区, EDX = 缓冲区上限（含结尾 0）
; ---------------------------------------------------------------------------
CopyCmdLine:
    push rbx
    push rsi
    push rdi
    sub rsp, 20h
    mov rdi, rcx
    mov ebx, edx
    call GetCommandLineA
    mov rsi, rax
    dec ebx                         ; 预留结尾 0
.cc_loop:
    test ebx, ebx
    jz .cc_done
    mov al, [rsi]
    mov [rdi], al
    test al, al
    jz .cc_done
    inc rsi
    inc rdi
    dec ebx
    jmp .cc_loop
.cc_done:
    mov byte [rdi], 0
    add rsp, 20h
    pop rdi
    pop rsi
    pop rbx
    ret

; ---------------------------------------------------------------------------
; LangSetBase - 切到指定语言块，并同步含界面文本的索引表
; 输入: RAX = 语言指针块首地址（langBlockZh / langBlockEn / langBlockJa）
; 输出: 无（langBase 与各索引表已更新）
; ---------------------------------------------------------------------------
LangSetBase:
    mov [langBase], rax
    mov r8, rax

    ; 厂商标识名表 0 号槽位 = 未知厂商
    mov rax, [r8 + LK_szUnknown]
    mov [vendorNameTable], rax

    ; 缓存类型名（按 CACHE_TYPE 序号）
    mov rax, [r8 + LK_szNone]
    mov [cacheTypeNames], rax
    mov rax, [r8 + LK_szCacheData]
    mov [cacheTypeNames + 8], rax
    mov rax, [r8 + LK_szCacheInst]
    mov [cacheTypeNames + 16], rax
    mov rax, [r8 + LK_szCacheUnified]
    mov [cacheTypeNames + 24], rax

    ; 处理器类型名（按 CPUID 0x01 EAX[13:12]）
    mov rax, [r8 + LK_szTypeOEM]
    mov [typeNames], rax
    mov rax, [r8 + LK_szTypeOD]
    mov [typeNames + 8], rax
    mov rax, [r8 + LK_szTypeDual]
    mov [typeNames + 16], rax
    mov rax, [r8 + LK_szTypeReserved]
    mov [typeNames + 24], rax

    ; 拓扑层级类型名（0 = 其他，1 = SMT，2 = 核心，3 = 模块，4 = 瓦片，5 = 晶粒）
    mov rax, [r8 + LK_szTopoTypeOther]
    mov [topoTypeNames], rax
    mov rax, [r8 + LK_szTopoTypeSmt]
    mov [topoTypeNames + 8], rax
    mov rax, [r8 + LK_szTopoTypeCore]
    mov [topoTypeNames + 16], rax
    mov rax, [r8 + LK_szTopoTypeModule]
    mov [topoTypeNames + 24], rax
    mov rax, [r8 + LK_szTopoTypeTile]
    mov [topoTypeNames + 32], rax
    mov rax, [r8 + LK_szTopoTypeDie]
    mov [topoTypeNames + 40], rax
    ret

; ---------------------------------------------------------------------------
; LangApplySystem - 按系统 UI 语言设置界面语言（不支持的语种回退英语）
; ---------------------------------------------------------------------------
LangApplySystem:
    sub rsp, 28h
    call GetUserDefaultUILanguage
    and eax, 3FFh                   ; PRIMARYLANGID
    cmp eax, 04h                    ; LANG_CHINESE
    je .as_zh
    cmp eax, 11h                    ; LANG_JAPANESE
    je .as_ja
    lea rax, [rel langBlockEn]       ; 其余（含 LANG_ENGLISH）一律英语
    jmp .as_set
.as_zh:
    lea rax, [rel langBlockZh]
    jmp .as_set
.as_ja:
    lea rax, [rel langBlockJa]
.as_set:
    call LangSetBase
    add rsp, 28h
    ret

; ---------------------------------------------------------------------------
; LangSetByCode - 按语言代码切换界面语言
; 输入: RCX = 语言代码字符串（zh / en / ja / auto）
; 输出: EAX = 0 成功, 1 不支持的代码（此时语言保持不变）
; ---------------------------------------------------------------------------
LangSetByCode:
    push rbx
    push r12
    sub rsp, 28h
    mov r12, rcx
    mov rcx, r12
    lea rdx, [rel szLangCodeZh]
    call StrEq
    test eax, eax
    jnz .sc_zh
    mov rcx, r12
    lea rdx, [rel szLangCodeEn]
    call StrEq
    test eax, eax
    jnz .sc_en
    mov rcx, r12
    lea rdx, [rel szLangCodeJa]
    call StrEq
    test eax, eax
    jnz .sc_ja
    mov rcx, r12
    lea rdx, [rel szLangCodeAuto]
    call StrEq
    test eax, eax
    jnz .sc_auto
    mov eax, 1
    jmp .sc_exit
.sc_zh:
    lea rax, [rel langBlockZh]
    jmp .sc_set
.sc_en:
    lea rax, [rel langBlockEn]
    jmp .sc_set
.sc_ja:
    lea rax, [rel langBlockJa]
.sc_set:
    call LangSetBase
    xor eax, eax
    jmp .sc_exit
.sc_auto:
    call LangApplySystem
    xor eax, eax
.sc_exit:
    add rsp, 28h
    pop r12
    pop rbx
    ret

; ---------------------------------------------------------------------------
; LangReadPref - 从注册表读取语言偏好
; 输出: EAX = 0 已读到并生效, 1 无偏好或代码无法识别（语言保持不变）
; ---------------------------------------------------------------------------
LangReadPref:
    sub rsp, 48h
    mov dword [langRegSize], 16     ; 缓冲区大小（RegGetValueA 会回写实际长度）
    lea rax, [rel langRegSize]
    mov [rsp+30h], rax              ; pcbData
    mov qword [rsp+20h], 0          ; pdwType = NULL
    lea rax, [rel langPrefBuf]
    mov [rsp+28h], rax              ; pvData
    mov rcx, 0FFFFFFFF80000001h     ; HKEY_CURRENT_USER
    lea rdx, [rel szRegSubKey]
    lea r8, [rel szRegValueLang]
    mov r9d, 2                      ; RRF_RT_REG_SZ
    call RegGetValueA
    test eax, eax
    jnz .rp_fail
    mov byte [langPrefBuf+15], 0    ; 防御：保证以 0 结尾
    lea rcx, [rel langPrefBuf]
    call LangSetByCode
    test eax, eax
    jz .rp_ok
.rp_fail:
    mov eax, 1
    jmp .rp_exit
.rp_ok:
    xor eax, eax
.rp_exit:
    add rsp, 48h
    ret

; ---------------------------------------------------------------------------
; LangWritePref - 把语言偏好写入注册表（REG_SZ）
; 输入: RCX = 语言代码字符串（zh / en / ja / auto）
; 输出: EAX = 0 成功, 1 失败
; ---------------------------------------------------------------------------
LangWritePref:
    push rbx
    push r12
    sub rsp, 48h
    mov r12, rcx
    mov rcx, r12
    call StrLen
    inc rax                         ; 含结尾 0
    mov [rsp+28h], rax              ; cbData
    mov [rsp+20h], r12              ; lpData
    mov rcx, 0FFFFFFFF80000001h     ; HKEY_CURRENT_USER
    lea rdx, [rel szRegSubKey]
    lea r8, [rel szRegValueLang]
    mov r9d, 1                      ; REG_SZ
    call RegSetKeyValueA
    test eax, eax
    jnz .wp_fail
    xor eax, eax
    jmp .wp_exit
.wp_fail:
    mov eax, 1
.wp_exit:
    add rsp, 48h
    pop r12
    pop rbx
    ret

; ---------------------------------------------------------------------------
; LangDeletePref - 清除注册表中的语言偏好（值不存在不算错误）
; ---------------------------------------------------------------------------
LangDeletePref:
    sub rsp, 28h
    mov rcx, 0FFFFFFFF80000001h     ; HKEY_CURRENT_USER
    lea rdx, [rel szRegSubKey]
    lea r8, [rel szRegValueLang]
    call RegDeleteKeyValueA
    add rsp, 28h
    ret

; ---------------------------------------------------------------------------
; InitLanguage - 在解析参数前确定界面语言
; 顺序：系统语言 → 注册表偏好 → 命令行 --lang / --set-lang / --reset-lang
;       （命令行后出现者覆盖先出现者；不支持的代码留给 ParseArgs 报错）
; ---------------------------------------------------------------------------
InitLanguage:
    push rbx
    push rsi
    push r12
    sub rsp, 20h

    call LangApplySystem
    call LangReadPref

    lea rcx, [rel langScanBuf]
    mov edx, 512
    call CopyCmdLine
    lea rsi, [rel langScanBuf]
    call GetToken                   ; 跳过程序名
.il_scan:
    call GetToken
    test rax, rax
    jz .il_done
    mov r12, rax
    mov rcx, r12
    lea rdx, [rel szOptResetLang]
    call StrEq
    test eax, eax
    jnz .il_reset
    mov rcx, r12
    lea rdx, [rel szOptLang]
    call StrEq
    test eax, eax
    jnz .il_take
    mov rcx, r12
    lea rdx, [rel szOptSetLang]
    call StrEq
    test eax, eax
    jz .il_scan
.il_take:
    call GetToken
    test rax, rax
    jz .il_done
    mov rcx, rax
    call LangSetByCode
    jmp .il_scan
.il_reset:
    call LangApplySystem
    jmp .il_scan
.il_done:
    add rsp, 20h
    pop r12
    pop rsi
    pop rbx
    ret
