; ===========================================================================
; src/include/multicore.inc - 多逻辑处理器扫描的常量、记录结构与结果缓冲
;
; CPU_REC 只保存"签名 + 关键特性寄存器 + 拓扑"摘要，不保存完整缓存/XSAVE
; 明细，以便在有限内存里覆盖整机的全部逻辑处理器。
; ===========================================================================

%define MAX_SCAN_CPUS       256         ; 可记录的最大逻辑处理器数
%define MAX_SCAN_GROUPS     16          ; 可遍历的最大处理器组数

; 与首个记录（CPU 0）的差异类别，可按位组合
%define DIFF_VENDOR     01h             ; 厂商标识不同
%define DIFF_SIG        02h             ; 处理器签名（Family/Model/Stepping）不同
%define DIFF_MAXLEAF    04h             ; 最大基础 / 扩展功能号不同
%define DIFF_LEAF1      08h             ; CPUID 0x01 ECX/EDX 特性不同
%define DIFF_LEAF7      10h             ; CPUID 0x07 EBX/ECX/EDX 特性不同
%define DIFF_EXTL       20h             ; CPUID 0x80000001 ECX/EDX 特性不同

struc CPU_REC
    .groupId        resd 1              ; 处理器组号
    .cpuIndex       resd 1              ; 组内逻辑处理器号
    .sigEAX         resd 1              ; 处理器签名（CPUID 0x01 EAX）
    .vendorId       resd 1              ; VENDOR_*
    .family         resd 1              ; 显示 Family
    .model          resd 1              ; 显示 Model
    .stepping       resd 1
    .maxBasic       resd 1
    .maxExt         resd 1
    .l1ECX          resd 1
    .l1EDX          resd 1
    .l7EBX          resd 1
    .l7ECX          resd 1
    .l7EDX          resd 1
    .e1ECX          resd 1
    .e1EDX          resd 1
    .diff           resd 1              ; 与记录 0 的差异类别
    .topo           resb TOPO_INFO_size
endstruc

section .bss

cpuRecs         resb MAX_SCAN_CPUS * CPU_REC_size
cpuRecCount     resd 1                  ; 实际记录的逻辑处理器数
scanGroupCount  resd 1                  ; 实际遍历的处理器组数
scanSystemCpus  resd 1                  ; 系统逻辑处理器总数
diffUnion       resd 1                  ; 全部差异类别的并集

alignb 16                               ; GROUP_AFFINITY 必须 8 字节对齐
gaBuf           resb 16                 ; GROUP_AFFINITY（绑定目标）
gaSaved         resb 16                 ; GROUP_AFFINITY（扫描前保存）
