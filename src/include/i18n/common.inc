; ===========================================================================
; src/include/i18n/common.inc - 与语言无关的文本资源（.data）
;
; 内容：格式符号、选项字面量、原始转储字段名、子叶十六进制摘要、
;       指令集/特性名称、微架构码名、XSAVE 组件名、缓存/AMX 标志名。
; 这些文本在中文/英语/日语下完全一致，只在此定义一份。
; 随语言变化的界面文本见 src/include/i18n/<lang>.inc。
; ===========================================================================
section .data

; ---------------------------- 格式符号 -----------------------------------
    szNewLine   db 13, 10, 0
    szSpace     db " ", 0
    szHexPrefix db "0x", 0
    szRParen    db ")", 0
    szLPar      db " (", 0
    szKBUnit    db " KB", 0
    szMHzUnit   db " MHz", 0
    szKBComma   db " KB, ", 0
    szDescEcx   db "  (ECX=", 0
    szDescEdx   db "  (EDX=", 0
    szScanColon db ":", 0
    szScanSlash db "/", 0
    szScanStar  db "*", 0
    szScanGap2  db "  ", 0
    szScanIndent db "   ", 0

; ---------------------------- 选项字面量与版本 ---------------------------------
    szOptRaw        db "--raw", 0
    szOptRawShort   db "-r", 0
    szOptCpu        db "--cpu", 0
    szOptOneCpu     db "--one-cpu", 0
    szOptScan       db "--scan", 0
    szOptVersion    db "--version", 0
    szOptHelp       db "--help", 0
    szOptHelpShort  db "-h", 0

; ---------------------------- 版本信息（见各语言包） -------------------------

; ---------------------------- --raw 输出字段 -----------------------------------
    szRawLeaf       db "leaf=0x", 0
    szRawSubleaf    db " subleaf=0x", 0
    szRawEAX        db " eax=0x", 0
    szRawEBX        db " ebx=0x", 0
    szRawECX        db " ecx=0x", 0
    szRawEDX        db " edx=0x", 0

; ---------------------------- 子叶 1 十六进制摘要 -------------------------------
    szS1Hex         db "EAX = ", 0
    szS1HexMid      db "  EBX = ", 0
    szS1HexMid2     db "  ECX = ", 0
    szS1HexEnd      db "  EDX = ", 0

; ---------------------------- 厂商标识与类别名 ---------------------------------
    ; CPUID 0x00 返回的 12 字节厂商 ID 字面量（用于厂商识别）
    STR szVendorIntelStr,    "GenuineIntel"
    STR szVendorAmdStr,      "AuthenticAMD"
    STR szVendorHygonStr,    "HygonGenuine"
    STR szVendorCentaurStr,  "CentaurHauls"
    STR szVendorShanghaiStr, "  Shanghai  "

    ; 厂商标识对应的可读名称（与 vendorId 序号一一对应）
    STR szVendorNameIntel,   "Intel"
    STR szVendorNameAmd,     "AMD"
    STR szVendorNameHygon,   "Hygon"
    STR szVendorNameCentaur, "VIA/Centaur/Zhaoxin"

; ---------------------------- 纯 ASCII 标签 ------------------------------------
    szE8EBX          db "0x80000008 EBX       : ", 0
    szAmxTileBytes   db "total_tile_bytes     : ", 0
    szAmxBytesPerTile db "bytes_per_tile       : ", 0
    szAmxMaxNames    db "max_names            : ", 0
    szTmulMaxk       db "tmul_maxk            : ", 0
    szTmulMaxn       db "tmul_maxn            : ", 0

; ---------------------------- 特性名称 -----------------------------------
    ; CPUID 0x01 EDX
    STR szFPU,       "FPU"
    STR szVME,       "VME"
    STR szDE,        "DE"
    STR szPSE,       "PSE"
    STR szTSC,       "TSC"
    STR szMSR,       "MSR"
    STR szPAE,       "PAE"
    STR szMCE,       "MCE"
    STR szCX8,       "CX8"
    STR szAPIC,      "APIC"
    STR szSEP,       "SEP"
    STR szMTRR,      "MTRR"
    STR szPGE,       "PGE"
    STR szMCA,       "MCA"
    STR szCMOV,      "CMOV"
    STR szPAT,       "PAT"
    STR szPSE36,     "PSE36"
    STR szPSN,       "PSN"
    STR szCLFSH,     "CLFSH"
    STR szACPI,      "ACPI"
    STR szMMX,       "MMX"
    STR szFXSR,      "FXSR"
    STR szSSE,       "SSE"
    STR szSSE2,      "SSE2"
    STR szSS,        "SS"
    STR szHTT,       "HTT"
    STR szTM,        "TM"
    STR szPBE,       "PBE"

    ; CPUID 0x01 ECX
    STR szSSE3,      "SSE3"
    STR szPCLMUL,    "PCLMULQDQ"
    STR szDTES64,    "DTES64(DS)"
    STR szMONITOR,   "MONITOR"
    STR szDSCPL,     "DS-CPL"
    STR szVMX,       "VMX"
    STR szSMX,       "SMX"
    STR szEIST,      "EIST"
    STR szTM2,       "TM2"
    STR szSSSE3,     "SSSE3"
    STR szCNXTID,    "CNXT-ID"
    STR szSDBG,      "SDBG"
    STR szFMA3,      "FMA3"
    STR szCMPXCHG16B, "CMPXCHG16B"
    STR szXTPR,      "xTPR-Update"
    STR szPDCM,      "PDCM"
    STR szPCID,      "PCID"
    STR szDCA,       "DCA"
    STR szSSE41,     "SSE4.1"
    STR szSSE42,     "SSE4.2"
    STR szX2APIC,    "x2APIC"
    STR szMOVBE,     "MOVBE"
    STR szPOPCNT,    "POPCNT"
    STR szTSCDL,     "TSC-Deadline"
    STR szAESNI,     "AES-NI"
    STR szXSAVE,     "XSAVE"
    STR szOSXSAVE,   "OSXSAVE"
    STR szAVX,       "AVX"
    STR szF16C,      "F16C"
    STR szRDRAND,    "RDRAND"
    STR szHYPERV,    "HYPERVISOR"

    ; CPUID 0x07:0 EBX
    STR szFSGSBASE,  "FSGSBASE"
    STR szTSCADJ,    "TSC_ADJUST"
    STR szSGX,       "SGX"
    STR szBMI1,      "BMI1"
    STR szHLE,       "HLE"
    STR szAVX2,      "AVX2"
    STR szFDPEXC,    "FDP-EXCPT-ONLY"
    STR szSMEP,      "SMEP"
    STR szBMI2,      "BMI2"
    STR szERMS,      "ERMS"
    STR szINVPCID,   "INVPCID"
    STR szRTM,       "RTM"
    STR szPQM,       "RDT-M/PQM"
    STR szFPUCSDS,   "FPU-CS-DS-DEPRECATED"
    STR szMPX,       "MPX"
    STR szPQE,       "RDT-A/PQE"
    STR szAVX512F,   "AVX512F"
    STR szAVX512DQ,  "AVX512DQ"
    STR szRDSEED,    "RDSEED"
    STR szADX,       "ADX"
    STR szSMAP,      "SMAP"
    STR szAVX512IFMA, "AVX512IFMA"
    STR szPCOMMIT,   "PCOMMIT"
    STR szCLFLUSHOPT, "CLFLUSHOPT"
    STR szCLWB,      "CLWB"
    STR szINTPT,     "INTEL-PT"
    STR szAVX512PF,  "AVX512PF"
    STR szAVX512ER,  "AVX512ER"
    STR szAVX512CD,  "AVX512CD"
    STR szSHA,       "SHA"
    STR szAVX512BW,  "AVX512BW"
    STR szAVX512VL,  "AVX512VL"

    ; CPUID 0x07:0 ECX
    STR szPREFETCHWT1, "PREFETCHWT1"
    STR szAVX512VBMI, "AVX512_VBMI"
    STR szUMIP,      "UMIP"
    STR szPKU,       "PKU"
    STR szOSPKE,     "OSPKE"
    STR szWAITPKG,   "WAITPKG"
    STR szAVX512VBMI2, "AVX512_VBMI2"
    STR szCETSS,     "CET-SS"
    STR szGFNI,      "GFNI"
    STR szVAES,      "VAES"
    STR szVPCLMULQDQ, "VPCLMULQDQ"
    STR szAVX512VNNI, "AVX512_VNNI"
    STR szAVX512BITALG, "AVX512_BITALG"
    STR szTMEEN,     "TME-EN"
    STR szAVX512VPOPCNTDQ, "AVX512_VPOPCNTDQ"
    STR szLA57,      "LA57"
    STR szRDPID,     "RDPID"
    STR szBUSLOCK,   "BUS-LOCK-DETECT"
    STR szCLDEMOTE,  "CLDEMOTE"
    STR szMOVDIRI,   "MOVDIRI"
    STR szMOVDIR64B, "MOVDIR64B"
    STR szENQCMD,    "ENQCMD"
    STR szSGXLC,     "SGX-LC"
    STR szPKS,       "PKS"

    ; CPUID 0x07:0 EDX
    STR szAVX512_4VNNIW, "AVX512_4VNNIW"
    STR szAVX512_4FMAPS, "AVX512_4FMAPS"
    STR szFSRM,      "FSRM"
    STR szUINTR,     "UINTR"
    STR szAVX512VP2INTERSECT, "AVX512_VP2INTERSECT"
    STR szSRBDSCTRL, "SRBDS-CTRL"
    STR szMDCLEAR,   "MD-CLEAR"
    STR szRTMALWAYSABORT, "RTM-ALWAYS-ABORT"
    STR szTSXFORCEABORT, "TSX-FORCE-ABORT"
    STR szSERIALIZE, "SERIALIZE"
    STR szHYBRID,    "HYBRID"
    STR szTSXLDTRK,  "TSXLDTRK"
    STR szPCONFIG,   "PCONFIG"
    STR szCETIBT,    "CET-IBT"
    STR szAMXBF16,   "AMX-BF16"
    STR szAMXTILE,   "AMX-TILE"
    STR szAMXINT8,   "AMX-INT8"
    STR szIBRSIBPB,  "IBRS/IBPB"
    STR szSTIBP,     "STIBP"
    STR szL1DFLUSH,  "L1D-FLUSH"
    STR szARCHCAP,   "ARCH-CAPABILITIES"
    STR szSSBD,      "SSBD"

    ; CPUID 0x07:1
    STR szAMXFP16,   "AMX-FP16"
    STR szAMXCOMPLEX, "AMX-COMPLEX"

    ; CPUID 0x06
    STR szDTS,       "DTS"
    STR szTURBO,     "TURBO"
    STR szARAT,      "ARAT"
    STR szPLN,       "PLN"
    STR szECMD,      "ECMD"
    STR szPTM,       "PTM"
    STR szHWP,       "HWP"
    STR szHWPNOTIFY, "HWP-NOTIFY"
    STR szHWPACTWIN, "HWP-ACTIVITY-WINDOW"
    STR szHWPEPP,    "HWP-EPP"
    STR szHDC,       "HDC"
    STR szTURBOMAX3, "TURBO-MAX3"
    STR szHWPCAP,    "HWP-CAPABILITIES"
    STR szHWPPECI,   "HWP-PECI"
    STR szHWPHWFB,   "HWP-HW-FEEDBACK"
    STR szHWPIDLEFB, "HWP-IDLE-FEEDBACK"
    STR szITD,       "THREAD-DIRECTOR"
    STR szMPERFAPERF, "MPERF/APERF"
    STR szPERFBIAS,  "PERF-BIAS-PREF"

    ; CPUID 0x80000001 ECX
    STR szLAHF64,    "LAHF/SAHF-64"
    STR szSVM,       "SVM"
    STR szABM,       "ABM(LZCNT)"
    STR szSSE4A,     "SSE4A"
    STR szMISALIGNSSE, "MISALIGNSSE"
    STR sz3DNOWPF,   "3DNowPrefetch"
    STR szIBS,       "IBS"
    STR szXOP,       "XOP"
    STR szWDT,       "WDT"
    STR szFMA4,      "FMA4"
    STR szTBM,       "TBM"
    STR szTOPOEXT,   "TOPOEXT"
    STR szPERFCORE,  "PERFCTR-EXT-CORE"
    STR szOSVW,      "OSVW"

    ; CPUID 0x80000001 EDX（其余复用 0x01 EDX 名称）
    STR szSYSCALL,   "SYSCALL/SYSRET"
    STR szNX,        "NX/XD"
    STR szPAGE1GB,   "1GB-PAGE"
    STR szRDTSCP,    "RDTSCP"
    STR szLM,        "LM(64bit)"
    STR sz3DNOWEXT,  "3DNowExt"
    STR sz3DNOW,     "3DNow"
    STR szMP,        "MP"
    STR szMMXEXT,    "MMX-EXT"

    ; CPUID 0x1E EAX
    STR szAMXFP8,    "AMX-FP8"
    STR szAMXTRANSPOSE, "AMX-TRANSPOSE"
    STR szAMXTF32,   "AMX-TF32"
    STR szAMXAVX512, "AMX-AVX512"
    STR szAMXMOVRS,  "AMX-MOVRS"

    ; 缓存 EDX 标志
    STR szWBINVD,    "WBINVD"
    STR szInclusive, "INCLUSIVE"
    STR szComplexIdx, "COMPLEX-INDEX"

    ; XSAVE 特性（0x0D 子叶 1 EBX）
    STR szXSAVEOPT,  "XSAVEOPT"
    STR szXSAVEC,    "XSAVEC"
    STR szXGETBV1,   "XGETBV-ECX1"
    STR szXSAVES,    "XSAVES"

    ; XSAVE 组件名称
    STR szCompYmm,      "AVX YMM"
    STR szCompBndRegs,  "MPX BNDREGS"
    STR szCompBndCsr,   "MPX BNDCSR"
    STR szCompOpmask,   "AVX-512 Opmask"
    STR szCompZmmHi256, "AVX-512 ZMM_Hi256"
    STR szCompHi16Zmm,  "AVX-512 Hi16_ZMM"
    STR szCompPt,       "Processor Trace"
    STR szCompPkru,     "PKRU"
    STR szCompTileCfg,  "AMX XTILECFG"
    STR szCompTileData, "AMX XTILEDATA"

    ; 微架构码名（产品名，各语言一致，故不随界面语言变化）
    STR szCnMerom,      "Core 2 Merom/Conroe (65nm)"
    STR szCnPenryn,     "Core 2 Penryn/Wolfdale/Yorkfield (45nm)"
    STR szCnBonnell,    "Atom Bonnell"
    STR szCnNehalem,    "Nehalem"
    STR szCnWestmere,   "Westmere"
    STR szCnSandy,      "Sandy Bridge"
    STR szCnSandyE,     "Sandy Bridge-E"
    STR szCnIvy,        "Ivy Bridge"
    STR szCnIvyE,       "Ivy Bridge-E"
    STR szCnHaswell,    "Haswell"
    STR szCnHaswellULT, "Haswell ULT"
    STR szCnHaswellGT3e, "Haswell GT3e"
    STR szCnHaswellE,   "Haswell-E/EP"
    STR szCnBroadwellU, "Broadwell-U/Y"
    STR szCnBroadwellH, "Broadwell-H"
    STR szCnBroadwellE, "Broadwell-E/EP"
    STR szCnBroadwellDE, "Broadwell-DE"
    STR szCnSkylakeU,   "Skylake-U/Y"
    STR szCnSkylakeHS,  "Skylake-H/S"
    STR szCnSkylakeX,   "Skylake-X / Cascade Lake"
    STR szCnKnightsL,   "Knights Landing (Xeon Phi)"
    STR szCnApollo,     "Apollo Lake (Goldmont)"
    STR szCnDenverton,  "Denverton (Atom)"
    STR szCnGemini,     "Gemini Lake (Goldmont Plus)"
    STR szCnIceY,       "Ice Lake-Y"
    STR szCnIceU,       "Ice Lake-U"
    STR szCnIceSP,      "Ice Lake-SP"
    STR szCnTigerU,     "Tiger Lake-U/Y"
    STR szCnTigerH,     "Tiger Lake-H"
    STR szCnRocket,     "Rocket Lake"
    STR szCnAlderS,     "Alder Lake-S"
    STR szCnAlderP,     "Alder Lake-P"
    STR szCnAlderM,     "Alder Lake-M / Jasper Lake"
    STR szCnRaptorS,    "Raptor Lake-S"
    STR szCnSapphire,   "Sapphire Rapids"
    STR szCnEmerald,    "Emerald Rapids"
    STR szCnMeteor,     "Meteor Lake"
    STR szCnK8,         "AMD K8 (Family 0Fh)"
    STR szCnJaguar,     "AMD Jaguar / Puma (Family 10h/16h)"
    STR szCnZen,        "AMD Zen / Zen+ / Zen 2 (Family 17h)"
    STR szCnZen3,       "AMD Zen 3 / Zen 4 (Family 19h)"
    STR szCnZen5,       "AMD Zen 5 (Family 1Ah)"
    STR szCnDhyana,     "Hygon Dhyana (Family 18h)"
    STR szCnNetBurst,   "Intel NetBurst (Family 0Fh)"
    STR szCnZhaoxin,    "Zhaoxin / Centaur (Family 6h)"
    STR szCnBulldozer,  "AMD Bulldozer/Piledriver/Steamroller/Excavator series"

; ---------------------------- 语言选择（选项字面量与注册表） -------------------
    szOptLang       db "--lang", 0
    szOptSetLang    db "--set-lang", 0
    szOptResetLang  db "--reset-lang", 0

    szLangCodeZh    db "zh", 0
    szLangCodeEn    db "en", 0
    szLangCodeJa    db "ja", 0
    szLangCodeAuto  db "auto", 0

    ; 偏好保存位置：HKCU\Software\cpuid_check 的 Lang 值（REG_SZ）
    szRegSubKey     db "Software\cpuid_check", 0
    szRegValueLang  db "Lang", 0

