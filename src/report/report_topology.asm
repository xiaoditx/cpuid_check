; ===========================================================================
; src/report/report_topology.asm - 报告：拓扑结构小节（.text）
; 数据来源：CPUID 0x1F / 0x0B（见 src/cpu/topology.asm）
; ===========================================================================
section .text

; ---------------------------------------------------------------------------
; PrintTopologySection - 输出拓扑小节（stdout）
; ---------------------------------------------------------------------------
PrintTopologySection:
    push rbx
    push rsi
    sub rsp, 28h

    PRINTL LK_szSecTopo

    cmp dword [topoInfo+TOPO_INFO.leafUsed], 0
    jne .rt_show
    PRINTL LK_szTopoNone
    jmp .rt_exit

.rt_show:
    PRINTL LK_szTopoLeaf
    mov ecx, [topoInfo+TOPO_INFO.leafUsed]
    mov edx, 8
    call PrintHex0x
    NL

    PRINTL LK_szTopoApicId
    mov ecx, [topoInfo+TOPO_INFO.apicId]
    call PrintDec
    NL

    PRINTL LK_szTopoThreads
    mov ecx, [topoInfo+TOPO_INFO.threadCount]
    test ecx, ecx
    jz .rt_threads_unknown
    call PrintDec
    jmp .rt_threads_done
.rt_threads_unknown:
    PRINTL LK_szUnknown
.rt_threads_done:
    NL

    PRINTL LK_szTopoCores
    mov ecx, [topoInfo+TOPO_INFO.coreCount]
    test ecx, ecx
    jz .rt_cores_unknown
    call PrintDec
    jmp .rt_cores_done
.rt_cores_unknown:
    PRINTL LK_szUnknown
.rt_cores_done:
    NL

    PRINTL LK_szTopoDies
    mov ecx, [topoInfo+TOPO_INFO.dieCount]
    call PrintDec
    NL

    PRINTL LK_szTopoLevels
    lea rsi, [rel topoInfo]         ; 带索引寻址不能用 RIP 相对，先取基址
    xor ebx, ebx
.rt_lvl_loop:
    cmp ebx, [rsi+TOPO_INFO.levelCount]
    jae .rt_exit

    PRINTL LK_szTopoLevel
    mov ecx, ebx
    call PrintDec

    PRINTL LK_szTopoType
    mov eax, [rsi + TOPO_INFO.lvlType + rbx*4]
    cmp eax, TOPO_TYPE_DIE
    jbe .rt_type_ok
    xor eax, eax
.rt_type_ok:
    lea rdx, [rel topoTypeNames]
    mov rcx, [rdx + rax*8]
    call PrintStr

    PRINTL LK_szTopoShift
    mov ecx, [rsi + TOPO_INFO.lvlShift + rbx*4]
    call PrintDec

    PRINTL LK_szTopoCount
    mov ecx, [rsi + TOPO_INFO.lvlCount + rbx*4]
    call PrintDec
    NL

    inc ebx
    jmp .rt_lvl_loop

.rt_exit:
    add rsp, 28h
    pop rsi
    pop rbx
    ret
