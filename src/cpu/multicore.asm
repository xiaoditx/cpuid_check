; ===========================================================================
; src/cpu/multicore.asm - 多逻辑处理器扫描与一致性对比（.text）
;
; 枚举 Windows 处理器组内的全部逻辑处理器，逐个绑核读取 CPUID 摘要，
; 写入 CPU_REC 数组，然后以 CPU 0 为基准标注差异类别。
;
; 所有子程序遵守 Win64 调用约定：RCX/RDX/R8/R9 传参，RBX/RBP/RDI/RSI/R12-R15 保持
; 注意：CPUID 会破坏 EBX，因此记录指针一律不放在 RBX 中。
; ===========================================================================
section .text

; ---------------------------------------------------------------------------
; ScanCpus - 枚举全部逻辑处理器并采集摘要
; 输出: cpuRecCount / scanGroupCount / diffUnion 已填好
; ---------------------------------------------------------------------------
ScanCpus:
    push rbx
    push rbp
    push rsi
    push rdi
    push r12
    push r13
    push r14
    push r15
    sub rsp, 28h

    mov dword [cpuRecCount], 0
    mov dword [diffUnion], 0
    mov dword [scanGroupCount], 0
    mov dword [scanSystemCpus], 0

    ; 保存当前线程的组亲和性（扫描结束恢复）
    call GetCurrentThread
    mov rcx, rax
    lea rdx, [rel gaSaved]
    call GetThreadGroupAffinity

    call GetActiveProcessorGroupCount
    movzx r12d, ax
    test r12d, r12d
    jz .sc_done
    cmp r12d, MAX_SCAN_GROUPS
    jbe .sc_group_cap
    mov r12d, MAX_SCAN_GROUPS
.sc_group_cap:
    mov [scanGroupCount], r12d

    xor r13d, r13d                  ; 处理器组号
.sc_group_loop:
    cmp r13d, r12d
    jae .sc_done
    mov ecx, r13d
    call GetActiveProcessorCount
    mov r15d, eax                   ; 该组逻辑处理器数
    test r15d, r15d
    jz .sc_next_group
    cmp r15d, 64                    ; 单个处理器组最多 64 个逻辑处理器
    jbe .sc_count_ok
    mov r15d, 64
.sc_count_ok:
    xor r14d, r14d                  ; 组内逻辑处理器号
.sc_cpu_loop:
    cmp r14d, r15d
    jae .sc_next_group
    mov eax, [cpuRecCount]
    cmp eax, MAX_SCAN_CPUS
    jae .sc_done                    ; 记录缓冲已满

    ; 构造 GROUP_AFFINITY：掩码 = 1 << 组内号，组号 = 当前组
    mov rax, 1
    mov ecx, r14d
    shl rax, cl
    mov [rel gaBuf], rax
    mov word [rel gaBuf+8], r13w

    call GetCurrentThread
    mov rcx, rax
    lea rdx, [rel gaBuf]
    xor r8d, r8d
    call SetThreadGroupAffinity
    test eax, eax
    jz .sc_skip                     ; 该处理器不在本进程可用集合中

    mov rcx, r13
    mov rdx, r14
    call CollectCpuRecord

.sc_skip:
    inc r14d
    jmp .sc_cpu_loop
.sc_next_group:
    inc r13d
    jmp .sc_group_loop

.sc_done:
    ; 恢复扫描前的组亲和性
    call GetCurrentThread
    mov rcx, rax
    lea rdx, [rel gaSaved]
    xor r8d, r8d                    ; 不关心旧亲和性
    call SetThreadGroupAffinity

    call CompareCpuRecords

    ; 系统逻辑处理器总数（ALL_PROCESSOR_GROUPS = 0xFFFF）
    mov ecx, 0FFFFh
    call GetActiveProcessorCount
    mov [scanSystemCpus], eax

    add rsp, 28h
    pop r15
    pop r14
    pop r13
    pop r12
    pop rdi
    pop rsi
    pop rbp
    pop rbx
    ret

; ---------------------------------------------------------------------------
; CollectCpuRecord - 采集当前绑定处理器的摘要并追加到记录数组
; 输入: RCX = 处理器组号, RDX = 组内逻辑处理器号
; 局部分配: [rsp+32] 起 16 字节为厂商 ID 字符串缓冲
; ---------------------------------------------------------------------------
CollectCpuRecord:
    push rbx
    push rbp
    push rsi
    push rdi
    push r12
    sub rsp, 30h                    ; shadow space 0x20 + 16 字节局部缓冲

    mov ebp, ecx                    ; 处理器组号
    mov esi, edx                    ; 组内逻辑处理器号

    mov eax, [cpuRecCount]
    cmp eax, MAX_SCAN_CPUS
    jae .ccr_exit
    lea r12, [rel cpuRecs]
    imul rax, rax, CPU_REC_size
    add r12, rax                    ; r12 = 本次记录地址

    ; 清零记录
    mov rdi, r12
    xor eax, eax
    mov ecx, CPU_REC_size / 4
    rep stosd

    mov [r12+CPU_REC.groupId], ebp
    mov [r12+CPU_REC.cpuIndex], esi

    ; ---------------- CPUID 0x00：厂商标识 + 最大基础功能号 ----------------
    xor eax, eax
    xor ecx, ecx
    cpuid
    mov [r12+CPU_REC.maxBasic], eax
    mov [rsp+32], ebx
    mov [rsp+36], edx
    mov [rsp+40], ecx
    mov byte [rsp+44], 0
    lea rcx, [rsp+32]
    call DetectVendorById
    mov [r12+CPU_REC.vendorId], eax

    ; ---------------- CPUID 0x01：处理器签名 ----------------
    cmp dword [r12+CPU_REC.maxBasic], 1
    jb .ccr_leaf7
    mov eax, 1
    xor ecx, ecx
    cpuid
    mov [r12+CPU_REC.sigEAX], eax
    mov [r12+CPU_REC.l1ECX], ecx
    mov [r12+CPU_REC.l1EDX], edx

    ; Stepping
    and eax, 0Fh
    mov [r12+CPU_REC.stepping], eax

    ; 显示 Family
    mov eax, [r12+CPU_REC.sigEAX]
    shr eax, 8
    and eax, 0Fh
    cmp eax, 0Fh
    jne .ccr_family_ok
    mov edx, [r12+CPU_REC.sigEAX]
    shr edx, 20
    and edx, 0FFh
    add eax, edx
.ccr_family_ok:
    mov [r12+CPU_REC.family], eax

    ; 显示 Model
    mov eax, [r12+CPU_REC.sigEAX]
    shr eax, 4
    and eax, 0Fh
    cmp dword [r12+CPU_REC.family], 6
    je .ccr_model_ext
    cmp dword [r12+CPU_REC.family], 15
    jne .ccr_model_ok
.ccr_model_ext:
    mov edx, [r12+CPU_REC.sigEAX]
    shr edx, 16
    and edx, 0Fh
    shl edx, 4
    or eax, edx
.ccr_model_ok:
    mov [r12+CPU_REC.model], eax

    ; ---------------- CPUID 0x07:0：结构化扩展特性 ----------------
.ccr_leaf7:
    cmp dword [r12+CPU_REC.maxBasic], 7
    jb .ccr_ext
    mov eax, 7
    xor ecx, ecx
    cpuid
    mov [r12+CPU_REC.l7EBX], ebx
    mov [r12+CPU_REC.l7ECX], ecx
    mov [r12+CPU_REC.l7EDX], edx

    ; ---------------- CPUID 0x80000001：扩展特性 ----------------
.ccr_ext:
    mov eax, 80000000h
    xor ecx, ecx
    cpuid
    mov [r12+CPU_REC.maxExt], eax
    cmp eax, 80000001h
    jb .ccr_topo
    mov eax, 80000001h
    xor ecx, ecx
    cpuid
    mov [r12+CPU_REC.e1ECX], ecx
    mov [r12+CPU_REC.e1EDX], edx

    ; ---------------- 拓扑 ----------------
.ccr_topo:
    lea rcx, [r12+CPU_REC.topo]
    call CollectTopology

    inc dword [cpuRecCount]

.ccr_exit:
    add rsp, 30h
    pop r12
    pop rdi
    pop rsi
    pop rbp
    pop rbx
    ret

; ---------------------------------------------------------------------------
; CompareCpuRecords - 以记录 0 为基准，为每个记录标注差异类别
; 输出: CPU_REC.diff（逐记录）、diffUnion（并集）
; ---------------------------------------------------------------------------
CompareCpuRecords:
    push rbx
    push r12
    push r13
    sub rsp, 20h

    cmp dword [cpuRecCount], 2
    jb .cmp_exit

    lea r12, [rel cpuRecs]          ; 基准记录
    lea r13, [rel cpuRecs + CPU_REC_size]
    mov ebx, 1
.cmp_loop:
    cmp ebx, [cpuRecCount]
    jae .cmp_exit

    xor ecx, ecx
    mov eax, [r12+CPU_REC.vendorId]
    cmp eax, [r13+CPU_REC.vendorId]
    je .cmp_sig
    or ecx, DIFF_VENDOR
.cmp_sig:
    mov eax, [r12+CPU_REC.sigEAX]
    cmp eax, [r13+CPU_REC.sigEAX]
    je .cmp_maxleaf
    or ecx, DIFF_SIG
.cmp_maxleaf:
    mov eax, [r12+CPU_REC.maxBasic]
    cmp eax, [r13+CPU_REC.maxBasic]
    jne .cmp_maxleaf_diff
    mov eax, [r12+CPU_REC.maxExt]
    cmp eax, [r13+CPU_REC.maxExt]
    je .cmp_leaf1
.cmp_maxleaf_diff:
    or ecx, DIFF_MAXLEAF
.cmp_leaf1:
    mov eax, [r12+CPU_REC.l1ECX]
    cmp eax, [r13+CPU_REC.l1ECX]
    jne .cmp_leaf1_diff
    mov eax, [r12+CPU_REC.l1EDX]
    cmp eax, [r13+CPU_REC.l1EDX]
    je .cmp_leaf7
.cmp_leaf1_diff:
    or ecx, DIFF_LEAF1
.cmp_leaf7:
    mov eax, [r12+CPU_REC.l7EBX]
    cmp eax, [r13+CPU_REC.l7EBX]
    jne .cmp_leaf7_diff
    mov eax, [r12+CPU_REC.l7ECX]
    cmp eax, [r13+CPU_REC.l7ECX]
    jne .cmp_leaf7_diff
    mov eax, [r12+CPU_REC.l7EDX]
    cmp eax, [r13+CPU_REC.l7EDX]
    je .cmp_ext
.cmp_leaf7_diff:
    or ecx, DIFF_LEAF7
.cmp_ext:
    mov eax, [r12+CPU_REC.e1ECX]
    cmp eax, [r13+CPU_REC.e1ECX]
    jne .cmp_ext_diff
    mov eax, [r12+CPU_REC.e1EDX]
    cmp eax, [r13+CPU_REC.e1EDX]
    je .cmp_store
.cmp_ext_diff:
    or ecx, DIFF_EXTL
.cmp_store:
    mov [r13+CPU_REC.diff], ecx
    or [diffUnion], ecx

    add r13, CPU_REC_size
    inc ebx
    jmp .cmp_loop

.cmp_exit:
    add rsp, 20h
    pop r13
    pop r12
    pop rbx
    ret
