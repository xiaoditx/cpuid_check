; ===========================================================================
; src/tables.inc - 特性表、码名表、XSAVE 组件表（.data）
; ===========================================================================
section .data

; ---------------------------- CPUID 0x01 EDX ------------------------------
    featureTable1EDX:
        FEATURE 0x00000001, szFPU
        FEATURE 0x00000002, szVME
        FEATURE 0x00000004, szDE
        FEATURE 0x00000008, szPSE
        FEATURE 0x00000010, szTSC
        FEATURE 0x00000020, szMSR
        FEATURE 0x00000040, szPAE
        FEATURE 0x00000080, szMCE
        FEATURE 0x00000100, szCX8
        FEATURE 0x00000200, szAPIC
        FEATURE 0x00000800, szSEP
        FEATURE 0x00001000, szMTRR
        FEATURE 0x00002000, szPGE
        FEATURE 0x00004000, szMCA
        FEATURE 0x00008000, szCMOV
        FEATURE 0x00010000, szPAT
        FEATURE 0x00020000, szPSE36
        FEATURE 0x00040000, szPSN
        FEATURE 0x00400000, szACPI
        FEATURE 0x00800000, szCLFSH
        FEATURE 0x01000000, szMMX
        FEATURE 0x02000000, szFXSR
        FEATURE 0x04000000, szSSE
        FEATURE 0x08000000, szSSE2
        FEATURE 0x10000000, szSS
        FEATURE 0x20000000, szHTT
        FEATURE 0x40000000, szTM
        FEATURE 0x80000000, szPBE
    FEATURE_COUNT_1EDX equ ($ - featureTable1EDX) / FEATURE_ENTRY_size

; ---------------------------- CPUID 0x01 ECX ------------------------------
    featureTable1ECX:
        FEATURE 0x00000001, szSSE3
        FEATURE 0x00000002, szPCLMUL
        FEATURE 0x00000004, szDTES64
        FEATURE 0x00000008, szMONITOR
        FEATURE 0x00000010, szDSCPL
        FEATURE 0x00000020, szVMX
        FEATURE 0x00000040, szSMX
        FEATURE 0x00000080, szEIST
        FEATURE 0x00000100, szTM2
        FEATURE 0x00000200, szSSSE3
        FEATURE 0x00000400, szCNXTID
        FEATURE 0x00000800, szSDBG
        FEATURE 0x00001000, szFMA3
        FEATURE 0x00002000, szCMPXCHG16B
        FEATURE 0x00004000, szXTPR
        FEATURE 0x00008000, szPDCM
        FEATURE 0x00020000, szPCID
        FEATURE 0x00040000, szDCA
        FEATURE 0x00080000, szSSE41
        FEATURE 0x00100000, szSSE42
        FEATURE 0x00200000, szX2APIC
        FEATURE 0x00400000, szMOVBE
        FEATURE 0x00800000, szPOPCNT
        FEATURE 0x01000000, szTSCDL
        FEATURE 0x02000000, szAESNI
        FEATURE 0x04000000, szXSAVE
        FEATURE 0x08000000, szOSXSAVE
        FEATURE 0x10000000, szAVX
        FEATURE 0x20000000, szF16C
        FEATURE 0x40000000, szRDRAND
        FEATURE 0x80000000, szHYPERV
    FEATURE_COUNT_1ECX equ ($ - featureTable1ECX) / FEATURE_ENTRY_size

; ---------------------------- CPUID 0x07:0 --------------------------------
    featureTable7EBX:
        FEATURE 0x00000001, szFSGSBASE
        FEATURE 0x00000002, szTSCADJ
        FEATURE 0x00000004, szSGX
        FEATURE 0x00000008, szBMI1
        FEATURE 0x00000010, szHLE
        FEATURE 0x00000020, szAVX2
        FEATURE 0x00000040, szFDPEXC
        FEATURE 0x00000080, szSMEP
        FEATURE 0x00000100, szBMI2
        FEATURE 0x00000200, szERMS
        FEATURE 0x00000400, szINVPCID
        FEATURE 0x00000800, szRTM
        FEATURE 0x00001000, szPQM
        FEATURE 0x00002000, szFPUCSDS
        FEATURE 0x00004000, szMPX
        FEATURE 0x00008000, szPQE
        FEATURE 0x00010000, szAVX512F
        FEATURE 0x00020000, szAVX512DQ
        FEATURE 0x00040000, szRDSEED
        FEATURE 0x00080000, szADX
        FEATURE 0x00100000, szSMAP
        FEATURE 0x00200000, szAVX512IFMA
        FEATURE 0x00400000, szPCOMMIT
        FEATURE 0x00800000, szCLFLUSHOPT
        FEATURE 0x01000000, szCLWB
        FEATURE 0x02000000, szINTPT
        FEATURE 0x04000000, szAVX512PF
        FEATURE 0x08000000, szAVX512ER
        FEATURE 0x10000000, szAVX512CD
        FEATURE 0x20000000, szSHA
        FEATURE 0x40000000, szAVX512BW
        FEATURE 0x80000000, szAVX512VL
    FEATURE_COUNT_7EBX equ ($ - featureTable7EBX) / FEATURE_ENTRY_size

    featureTable7ECX:
        FEATURE 0x00000001, szPREFETCHWT1
        FEATURE 0x00000002, szAVX512VBMI
        FEATURE 0x00000004, szUMIP
        FEATURE 0x00000008, szPKU
        FEATURE 0x00000010, szOSPKE
        FEATURE 0x00000020, szWAITPKG
        FEATURE 0x00000040, szAVX512VBMI2
        FEATURE 0x00000080, szCETSS
        FEATURE 0x00000100, szGFNI
        FEATURE 0x00000200, szVAES
        FEATURE 0x00000400, szVPCLMULQDQ
        FEATURE 0x00000800, szAVX512VNNI
        FEATURE 0x00001000, szAVX512BITALG
        FEATURE 0x00002000, szTMEEN
        FEATURE 0x00004000, szAVX512VPOPCNTDQ
        FEATURE 0x00010000, szLA57
        FEATURE 0x00400000, szRDPID
        FEATURE 0x01000000, szBUSLOCK
        FEATURE 0x02000000, szCLDEMOTE
        FEATURE 0x08000000, szMOVDIRI
        FEATURE 0x10000000, szMOVDIR64B
        FEATURE 0x20000000, szENQCMD
        FEATURE 0x40000000, szSGXLC
        FEATURE 0x80000000, szPKS
    FEATURE_COUNT_7ECX equ ($ - featureTable7ECX) / FEATURE_ENTRY_size

    featureTable7EDX:
        FEATURE 0x00000004, szAVX512_4VNNIW
        FEATURE 0x00000008, szAVX512_4FMAPS
        FEATURE 0x00000010, szFSRM
        FEATURE 0x00000020, szUINTR
        FEATURE 0x00000100, szAVX512VP2INTERSECT
        FEATURE 0x00000200, szSRBDSCTRL
        FEATURE 0x00000400, szMDCLEAR
        FEATURE 0x00000800, szRTMALWAYSABORT
        FEATURE 0x00002000, szTSXFORCEABORT
        FEATURE 0x00004000, szSERIALIZE
        FEATURE 0x00008000, szHYBRID
        FEATURE 0x00010000, szTSXLDTRK
        FEATURE 0x00040000, szPCONFIG
        FEATURE 0x00100000, szCETIBT
        FEATURE 0x00400000, szAMXBF16
        FEATURE 0x01000000, szAMXTILE
        FEATURE 0x02000000, szAMXINT8
        FEATURE 0x04000000, szIBRSIBPB
        FEATURE 0x08000000, szSTIBP
        FEATURE 0x10000000, szL1DFLUSH
        FEATURE 0x20000000, szARCHCAP
        FEATURE 0x80000000, szSSBD
    FEATURE_COUNT_7EDX equ ($ - featureTable7EDX) / FEATURE_ENTRY_size

    ; CPUID 0x07:1：AMX-FP16（EAX）/ AMX-COMPLEX（EDX）
    featureTable7S1EAX:
        FEATURE 0x00200000, szAMXFP16
    FEATURE_COUNT_7S1EAX equ ($ - featureTable7S1EAX) / FEATURE_ENTRY_size

    featureTable7S1EDX:
        FEATURE 0x00000100, szAMXCOMPLEX
    FEATURE_COUNT_7S1EDX equ ($ - featureTable7S1EDX) / FEATURE_ENTRY_size

; ---------------------------- CPUID 0x06 ----------------------------------
    featureTable6EAX:
        FEATURE 0x00000001, szDTS
        FEATURE 0x00000002, szTURBO
        FEATURE 0x00000004, szARAT
        FEATURE 0x00000008, szPLN
        FEATURE 0x00000010, szECMD
        FEATURE 0x00000020, szPTM
        FEATURE 0x00000080, szHWP
        FEATURE 0x00000100, szHWPNOTIFY
        FEATURE 0x00000200, szHWPACTWIN
        FEATURE 0x00000400, szHWPEPP
        FEATURE 0x00002000, szHDC
        FEATURE 0x00004000, szTURBOMAX3
        FEATURE 0x00008000, szHWPCAP
        FEATURE 0x00010000, szHWPPECI
        FEATURE 0x00080000, szHWPHWFB
        FEATURE 0x00100000, szHWPIDLEFB
        FEATURE 0x00800000, szITD
    FEATURE_COUNT_6EAX equ ($ - featureTable6EAX) / FEATURE_ENTRY_size

    featureTable6ECX:
        FEATURE 0x00000001, szMPERFAPERF
        FEATURE 0x00000008, szPERFBIAS
    FEATURE_COUNT_6ECX equ ($ - featureTable6ECX) / FEATURE_ENTRY_size

; ---------------------------- CPUID 0x0D ----------------------------------
    ; 子叶 1 EBX 特性
    featureTableXsaveFeat:
        FEATURE 0x00000001, szXSAVEOPT
        FEATURE 0x00000002, szXSAVEC
        FEATURE 0x00000004, szXGETBV1
        FEATURE 0x00000008, szXSAVES
    FEATURE_COUNT_XSAVEFEAT equ ($ - featureTableXsaveFeat) / FEATURE_ENTRY_size

    ; 组件表：bit 字段为子叶号
    xsaveCompTable:
        FEATURE 2,  szCompYmm
        FEATURE 3,  szCompBndRegs
        FEATURE 4,  szCompBndCsr
        FEATURE 5,  szCompOpmask
        FEATURE 6,  szCompZmmHi256
        FEATURE 7,  szCompHi16Zmm
        FEATURE 8,  szCompPt
        FEATURE 9,  szCompPkru
        FEATURE 17, szCompTileCfg
        FEATURE 18, szCompTileData
    FEATURE_COUNT_XCOMP equ ($ - xsaveCompTable) / FEATURE_ENTRY_size

; ---------------------------- CPUID 0x80000001 ----------------------------
    featureTableE1ECX:
        FEATURE 0x00000001, szLAHF64
        FEATURE 0x00000004, szSVM
        FEATURE 0x00000020, szABM
        FEATURE 0x00000040, szSSE4A
        FEATURE 0x00000080, szMISALIGNSSE
        FEATURE 0x00000100, sz3DNOWPF
        FEATURE 0x00000400, szIBS
        FEATURE 0x00000800, szXOP
        FEATURE 0x00002000, szWDT
        FEATURE 0x00010000, szFMA4
        FEATURE 0x00200000, szTBM
        FEATURE 0x00400000, szTOPOEXT
        FEATURE 0x00800000, szPERFCORE
        FEATURE 0x08000000, szOSVW
    FEATURE_COUNT_E1ECX equ ($ - featureTableE1ECX) / FEATURE_ENTRY_size

    featureTableE1EDX:
        FEATURE 0x00000001, szFPU
        FEATURE 0x00000002, szVME
        FEATURE 0x00000004, szDE
        FEATURE 0x00000008, szPSE
        FEATURE 0x00000010, szTSC
        FEATURE 0x00000020, szMSR
        FEATURE 0x00000040, szPAE
        FEATURE 0x00000100, szCX8
        FEATURE 0x00000200, szAPIC
        FEATURE 0x00000800, szSYSCALL
        FEATURE 0x00001000, szMTRR
        FEATURE 0x00002000, szPGE
        FEATURE 0x00004000, szMCA
        FEATURE 0x00008000, szCMOV
        FEATURE 0x00010000, szPAT
        FEATURE 0x00020000, szPSE36
        FEATURE 0x00080000, szMP
        FEATURE 0x00100000, szNX
        FEATURE 0x00400000, szMMXEXT
        FEATURE 0x02000000, szFXSR
        FEATURE 0x04000000, szPAGE1GB
        FEATURE 0x08000000, szRDTSCP
        FEATURE 0x20000000, szLM
        FEATURE 0x40000000, sz3DNOWEXT
        FEATURE 0x80000000, sz3DNOW
    FEATURE_COUNT_E1EDX equ ($ - featureTableE1EDX) / FEATURE_ENTRY_size

; ---------------------------- CPUID 0x1E ----------------------------------
    featureTable1EEAX:
        FEATURE 0x00000001, szAMXINT8
        FEATURE 0x00000002, szAMXBF16
        FEATURE 0x00000004, szAMXCOMPLEX
        FEATURE 0x00000008, szAMXFP16
        FEATURE 0x00000010, szAMXFP8
        FEATURE 0x00000020, szAMXTRANSPOSE
        FEATURE 0x00000040, szAMXTF32
        FEATURE 0x00000080, szAMXAVX512
        FEATURE 0x00000100, szAMXMOVRS
    FEATURE_COUNT_1EEAX equ ($ - featureTable1EEAX) / FEATURE_ENTRY_size

; ---------------------------- 缓存 EDX 标志 -------------------------------
    featureTableCacheFlags:
        FEATURE 0x00000001, szWBINVD
        FEATURE 0x00000002, szInclusive
        FEATURE 0x00000004, szComplexIdx
    FEATURE_COUNT_CACHEFLAGS equ ($ - featureTableCacheFlags) / FEATURE_ENTRY_size

; ---------------------------------------------------------------------------
; 微架构码名表：MODEL <厂商标识> <Family> <Model> <码名>
;   厂商 0 = 不限定；Model -1 = 通配
;   Family 6 同时被 Intel 与 VIA/Centaur/兆芯使用，Family 15 同时被
;   Intel（NetBurst）与 AMD（K8）使用，必须靠厂商标识区分
; ---------------------------------------------------------------------------
    modelTable:
        MODEL VENDOR_INTEL, 6,  15,  szCnMerom
        MODEL VENDOR_INTEL, 6,  23,  szCnPenryn
        MODEL VENDOR_INTEL, 6,  26,  szCnNehalem
        MODEL VENDOR_INTEL, 6,  28,  szCnBonnell
        MODEL VENDOR_INTEL, 6,  30,  szCnNehalem
        MODEL VENDOR_INTEL, 6,  31,  szCnNehalem
        MODEL VENDOR_INTEL, 6,  37,  szCnWestmere
        MODEL VENDOR_INTEL, 6,  38,  szCnWestmere
        MODEL VENDOR_INTEL, 6,  42,  szCnSandy
        MODEL VENDOR_INTEL, 6,  45,  szCnSandyE
        MODEL VENDOR_INTEL, 6,  58,  szCnIvy
        MODEL VENDOR_INTEL, 6,  60,  szCnHaswell
        MODEL VENDOR_INTEL, 6,  61,  szCnBroadwellU
        MODEL VENDOR_INTEL, 6,  62,  szCnIvyE
        MODEL VENDOR_INTEL, 6,  63,  szCnHaswellE
        MODEL VENDOR_INTEL, 6,  69,  szCnHaswellULT
        MODEL VENDOR_INTEL, 6,  70,  szCnHaswellGT3e
        MODEL VENDOR_INTEL, 6,  71,  szCnBroadwellH
        MODEL VENDOR_INTEL, 6,  78,  szCnSkylakeU
        MODEL VENDOR_INTEL, 6,  79,  szCnBroadwellE
        MODEL VENDOR_INTEL, 6,  85,  szCnSkylakeX
        MODEL VENDOR_INTEL, 6,  86,  szCnBroadwellDE
        MODEL VENDOR_INTEL, 6,  87,  szCnKnightsL
        MODEL VENDOR_INTEL, 6,  92,  szCnApollo
        MODEL VENDOR_INTEL, 6,  94,  szCnSkylakeHS
        MODEL VENDOR_INTEL, 6,  95,  szCnDenverton
        MODEL VENDOR_INTEL, 6,  106, szCnIceSP
        MODEL VENDOR_INTEL, 6,  122, szCnGemini
        MODEL VENDOR_INTEL, 6,  125, szCnIceY
        MODEL VENDOR_INTEL, 6,  126, szCnIceU
        MODEL VENDOR_INTEL, 6,  140, szCnTigerU
        MODEL VENDOR_INTEL, 6,  141, szCnTigerH
        MODEL VENDOR_INTEL, 6,  143, szCnSapphire
        MODEL VENDOR_INTEL, 6,  151, szCnAlderS
        MODEL VENDOR_INTEL, 6,  154, szCnAlderP
        MODEL VENDOR_INTEL, 6,  156, szCnAlderM
        MODEL VENDOR_INTEL, 6,  167, szCnRocket
        MODEL VENDOR_INTEL, 6,  170, szCnMeteor
        MODEL VENDOR_INTEL, 6,  183, szCnRaptorS
        MODEL VENDOR_INTEL, 6,  207, szCnEmerald
        MODEL VENDOR_INTEL, 15, -1,  szCnNetBurst
        MODEL VENDOR_AMD,   15, -1,  szCnK8
        MODEL VENDOR_AMD,   16, -1,  szCnJaguar
        MODEL VENDOR_AMD,   17, -1,  szCnZen
        MODEL VENDOR_AMD,   19, -1,  szCnZen3
        MODEL VENDOR_AMD,   21, -1,  szCnBulldozer
        MODEL VENDOR_AMD,   26, -1,  szCnZen5
        MODEL VENDOR_HYGON, 24, -1,  szCnDhyana
        MODEL VENDOR_CENTAUR, 6, -1, szCnZhaoxin
    MODEL_COUNT equ ($ - modelTable) / MODEL_ENTRY_size

; ---------------------------- 名称索引表 ----------------------------------
    cacheTypeNames: dq szNone, szCacheData, szCacheInst, szCacheUnified
    typeNames:      dq szTypeOEM, szTypeOD, szTypeDual, szTypeReserved

    ; 拓扑层级类型名（0 = 其他，1 = SMT，2 = 核心，3 = 模块，4 = 瓦片，5 = 晶粒）
    topoTypeNames:  dq szTopoTypeOther, szTopoTypeSmt, szTopoTypeCore, \
                       szTopoTypeModule, szTopoTypeTile, szTopoTypeDie

    hexDigits   db "0123456789ABCDEF"
