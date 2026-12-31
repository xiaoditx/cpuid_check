; ===========================================================================
; src/report/report_scan.asm - 报告：多逻辑处理器一致性小节（.text）
; 调用 src/cpu/multicore.asm 的 ScanCpus 取得整机摘要后输出对比表
; ===========================================================================
section .text

; ---------------------------------------------------------------------------
; PrintScanReport - 扫描全部逻辑处理器并输出一致性对比（stdout）
; ---------------------------------------------------------------------------
PrintScanReport:
    push rbx
    push rsi
    sub rsp, 28h

    call ScanCpus

    PRINTL LK_szSecScan

    cmp dword [cpuRecCount], 0
    jne .rs_have
    PRINTL LK_szScanNone
    NL
    jmp .rs_exit

.rs_have:
    PRINTL LK_szScanGroups
    mov ecx, [scanGroupCount]
    call PrintDec
    NL

    PRINTL LK_szScanCpus
    mov ecx, [scanSystemCpus]
    call PrintDec
    NL

    PRINTL LK_szScanScanned
    mov ecx, [cpuRecCount]
    call PrintDec
    NL

    mov eax, [cpuRecCount]
    cmp eax, [scanSystemCpus]
    jae .rs_no_partial
    PRINTL LK_szScanPartial
.rs_no_partial:

    PRINTL LK_szScanHeader

    xor ebx, ebx
    lea rsi, [rel cpuRecs]
.rs_row_loop:
    cmp ebx, [cpuRecCount]
    jae .rs_summary

    PRINT szScanIndent
    mov ecx, ebx
    mov edx, 4
    call PrintDecPad

    PRINT szScanGap2
    mov ecx, [rsi+CPU_REC.groupId]
    mov edx, 2
    call PrintDecPad
    PRINT szScanColon
    mov ecx, [rsi+CPU_REC.cpuIndex]
    mov edx, 2
    call PrintDecPad

    PRINT szScanGap2
    mov ecx, [rsi + CPU_REC.topo + TOPO_INFO.apicId]
    mov edx, 7
    call PrintDecPad

    mov ecx, [rsi+CPU_REC.family]
    mov edx, 6
    call PrintDecPad
    mov ecx, [rsi+CPU_REC.model]
    mov edx, 6
    call PrintDecPad
    mov ecx, [rsi+CPU_REC.stepping]
    mov edx, 5
    call PrintDecPad

    mov ecx, [rsi + CPU_REC.topo + TOPO_INFO.coreCount]
    mov edx, 3
    call PrintDecPad
    PRINT szScanSlash
    mov ecx, [rsi + CPU_REC.topo + TOPO_INFO.threadCount]
    mov edx, 3
    call PrintDecPad

    PRINT szSpace
    mov eax, [rsi+CPU_REC.vendorId]
    cmp eax, VENDOR_CENTAUR
    jbe .rs_vendor_ok
    xor eax, eax
.rs_vendor_ok:
    lea rdx, [rel vendorNameTable]
    mov rcx, [rdx + rax*8]
    call PrintStr

    cmp dword [rsi+CPU_REC.diff], 0
    je .rs_src_mark
    PRINT szScanStar
.rs_src_mark:
    ; 标注上文详细报告所用的那个逻辑处理器（--scan 模式无详细报告，不标注）
    cmp dword [argScan], 0
    jne .rs_row_eol
    cmp dword [rsi+CPU_REC.groupId], 0
    jne .rs_row_eol
    mov eax, [rsi+CPU_REC.cpuIndex]
    cmp eax, [argCpu]
    jne .rs_row_eol
    PRINTL LK_szScanSrcMark
.rs_row_eol:
    NL

    add rsi, CPU_REC_size
    inc ebx
    jmp .rs_row_loop

.rs_summary:
    ; --scan 模式下没有上文的单核详细报告，表范围说明不适用
    cmp dword [argScan], 0
    jne .rs_summary_note_done
    PRINTL LK_szScanScopeNote
.rs_summary_note_done:

    cmp dword [diffUnion], 0
    jne .rs_diff

    PRINTL LK_szScanConsistent
    jmp .rs_exit

.rs_diff:
    PRINTL LK_szScanInconsistent
    PRINTL LK_szScanDiffTags

    test dword [diffUnion], DIFF_VENDOR
    jz .rs_tag_sig
    PRINTL LK_szDiffVendor
.rs_tag_sig:
    test dword [diffUnion], DIFF_SIG
    jz .rs_tag_maxleaf
    PRINTL LK_szDiffSig
.rs_tag_maxleaf:
    test dword [diffUnion], DIFF_MAXLEAF
    jz .rs_tag_leaf1
    PRINTL LK_szDiffMaxLeaf
.rs_tag_leaf1:
    test dword [diffUnion], DIFF_LEAF1
    jz .rs_tag_leaf7
    PRINTL LK_szDiffLeaf1
.rs_tag_leaf7:
    test dword [diffUnion], DIFF_LEAF7
    jz .rs_tag_ext
    PRINTL LK_szDiffLeaf7
.rs_tag_ext:
    test dword [diffUnion], DIFF_EXTL
    jz .rs_tag_done
    PRINTL LK_szDiffExt
.rs_tag_done:
    NL

.rs_exit:
    add rsp, 28h
    pop rsi
    pop rbx
    ret
