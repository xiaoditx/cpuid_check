; ===========================================================================
; src/include/topology.inc - 拓扑结构定义（CPUID 0x1F / 0x0B）与结果缓冲
;
; 层级类型取自 CPUID 0x1F / 0x0B 的 ECX[15:8]：
;   1=SMT（线程）  2=核心  3=模块  4=瓦片  5=晶粒
; ===========================================================================

%define TOPO_MAX_LEVELS     4           ; 记录的最大层级数
%define TOPO_TYPE_SMT       1
%define TOPO_TYPE_CORE      2
%define TOPO_TYPE_MODULE    3
%define TOPO_TYPE_TILE      4
%define TOPO_TYPE_DIE       5

struc TOPO_INFO
    .apicId         resd 1              ; x2APIC ID（子叶 0 的 EDX）
    .threadCount    resd 1              ; 线程 / 封装
    .coreCount      resd 1              ; 核心 / 封装
    .dieCount       resd 1              ; 晶粒 / 封装
    .levelCount     resd 1              ; 实际记录的层级数
    .leafUsed       resd 1              ; 0x1F / 0x0B，0 表示无拓扑叶
    .lvlType        resd TOPO_MAX_LEVELS
    .lvlShift       resd TOPO_MAX_LEVELS
    .lvlCount       resd TOPO_MAX_LEVELS
endstruc

section .bss

topoInfo    resb TOPO_INFO_size         ; 当前采样处理器的拓扑
