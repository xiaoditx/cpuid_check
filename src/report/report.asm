; ===========================================================================
; report.asm - 第二阶段：输出所有已采集的信息（在 main 内展开）
; 所有局部标签以 .r_ 开头，避免与 collect.asm 冲突
; ===========================================================================

    PRINTL LK_szTitle

    ; ---------------------------- 采样范围 ----------------------------
    ; 本报告的详细数据只来自绑定的那一个逻辑处理器
    PRINTL LK_szSecScope
    PRINTL LK_szCpuBound
    mov ecx, [argCpu]
    call PrintDec
    NL

    PRINTL LK_szScopeCover
    mov ecx, 0FFFFh                 ; ALL_PROCESSOR_GROUPS：整机逻辑处理器总数
    call GetActiveProcessorCount
    mov ecx, eax
    call PrintDec
    PRINTL LK_szScopeCoverTail

    ; ---------------------------- 基础信息 ----------------------------
    PRINTL LK_szSecBasic

    PRINTL LK_szVendor
    PRINT vendorStr
    NL

    PRINTL LK_szBrand
    mov rcx, [brandPtr]
    call PrintStr
    NL

    PRINTL LK_szFamily
    mov ecx, [familyDisp]
    call PrintDec
    PRINTL LK_szFamDetail
    mov ecx, [familyBase]
    call PrintDec
    PRINTL LK_szCommaExt
    mov ecx, [familyExt]
    call PrintDec
    PRINT szRParen
    NL

    PRINTL LK_szModel
    mov ecx, [modelDisp]
    call PrintDec
    PRINTL LK_szHexDetail
    mov ecx, [modelDisp]
    mov edx, 2
    call PrintHexN
    PRINT szRParen
    NL

    PRINTL LK_szCodeName
    mov rcx, [modelNamePtr]
    call PrintStr
    NL

    PRINTL LK_szStepping
    mov ecx, [steppingVal]
    call PrintDec
    NL

    PRINTL LK_szType
    mov ecx, [procType]
    call PrintDec
    PRINT szLPar
    lea rax, [rel typeNames]
    mov ecx, [procType]
    mov rcx, [rax + rcx*8]
    call PrintStr
    PRINT szRParen
    NL

    PRINTL LK_szMaxBasic
    mov ecx, [maxBasic]
    mov edx, 8
    call PrintHex0x
    NL

    PRINTL LK_szMaxExt
    mov ecx, [maxExt]
    mov edx, 8
    call PrintHex0x
    NL

    ; EBX 拓扑字段
    PRINTL LK_szBrandIdx
    mov ecx, [l1EBX]
    and ecx, 0FFh
    call PrintDec
    NL

    PRINTL LK_szClflushSize
    mov ecx, [l1EBX]
    shr ecx, 8
    and ecx, 0FFh
    shl ecx, 3                      ; 单位是 8 字节
    call PrintDec
    PRINTL LK_szBytesUnit
    NL

    PRINTL LK_szLogicalProcs
    mov ecx, [l1EBX]
    shr ecx, 16
    and ecx, 0FFh
    call PrintDec
    NL

    ; 本次采样的逻辑处理器见开头的 [采样范围] 小节
    PRINTL LK_szApicId
    mov ecx, [l1EBX]
    shr ecx, 24
    and ecx, 0FFh
    call PrintDec
    NL

    ; Hypervisor（CPUID 0x01 ECX[31]）
    PRINTL LK_szHypervisor
    test dword [l1ECX], 80000000h
    jz .r_hyper_no
    PRINTL LK_szHyperYes
    jmp .r_hyper_done
.r_hyper_no:
    PRINTL LK_szHyperNo
.r_hyper_done:
    NL

    ; 64 位长模式（0x80000001 EDX[29]）
    PRINTL LK_szLongMode
    cmp dword [hasExt], 0
    je .r_lm_unknown
    test dword [e1EDX], 20000000h
    jz .r_lm_no
    PRINTL LK_szSupported
    jmp .r_lm_done
.r_lm_no:
    PRINTL LK_szUnsupported
    jmp .r_lm_done
.r_lm_unknown:
    PRINTL LK_szUnknown
.r_lm_done:
    NL

    ; 地址宽度（0x80000008）
    PRINTL LK_szPhysBits
    cmp dword [hasAddrLeaf], 0
    je .r_phys_unknown
    mov ecx, [e8EAX]
    and ecx, 0FFh
    call PrintDec
    PRINTL LK_szBitsUnit
    jmp .r_phys_done
.r_phys_unknown:
    PRINTL LK_szUnknown
.r_phys_done:
    NL

    PRINTL LK_szLinBits
    cmp dword [hasAddrLeaf], 0
    je .r_lin_unknown
    mov ecx, [e8EAX]
    shr ecx, 8
    and ecx, 0FFh
    call PrintDec
    PRINTL LK_szBitsUnit
    jmp .r_lin_done
.r_lin_unknown:
    PRINTL LK_szUnknown
.r_lin_done:
    NL

    ; 0x80000008 EBX 的厂商化解释见 PrintVendorSection

    ; TSC 频率估算
    PRINTL LK_szTscFreq
    cmp dword [hasTsc], 0
    je .r_tsc_unknown
    mov rcx, [tscMHz]
    call PrintDec64
    PRINT szMHzUnit
    PRINTL LK_szTscNote
    jmp .r_tsc_done
.r_tsc_unknown:
    PRINTL LK_szUnknown
.r_tsc_done:
    NL

    ; 拓扑结构与厂商相关扩展信息
    call PrintTopologySection
    call PrintVendorSection

    ; ---------------------------- CPUID 0x01 特性 ----------------------------
    PRINTL LK_szSec1EDX
    lea rcx, [rel featureTable1EDX]
    mov edx, FEATURE_COUNT_1EDX
    mov r8d, [l1EDX]
    call PrintFeatures
    NL

    PRINTL LK_szSec1ECX
    lea rcx, [rel featureTable1ECX]
    mov edx, FEATURE_COUNT_1ECX
    mov r8d, [l1ECX]
    call PrintFeatures
    NL

    ; ---------------------------- CPUID 0x07 特性 ----------------------------
    cmp dword [maxBasic], 7
    jb .r_skip_7

    PRINTL LK_szSec7EBX
    lea rcx, [rel featureTable7EBX]
    mov edx, FEATURE_COUNT_7EBX
    mov r8d, [l7EBX]
    call PrintFeatures
    NL

    PRINTL LK_szSec7ECX
    lea rcx, [rel featureTable7ECX]
    mov edx, FEATURE_COUNT_7ECX
    mov r8d, [l7ECX]
    call PrintFeatures
    NL

    PRINTL LK_szSec7EDX
    lea rcx, [rel featureTable7EDX]
    mov edx, FEATURE_COUNT_7EDX
    mov r8d, [l7EDX]
    call PrintFeatures
    NL

    ; 子叶 1
    PRINTL LK_szSec7S1
    PRINT szS1Hex
    mov ecx, [l7s1EAX]
    mov edx, 8
    call PrintHex0x
    PRINT szS1HexMid
    mov ecx, [l7s1EBX]
    mov edx, 8
    call PrintHex0x
    PRINT szS1HexMid2
    mov ecx, [l7s1ECX]
    mov edx, 8
    call PrintHex0x
    PRINT szS1HexEnd
    mov ecx, [l7s1EDX]
    mov edx, 8
    call PrintHex0x
    NL

    PRINTL LK_szS1Flags
    lea rcx, [rel featureTable7S1EAX]
    mov edx, FEATURE_COUNT_7S1EAX
    mov r8d, [l7s1EAX]
    call PrintFeatures
    NL
    PRINTL LK_szS1FlagsEDX
    lea rcx, [rel featureTable7S1EDX]
    mov edx, FEATURE_COUNT_7S1EDX
    mov r8d, [l7s1EDX]
    call PrintFeatures
    NL
.r_skip_7:

    ; ---------------------------- CPUID 0x06（Intel 专属） ----------------------------
    cmp dword [hasThermal], 0
    je .r_skip_6

    PRINTL LK_szSec6EAX
    lea rcx, [rel featureTable6EAX]
    mov edx, FEATURE_COUNT_6EAX
    mov r8d, [l6EAX]
    call PrintFeatures
    NL

    PRINTL LK_szSec6ECX
    lea rcx, [rel featureTable6ECX]
    mov edx, FEATURE_COUNT_6ECX
    mov r8d, [l6ECX]
    call PrintFeatures
    NL
.r_skip_6:

    ; ---------------------------- CPUID 0x04 缓存 ----------------------------
    PRINTL LK_szSecCache
    cmp dword [cacheCount], 0
    jne .r_cache_show
    PRINTL LK_szCacheNone
    NL
    jmp .r_cache_done
.r_cache_show:
    xor ebp, ebp                    ; 条目索引
    mov r15d, [cacheCount]
.r_cache_loop:
    test r15d, r15d
    jz .r_cache_done
    lea rbx, [rel cacheBuf]
    mov eax, ebp
    imul rax, rax, CACHE_ENTRY_size
    add rbx, rax

    PRINTL LK_szCacheItem
    mov ecx, ebp
    inc ecx
    call PrintDec
    PRINTL LK_szCacheLevel
    mov ecx, [rbx+CACHE_ENTRY.level]
    call PrintDec
    PRINTL LK_szCacheType
    mov ecx, [rbx+CACHE_ENTRY.type]
    cmp ecx, 3
    jbe .r_cache_type_ok
    PRINTL LK_szUnknown
    jmp .r_cache_type_done
.r_cache_type_ok:
    lea rax, [rel cacheTypeNames]
    mov rcx, [rax + rcx*8]
    call PrintStr
.r_cache_type_done:
    PRINTL LK_szCacheSize
    mov ecx, [rbx+CACHE_ENTRY.sizeKB]
    call PrintDec
    PRINT szKBUnit
    NL

    PRINTL LK_szCacheDetail
    mov ecx, [rbx+CACHE_ENTRY.lineSize]
    call PrintDec
    PRINTL LK_szBytesUnit
    PRINTL LK_szCacheWays
    mov ecx, [rbx+CACHE_ENTRY.ways]
    call PrintDec
    PRINTL LK_szCacheSets
    mov ecx, [rbx+CACHE_ENTRY.sets]
    call PrintDec
    PRINTL LK_szCachePart
    mov ecx, [rbx+CACHE_ENTRY.partitions]
    call PrintDec
    PRINTL LK_szCacheShared
    mov ecx, [rbx+CACHE_ENTRY.sharedBy]
    call PrintDec
    PRINTL LK_szCacheCores
    mov ecx, [rbx+CACHE_ENTRY.coresPkg]
    call PrintDec
    test dword [rbx+CACHE_ENTRY.eaxFlags], 1
    jz .r_cache_no_selfinit
    PRINTL LK_szSelfInit
.r_cache_no_selfinit:
    test dword [rbx+CACHE_ENTRY.eaxFlags], 2
    jz .r_cache_no_fa
    PRINTL LK_szFullyAssoc
.r_cache_no_fa:
    NL

    mov eax, [rbx+CACHE_ENTRY.flags]
    test eax, eax
    jz .r_cache_next
    PRINTL LK_szCacheFlags
    lea rcx, [rel featureTableCacheFlags]
    mov edx, FEATURE_COUNT_CACHEFLAGS
    mov r8d, [rbx+CACHE_ENTRY.flags]
    call PrintFeatures
    NL
.r_cache_next:
    inc ebp
    dec r15d
    jmp .r_cache_loop
.r_cache_done:

    ; ---------------------------- CPUID 0x0D XSAVE ----------------------------
    cmp dword [maxBasic], 0Dh
    jb .r_skip_xsave

    PRINTL LK_szSecXsave
    PRINTL LK_szXsaveXcr0
    mov ecx, [d0EDX]
    mov edx, 8
    call PrintHex0x
    mov ecx, [d0EAX]
    mov edx, 8
    call PrintHexN
    NL

    PRINTL LK_szXsaveEnabled
    mov ecx, [d0EBX]
    call PrintDec
    PRINTL LK_szBytesUnit
    NL

    PRINTL LK_szXsaveMax
    mov ecx, [d0ECX]
    call PrintDec
    PRINTL LK_szBytesUnit
    NL

    PRINTL LK_szXsaveFeats
    lea rcx, [rel featureTableXsaveFeat]
    mov edx, FEATURE_COUNT_XSAVEFEAT
    mov r8d, [d1EBX]
    call PrintFeatures
    NL

    ; 各组件大小与偏移
    lea rsi, [rel xsaveCompTable]
    lea rdi, [rel xcompData]
    mov ebp, FEATURE_COUNT_XCOMP
.r_xs_loop:
    test ebp, ebp
    jz .r_xs_done
    cmp dword [rdi+0], 0
    je .r_xs_next
    PRINTL LK_szXcompPrefix
    mov ecx, [rsi + FEATURE_ENTRY.bit]
    call PrintDec
    PRINTL LK_szXcompName
    mov rcx, [rsi + FEATURE_ENTRY.namePtr]
    call PrintStr
    PRINTL LK_szXcompSize
    mov ecx, [rdi+0]
    call PrintDec
    PRINTL LK_szBytesUnit
    PRINTL LK_szXcompOffset
    mov ecx, [rdi+4]
    mov edx, 8
    call PrintHex0x
    NL
.r_xs_next:
    add rsi, FEATURE_ENTRY_size
    add rdi, 8
    dec ebp
    jmp .r_xs_loop
.r_xs_done:
.r_skip_xsave:

    ; ---------------------------- CPUID 0x80000001 特性 ----------------------------
    cmp dword [hasExt], 0
    je .r_skip_ext

    PRINTL LK_szSecE1ECX
    lea rcx, [rel featureTableE1ECX]
    mov edx, FEATURE_COUNT_E1ECX
    mov r8d, [e1ECX]
    call PrintFeatures
    NL

    PRINTL LK_szSecE1EDX
    lea rcx, [rel featureTableE1EDX]
    mov edx, FEATURE_COUNT_E1EDX
    mov r8d, [e1EDX]
    call PrintFeatures
    NL
.r_skip_ext:

    ; CPUID 0x80000005 / 0x06 的 AMD 缓存描述符已迁移到 report_vendor.asm

    ; ---------------------------- AVX / AVX-512 可用性 ----------------------------
    PRINTL LK_szSecAVX

    PRINTL LK_szOsxsave
    test dword [l1ECX], 08000000h
    jz .r_osx_no
    PRINTL LK_szYes
    jmp .r_osx_done
.r_osx_no:
    PRINTL LK_szNo
.r_osx_done:
    NL

    PRINTL LK_szXcr0
    cmp dword [hasXcr0], 0
    je .r_xcr_none
    mov ecx, [xcr0Hi]
    mov edx, 8
    call PrintHex0x
    mov ecx, [xcr0Lo]
    mov edx, 8
    call PrintHexN
    jmp .r_xcr_done
.r_xcr_none:
    PRINTL LK_szUnknown
.r_xcr_done:
    NL

    PRINTL LK_szXmmState
    mov eax, [xcr0Lo]
    test eax, 1
    jz .r_xmm_no
    PRINTL LK_szYes
    jmp .r_xmm_done
.r_xmm_no:
    PRINTL LK_szNo
.r_xmm_done:
    NL

    PRINTL LK_szYmmState
    mov eax, [xcr0Lo]
    and eax, 6
    cmp eax, 6
    jne .r_ymm_no
    PRINTL LK_szYes
    jmp .r_ymm_done
.r_ymm_no:
    PRINTL LK_szNo
.r_ymm_done:
    NL

    PRINTL LK_szZmmState
    mov eax, [xcr0Lo]
    and eax, 0E0h
    cmp eax, 0E0h
    jne .r_zmm_no
    PRINTL LK_szYes
    jmp .r_zmm_done
.r_zmm_no:
    PRINTL LK_szNo
.r_zmm_done:
    NL

    PRINTL LK_szAvxUsable
    cmp dword [avxUsable], 0
    je .r_avx_no
    PRINTL LK_szYes
    jmp .r_avx_done
.r_avx_no:
    PRINTL LK_szNo
.r_avx_done:
    NL

    PRINTL LK_szAvx2Usable
    cmp dword [avx2Usable], 0
    je .r_avx2_no
    PRINTL LK_szYes
    jmp .r_avx2_done
.r_avx2_no:
    PRINTL LK_szNo
.r_avx2_done:
    NL

    PRINTL LK_szAvx512Usable
    cmp dword [avx512Usable], 0
    je .r_avx512_no
    PRINTL LK_szYes
    jmp .r_avx512_done
.r_avx512_no:
    PRINTL LK_szNo
.r_avx512_done:
    NL

    cmp dword [hasXcr0], 0
    jne .r_avx_hint_done
    PRINTL LK_szAvxHint
.r_avx_hint_done:

    ; ---------------------------- AMX (0x1D / 0x1E) ----------------------------
    PRINTL LK_szSecAMX
    cmp dword [hasAmx1D], 0
    jne .r_amx_show
    PRINTL LK_szAmxNone
    jmp .r_amx_end

.r_amx_show:
    PRINTL LK_szAmxMaxPalette
    mov ecx, [l1DEAX]
    call PrintDec
    NL

    cmp dword [l1DTileValid], 0
    je .r_amx_tmul
    PRINT szAmxTileBytes
    mov ecx, [l1DTileBytes]
    call PrintDec
    NL
    PRINT szAmxBytesPerTile
    mov ecx, [l1DBytesPerTile]
    call PrintDec
    NL
    PRINT szAmxMaxNames
    mov ecx, [l1DMaxNames]
    call PrintDec
    NL

.r_amx_tmul:
    cmp dword [hasAmx1E], 0
    je .r_amx_end
    PRINTL LK_szAmxTmulFlags
    lea rcx, [rel featureTable1EEAX]
    mov edx, FEATURE_COUNT_1EEAX
    mov r8d, [l1EEAX]
    call PrintFeatures
    NL

    PRINT szTmulMaxk
    mov ecx, [l1EEBX]
    and ecx, 0FFh
    call PrintDec
    NL

    PRINT szTmulMaxn
    mov ecx, [l1EEBX]
    shr ecx, 8
    and ecx, 0FFh
    call PrintDec
    NL
.r_amx_end:

    ; ---------------------------- 多逻辑处理器一致性 ----------------------------
    call PrintScanReport
