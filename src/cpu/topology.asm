; ===========================================================================
; src/cpu/topology.asm - 拓扑采集（.text）
; 优先使用 CPUID 0x1F（V2 扩展拓扑），其次 0x0B，均不可用时回退到 0x01 EBX
; 所有子程序遵守 Win64 调用约定：RCX/RDX/R8/R9 传参，RBX/RBP/RDI/RSI/R12-R15 保持
; ===========================================================================
section .text

; ---------------------------------------------------------------------------
; CollectTopology - 采集当前处理器的拓扑层级
; 输入: RCX = TOPO_INFO 缓冲地址
; 说明: 除调用方给出的缓冲外不写任何全局变量，可在多处理器扫描中反复调用
; ---------------------------------------------------------------------------
CollectTopology:
    push rbx
    push rbp
    push rsi
    push rdi
    sub rsp, 28h

    mov rsi, rcx                    ; 结果缓冲

    ; 清零
    mov rdi, rsi
    xor eax, eax
    mov ecx, TOPO_INFO_size / 4
    rep stosd

    ; 最大基础功能号
    xor eax, eax
    xor ecx, ecx
    cpuid
    mov ebp, eax

    cmp ebp, 1Fh
    jae .ct_leaf1f
    cmp ebp, 0Bh
    jae .ct_leaf0b
    jmp .ct_fallback

.ct_leaf1f:
    mov r8d, 1Fh                    ; 叶号
    jmp .ct_enum
.ct_leaf0b:
    mov r8d, 0Bh
.ct_enum:
    mov [rsi+TOPO_INFO.leafUsed], r8d
    xor r9d, r9d                    ; 子叶号
.ct_loop:
    mov eax, r8d
    mov ecx, r9d
    cpuid
    mov [rsi+TOPO_INFO.apicId], edx ; 各子叶返回的 x2APIC ID 相同

    mov r10d, eax
    and r10d, 1Fh                   ; 该层占用的位宽（shift）
    mov eax, ecx
    shr eax, 8
    and eax, 0FFh                   ; 层级类型，0 表示枚举结束
    jz .ct_summary

    mov r11d, [rsi+TOPO_INFO.levelCount]
    cmp r11d, TOPO_MAX_LEVELS
    jae .ct_summary
    mov [rsi + TOPO_INFO.lvlType + r11*4], eax
    mov [rsi + TOPO_INFO.lvlShift + r11*4], r10d
    mov [rsi + TOPO_INFO.lvlCount + r11*4], ebx
    inc r11d
    mov [rsi+TOPO_INFO.levelCount], r11d

    inc r9d
    jmp .ct_loop

.ct_summary:
    ; 由层级推导线程 / 核心 / 晶粒数量
    xor r9d, r9d
.ct_sum_loop:
    cmp r9d, [rsi+TOPO_INFO.levelCount]
    jae .ct_sum_done
    mov eax, [rsi + TOPO_INFO.lvlType + r9*4]
    mov edx, [rsi + TOPO_INFO.lvlCount + r9*4]
    cmp eax, TOPO_TYPE_SMT
    jne .ct_sum_core
    mov [rsi+TOPO_INFO.threadCount], edx
    jmp .ct_sum_next
.ct_sum_core:
    cmp eax, TOPO_TYPE_CORE
    jne .ct_sum_die
    mov [rsi+TOPO_INFO.coreCount], edx
    jmp .ct_sum_next
.ct_sum_die:
    cmp eax, TOPO_TYPE_DIE
    jne .ct_sum_next
    mov [rsi+TOPO_INFO.dieCount], edx
.ct_sum_next:
    inc r9d
    jmp .ct_sum_loop
.ct_sum_done:
    ; 无 SMT 层：线程数 = 核心数；无晶粒层：晶粒数 = 1
    cmp dword [rsi+TOPO_INFO.threadCount], 0
    jne .ct_fix_die
    mov eax, [rsi+TOPO_INFO.coreCount]
    mov [rsi+TOPO_INFO.threadCount], eax
.ct_fix_die:
    cmp dword [rsi+TOPO_INFO.dieCount], 0
    jne .ct_exit
    mov dword [rsi+TOPO_INFO.dieCount], 1
    jmp .ct_exit

.ct_fallback:
    ; 无 0x1F / 0x0B：退化为 0x01 EBX 的旧式字段
    cmp ebp, 1
    jb .ct_exit
    mov eax, 1
    xor ecx, ecx
    cpuid
    mov eax, ebx
    shr eax, 16
    and eax, 0FFh                   ; EBX[23:16] = 封装内逻辑处理器数
    mov [rsi+TOPO_INFO.threadCount], eax
    mov eax, ebx
    shr eax, 24                     ; EBX[31:24] = 初始 APIC ID
    mov [rsi+TOPO_INFO.apicId], eax
    mov dword [rsi+TOPO_INFO.dieCount], 1

.ct_exit:
    add rsp, 28h
    pop rdi
    pop rsi
    pop rbp
    pop rbx
    ret
