; ===========================================================================
; collect.asm - 第一阶段：采集所有 CPUID 数据（在 main 内展开）
; 所有局部标签以 .c_ 开头，避免与 report.asm 冲突
; ===========================================================================

    ; ---------------- CPUID 0x00：最大基础功能号 + 厂商 ID ----------------
    xor eax, eax
    xor ecx, ecx
    cpuid
    mov [maxBasic], eax
    mov [vendorStr+0], ebx
    mov [vendorStr+4], edx
    mov [vendorStr+8], ecx
    mov byte [vendorStr+12], 0

    ; 厂商标识归一化：后续厂商专属叶与码名表都依赖它
    lea rcx, [rel vendorStr]
    call DetectVendorById
    mov [vendorId], eax

    ; ---------------- CPUID 0x01：处理器签名 + 基础特性 ----------------
    cmp dword [maxBasic], 1
    jb .c_cache
    mov eax, 1
    xor ecx, ecx
    cpuid
    mov [sigEAX], eax
    mov [l1EBX], ebx
    mov [l1ECX], ecx
    mov [l1EDX], edx

    ; Stepping = EAX[3:0]
    mov eax, [sigEAX]
    and eax, 0Fh
    mov [steppingVal], eax

    ; 处理器类型 = EAX[13:12]
    mov eax, [sigEAX]
    shr eax, 12
    and eax, 3
    mov [procType], eax

    ; 基础 Family = EAX[11:8]
    mov eax, [sigEAX]
    shr eax, 8
    and eax, 0Fh
    mov [familyBase], eax

    ; 基础 Model = EAX[7:4]
    mov eax, [sigEAX]
    shr eax, 4
    and eax, 0Fh
    mov [modelBase], eax

    ; 扩展 Family = EAX[27:20]
    mov eax, [sigEAX]
    shr eax, 20
    and eax, 0FFh
    mov [familyExt], eax

    ; 扩展 Model = EAX[19:16]
    mov eax, [sigEAX]
    shr eax, 16
    and eax, 0Fh
    mov [modelExt], eax

    ; 显示 Family：仅当基础 Family = 0xF 时叠加扩展值
    mov eax, [familyBase]
    cmp eax, 0Fh
    jne .c_disp_family
    add eax, [familyExt]
.c_disp_family:
    mov [familyDisp], eax

    ; 显示 Model：Family = 6 或 15 时使用扩展 Model
    mov eax, [modelBase]
    mov ecx, [familyDisp]
    cmp ecx, 6
    je .c_disp_model_ext
    cmp ecx, 15
    jne .c_disp_model
.c_disp_model_ext:
    mov edx, [modelExt]
    shl edx, 4
    or eax, edx
.c_disp_model:
    mov [modelDisp], eax

    ; 微架构码名：厂商 + Family/Model 双键查表（未收录时保持缺省的“未知”）
    mov ecx, [familyDisp]
    mov edx, [modelDisp]
    mov r8d, [vendorId]
    call LookupModelName
    test rax, rax
    jz .c_model_done
    mov [modelNamePtr], rax
.c_model_done:

    ; XGETBV：OSXSAVE(ECX[27]) 置位才可执行
    test dword [l1ECX], 08000000h
    jz .c_cache
    xor ecx, ecx
    xgetbv                          ; 返回 EDX:EAX = XCR0
    mov [xcr0Lo], eax
    mov [xcr0Hi], edx
    mov dword [hasXcr0], 1

    ; ---------------- CPUID 0x04：确定性缓存参数 ----------------
.c_cache:
    cmp dword [maxBasic], 4
    jb .c_leaf6
    xor r15d, r15d                  ; 子叶索引
    mov dword [cacheCount], 0
.c_cache_loop:
    mov eax, 4
    mov ecx, r15d
    cpuid
    mov [c4EAX], eax
    mov [c4EBX], ebx
    mov [c4ECX], ecx
    mov [c4EDX], edx

    mov eax, [c4EAX]
    and eax, 1Fh                    ; EAX[4:0] = 缓存类型，0 表示结束
    jz .c_cache_done
    mov r8d, [cacheCount]
    cmp r8d, MAX_CACHE_ENTRIES
    jae .c_cache_done

    lea r9, [rel cacheBuf]
    mov eax, r8d
    imul rax, rax, CACHE_ENTRY_size
    add r9, rax

    ; 类型
    mov eax, [c4EAX]
    and eax, 1Fh
    mov [r9+CACHE_ENTRY.type], eax
    ; 级别 = EAX[7:5]
    mov eax, [c4EAX]
    shr eax, 5
    and eax, 7
    mov [r9+CACHE_ENTRY.level], eax
    ; 自初始化 = EAX[8]，全相联 = EAX[9]
    mov eax, [c4EAX]
    shr eax, 8
    and eax, 3
    mov [r9+CACHE_ENTRY.eaxFlags], eax
    ; 共享逻辑处理器数 = EAX[25:14] + 1
    mov eax, [c4EAX]
    shr eax, 14
    and eax, 0FFFh
    inc eax
    mov [r9+CACHE_ENTRY.sharedBy], eax
    ; 封装内核心数 = EAX[31:26] + 1
    mov eax, [c4EAX]
    shr eax, 26
    inc eax
    mov [r9+CACHE_ENTRY.coresPkg], eax
    ; 一致性行大小 = EBX[11:0] + 1
    mov eax, [c4EBX]
    and eax, 0FFFh
    inc eax
    mov [r9+CACHE_ENTRY.lineSize], eax
    ; 物理分区数 = EBX[21:12] + 1
    mov eax, [c4EBX]
    shr eax, 12
    and eax, 3FFh
    inc eax
    mov [r9+CACHE_ENTRY.partitions], eax
    ; 相联度 = EBX[31:22] + 1
    mov eax, [c4EBX]
    shr eax, 22
    inc eax
    mov [r9+CACHE_ENTRY.ways], eax
    ; 组数 = ECX + 1（CPUID 0x04 ECX 返回的是组数减 1）
    mov eax, [c4ECX]
    inc eax
    mov [r9+CACHE_ENTRY.sets], eax
    ; 标志 = EDX[2:0]
    mov eax, [c4EDX]
    and eax, 7
    mov [r9+CACHE_ENTRY.flags], eax

    ; 容量 = 相联度 × 分区数 × 行大小 × 组数 / 1024 (KB)
    mov eax, [r9+CACHE_ENTRY.ways]
    mov ecx, [r9+CACHE_ENTRY.partitions]
    imul rax, rcx
    mov ecx, [r9+CACHE_ENTRY.lineSize]
    imul rax, rcx
    mov ecx, [r9+CACHE_ENTRY.sets]
    imul rax, rcx
    shr rax, 10
    mov [r9+CACHE_ENTRY.sizeKB], rax

    inc dword [cacheCount]
    inc r15d
    cmp r15d, 16
    jb .c_cache_loop
.c_cache_done:

    ; ---------------- CPUID 0x06：热与电源管理（Intel 专属语义） ----------------
.c_leaf6:
    cmp dword [maxBasic], 6
    jb .c_leaf7
    cmp dword [vendorId], VENDOR_INTEL
    jne .c_leaf7
    mov eax, 6
    xor ecx, ecx
    cpuid
    mov [l6EAX], eax
    mov [l6ECX], ecx
    mov dword [hasThermal], 1

    ; ---------------- CPUID 0x07：结构化扩展特性 ----------------
.c_leaf7:
    cmp dword [maxBasic], 7
    jb .c_xsave
    mov eax, 7
    xor ecx, ecx
    cpuid
    mov [l7EBX], ebx
    mov [l7ECX], ecx
    mov [l7EDX], edx

    mov eax, 7
    mov ecx, 1
    cpuid
    mov [l7s1EAX], eax
    mov [l7s1EBX], ebx
    mov [l7s1ECX], ecx
    mov [l7s1EDX], edx

    ; ---------------- CPUID 0x0D：XSAVE 区域 ----------------
.c_xsave:
    cmp dword [maxBasic], 0Dh
    jb .c_amx
    mov eax, 0Dh
    xor ecx, ecx
    cpuid
    mov [d0EAX], eax
    mov [d0EBX], ebx
    mov [d0ECX], ecx
    mov [d0EDX], edx

    mov eax, 0Dh
    mov ecx, 1
    cpuid
    mov [d1EAX], eax
    mov [d1EBX], ebx

    ; 逐个组件读取大小与偏移（ECX = 子叶号）
    lea rsi, [rel xsaveCompTable]
    lea rdi, [rel xcompData]
    mov ebp, FEATURE_COUNT_XCOMP
.c_xs_loop:
    test ebp, ebp
    jz .c_xs_done
    mov ecx, [rsi + FEATURE_ENTRY.bit]
    mov eax, 0Dh
    cpuid
    mov [rdi+0], eax                ; 组件大小
    mov [rdi+4], ebx                ; 组件偏移
    add rsi, FEATURE_ENTRY_size
    add rdi, 8
    dec ebp
    jmp .c_xs_loop
.c_xs_done:

    ; ---------------- CPUID 0x1D / 0x1E：AMX ----------------
.c_amx:
    cmp dword [maxBasic], 1Dh
    jb .c_ext
    mov dword [hasAmx1D], 1
    mov eax, 1Dh
    xor ecx, ecx
    cpuid
    mov [l1DEAX], eax               ; 最高 palette 子叶号
    cmp eax, 1
    jb .c_amx_1e
    mov eax, 1Dh
    mov ecx, 1
    cpuid
    mov [l1DTileBytes], eax
    mov [l1DBytesPerTile], ebx
    mov [l1DMaxNames], ecx
    mov dword [l1DTileValid], 1

.c_amx_1e:
    cmp dword [maxBasic], 1Eh
    jb .c_ext
    mov dword [hasAmx1E], 1
    mov eax, 1Eh
    xor ecx, ecx
    cpuid
    mov [l1EEAX], eax
    mov [l1EEBX], ebx

    ; ---------------- CPUID 0x8000000x：扩展功能 ----------------
.c_ext:
    mov eax, 80000000h
    xor ecx, ecx
    cpuid
    mov [maxExt], eax
    cmp eax, 80000001h
    jb .c_tsc

    mov dword [hasExt], 1
    mov eax, 80000001h
    xor ecx, ecx
    cpuid
    mov [e1ECX], ecx
    mov [e1EDX], edx

    ; 品牌字符串 0x80000002 ~ 0x80000004
    cmp dword [maxExt], 80000004h
    jb .c_amd_cache
    mov eax, 80000002h
    xor ecx, ecx
    cpuid
    mov [brandStr+0], eax
    mov [brandStr+4], ebx
    mov [brandStr+8], ecx
    mov [brandStr+12], edx

    mov eax, 80000003h
    xor ecx, ecx
    cpuid
    mov [brandStr+16], eax
    mov [brandStr+20], ebx
    mov [brandStr+24], ecx
    mov [brandStr+28], edx

    mov eax, 80000004h
    xor ecx, ecx
    cpuid
    mov [brandStr+32], eax
    mov [brandStr+36], ebx
    mov [brandStr+40], ecx
    mov [brandStr+44], edx
    mov byte [brandStr+48], 0
    call TrimBrand

    ; ---------------- CPUID 0x80000005 / 0x80000006：AMD / Hygon 缓存 ----------------
.c_amd_cache:
    ; 这两个叶是 AMD 家族专属，Intel 及兆芯平台不解析
    mov eax, [vendorId]
    cmp eax, VENDOR_AMD
    je .c_amd_cache_go
    cmp eax, VENDOR_HYGON
    jne .c_addr
.c_amd_cache_go:
    cmp dword [maxExt], 80000006h
    jb .c_addr
    mov eax, 80000005h
    xor ecx, ecx
    cpuid
    mov [e5ECX], ecx
    mov [e5EDX], edx
    mov eax, 80000006h
    xor ecx, ecx
    cpuid
    mov [e6ECX], ecx
    mov [e6EDX], edx
    mov dword [hasAmdCache], 1

    ; ---------------- CPUID 0x80000008：地址宽度 ----------------
.c_addr:
    cmp dword [maxExt], 80000008h
    jb .c_tsc
    mov eax, 80000008h
    xor ecx, ecx
    cpuid
    mov [e8EAX], eax
    mov [e8EBX], ebx
    mov dword [hasAddrLeaf], 1

    ; ---------------- 拓扑结构：CPUID 0x1F / 0x0B ----------------
    lea rcx, [rel topoInfo]
    call CollectTopology

    ; ---------------- TSC 频率估算：RDTSC + QueryPerformanceCounter ----------------
.c_tsc:
    test dword [l1EDX], 10h         ; TSC 支持
    jz .c_avx_summary
    lea rcx, [rsp+32]
    call QueryPerformanceFrequency
    mov rax, [rsp+32]
    test rax, rax
    jz .c_avx_summary
    mov [qpcFreq], rax

    lea rcx, [rsp+32]
    call QueryPerformanceCounter
    mov rax, [rsp+32]
    mov [qpc1], rax

    rdtsc
    shl rdx, 32
    or rax, rdx
    mov [tsc1], rax

    mov ecx, TSC_SLEEP_MS
    call Sleep

    rdtsc
    shl rdx, 32
    or rax, rdx
    mov [tsc2], rax

    lea rcx, [rsp+32]
    call QueryPerformanceCounter
    mov rax, [rsp+32]
    mov [qpc2], rax

    mov r8, [qpc2]
    sub r8, [qpc1]                  ; 经过的 QPC 计数
    jz .c_avx_summary
    mov rax, [tsc2]
    sub rax, [tsc1]                 ; 经过的 TSC 计数
    mov rcx, [qpcFreq]
    mul rcx                         ; RDX:RAX = tscDelta × qpcFreq
    test rdx, rdx
    jnz .c_avx_summary              ; 溢出保护
    div r8                          ; RAX = TSC 频率（Hz）
    mov rcx, 1000000
    xor edx, edx
    div rcx                         ; RAX = MHz
    mov [tscMHz], rax
    mov dword [hasTsc], 1

    ; ---------------- 汇总 AVX / AVX2 / AVX-512 实际可用性 ----------------
.c_avx_summary:
    cmp dword [hasXcr0], 0
    je .c_collect_done
    mov eax, [xcr0Lo]
    and eax, 6                      ; XCR0[2:1] 全置位表示 YMM 状态受管理
    cmp eax, 6
    jne .c_collect_done
    test dword [l1ECX], 10000000h   ; CPU 支持 AVX
    jz .c_collect_done
    mov dword [avxUsable], 1
    test dword [l7EBX], 20h         ; AVX2
    jz .c_avx512_summary
    mov dword [avx2Usable], 1
.c_avx512_summary:
    mov eax, [xcr0Lo]
    and eax, 0E0h                   ; XCR0[7:5] ZMM 状态
    cmp eax, 0E0h
    jne .c_collect_done
    test dword [l7EBX], 10000h      ; AVX512F
    jz .c_collect_done
    mov dword [avx512Usable], 1
.c_collect_done:
