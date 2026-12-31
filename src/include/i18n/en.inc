; ===========================================================================
; src/include/i18n/en.inc - English UI text (.data)
; Symbols carry the _en suffix; all three packs are linked into one binary, selected at runtime via langBase
; Labels are padded to column 22 (colon at column 22) to match zh/ja layout
; ===========================================================================
section .data

; ---------------------------- Generic text --------------------------------
    szTitle_en       db 13, 10, 13, 10, "Local CPU Feature Support", 13, 10, 13, 10, 0
    szNone_en        db "(none)", 0
    szUnknown_en     db "Unknown", 0
    szYes_en         db "Yes", 0
    szNo_en          db "No", 0
    szSupported_en   db "Supported", 0
    szUnsupported_en db "Not supported", 0
    szBytesUnit_en   db " bytes", 0
    szBitsUnit_en    db " bits", 0
    szWays_en        db " ways, line ", 0
    szTscNote_en     db "  (rough estimate via RDTSC + QPC)", 0

; ---------------------------- Command line --------------------------------
    ; --help
    szHelpTitle_en     db 13, 10, 13, 10, "cpuid_check ", APP_VERSION, " - local CPU feature query", 13, 10, 13, 10, 0
    szHelpUsage_en     db "Usage: cpuid_check [options]", 13, 10, 13, 10, 0
    szHelpRaw_en       db "  -r, --raw           dump raw CPUID registers without decoding", 13, 10, 0
    szHelpCpu_en       db "  --cpu <index>       decode only the given logical CPU (0-63, default 0)", 13, 10, 0
    szHelpOneCpu_en    db "  --one-cpu           decode a single processor only (same as --cpu 0)", 13, 10, 0
    szHelpScan_en      db "  --scan              enumerate all logical CPUs and compare signatures/features", 13, 10, 0
    szHelpVersion_en   db "  --version           show version information", 13, 10, 0
    szHelpHelp_en      db "  -h, --help          show this help", 13, 10, 13, 10, 0
    szHelpNote1_en     db "Notes:", 13, 10, 0
    szHelpNote2_en     db "  * The thread is bound to the target logical CPU at startup, so results are repeatable.", 13, 10, 0
    szHelpNote3_en     db "  * Without --raw a decoded, human-readable report is printed.", 13, 10, 13, 10, 0

    ; Errors (written to stderr)
    szErrUnknown_en    db "Error: unknown argument: ", 0
    szErrMissing_en    db "Error: option requires an argument: ", 0
    szErrNumber_en     db "Error: argument is not a valid number: ", 0
    szErrCpuRange_en   db "Error: --cpu out of range (0-63)", 0
    szErrCpuUnavail_en db "Error: the specified processor is not available to this process", 0

    ; --raw output
    szRawTitle_en      db "[Raw CPUID dump]", 13, 10, 0
    szRawScope_en      db "Data Coverage        : 1 logical CPU only (use --cpu to pick one, --scan for the whole machine)", 13, 10, 13, 10, 0

    ; Sampling scope (multi-socket binding result)
    szSecScope_en      db "[Sampling Scope]", 13, 10, 0
    szCpuBound_en      db "Sampled CPU          : ", 0
    szScopeCover_en    db "Data Coverage        : 1 / ", 0
    szScopeCoverTail_en db " logical CPUs (others compared by summary; see [Logical CPU Consistency] at the end)", 13, 10, 13, 10, 0

; ---------------------------- Report: basic info --------------------------
    szSecBasic_en      db "[Basic Information]", 13, 10, 0
    szVendor_en        db "Vendor               : ", 0
    szBrand_en         db "Brand                : ", 0
    szFamily_en        db "Family               : ", 0
    szModel_en         db "Model                : ", 0
    szCodeName_en      db "Code Name            : ", 0
    szStepping_en      db "Stepping             : ", 0
    szType_en          db "Processor Type       : ", 0
    szMaxBasic_en      db "Max Basic Leaf       : ", 0
    szMaxExt_en        db "Max Extended Leaf    : ", 0
    szBrandIdx_en      db "Brand Index          : ", 0
    szClflushSize_en   db "CLFLUSH Line Size    : ", 0
    szLogicalProcs_en  db "Logical CPUs/Package : ", 0
    szApicId_en        db "Initial APIC ID      : ", 0
    szHypervisor_en    db "Hypervisor           : ", 0
    szLongMode_en      db "Long Mode (LM)       : ", 0
    szPhysBits_en      db "Physical Addr Bits   : ", 0
    szLinBits_en       db "Linear Addr Bits     : ", 0
    szTscFreq_en       db "TSC Frequency        : ", 0

    ; Basic info details
    szFamDetail_en     db "  (base ", 0
    szCommaExt_en      db ", ext ", 0
    szHexDetail_en     db "  (0x", 0
    szHyperYes_en      db "detected (running under virtualization)", 0
    szHyperNo_en       db "not detected", 0

    szTypeOEM_en       db "Original OEM", 0
    szTypeOD_en        db "Intel OverDrive", 0
    szTypeDual_en      db "Dual Processor", 0
    szTypeReserved_en  db "Reserved", 0

; ---------------------------- Report: section titles ----------------------
    szSec1EDX_en       db 13, 10, "[CPUID 0x01 EDX features]", 13, 10, 0
    szSec1ECX_en       db 13, 10, "[CPUID 0x01 ECX features]", 13, 10, 0
    szSec7EBX_en       db 13, 10, "[CPUID 0x07:0 EBX features]", 13, 10, 0
    szSec7ECX_en       db 13, 10, "[CPUID 0x07:0 ECX features]", 13, 10, 0
    szSec7EDX_en       db 13, 10, "[CPUID 0x07:0 EDX features]", 13, 10, 0
    szSec7S1_en        db 13, 10, "[CPUID 0x07:1 features]", 13, 10, 0
    szSec6EAX_en       db 13, 10, "[CPUID 0x06 EAX thermal & power management]", 13, 10, 0
    szSec6ECX_en       db 13, 10, "[CPUID 0x06 ECX thermal & power management]", 13, 10, 0
    szSecCache_en      db 13, 10, "[CPUID 0x04 deterministic cache parameters]", 13, 10, 0
    szSecXsave_en      db 13, 10, "[CPUID 0x0D XSAVE area]", 13, 10, 0
    szSecE1ECX_en      db 13, 10, "[CPUID 0x80000001 ECX features]", 13, 10, 0
    szSecE1EDX_en      db 13, 10, "[CPUID 0x80000001 EDX features]", 13, 10, 0
    szSecAmdCache_en   db 13, 10, "[CPUID 0x80000005 / 0x80000006 cache descriptors]", 13, 10, 0
    szSecAVX_en        db 13, 10, "[AVX / AVX-512 availability]", 13, 10, 0
    szSecAMX_en        db 13, 10, "[AMX information (CPUID 0x1D / 0x1E)]", 13, 10, 0

; ---------------------------- Report: subleaf 1 flags ---------------------
    szS1Flags_en       db "EAX flags: ", 0
    szS1FlagsEDX_en    db "EDX flags: ", 0

; ---------------------------- Report: cache ------------------------------
    szCacheItem_en     db "Cache ", 0
    szCacheLevel_en    db " level=", 0
    szCacheType_en     db " type=", 0
    szCacheSize_en     db " size=", 0
    szCacheDetail_en   db "      line size=", 0
    szCacheWays_en     db " ways=", 0
    szCacheSets_en     db " sets=", 0
    szCachePart_en     db " partitions=", 0
    szCacheShared_en   db " shared logical CPUs=", 0
    szCacheCores_en    db " cores per package=", 0
    szSelfInit_en      db " self-initializing", 0
    szFullyAssoc_en    db " fully associative", 0
    szCacheFlags_en    db "      EDX flags: ", 0
    szCacheData_en     db "Data", 0
    szCacheInst_en     db "Instruction", 0
    szCacheUnified_en  db "Unified", 0
    szCacheNone_en     db "No cache information returned (EAX[4:0] = 0)", 0

; ---------------------------- Report: XSAVE ------------------------------
    szXsaveXcr0_en     db "XCR0 Support Bits    : ", 0
    szXsaveEnabled_en  db "Enabled Area Size    : ", 0
    szXsaveMax_en      db "Max Area Size        : ", 0
    szXsaveFeats_en    db "XSAVE Features       : ", 0
    szXcompPrefix_en   db "Component ", 0
    szXcompName_en     db " (", 0
    szXcompSize_en     db ") size=", 0
    szXcompOffset_en   db " offset=", 0
    szXsaveNone_en     db "This CPU provides no XSAVE component information", 0

; ---------------------------- Report: AMD cache --------------------------
    szAmdL1D_en        db "L1 Data Cache        : ", 0
    szAmdL1I_en        db "L1 Instruction Cache : ", 0
    szAmdL2_en         db "L2 Cache             : ", 0
    szAmdL3_en         db "L3 Cache             : ", 0
    szAmdCacheNone_en  db "This CPU provides none of these cache descriptors (use leaf 0x00000004 on Intel)", 0

; ---------------------------- Report: AVX availability -------------------
    szOsxsave_en       db "OSXSAVE              : ", 0
    szXcr0_en          db "XCR0                 : ", 0
    szXmmState_en      db "XMM State Enabled    : ", 0
    szYmmState_en      db "YMM State Enabled    : ", 0
    szZmmState_en      db "ZMM State Enabled    : ", 0
    szAvxUsable_en     db "AVX Usable           : ", 0
    szAvx2Usable_en    db "AVX2 Usable          : ", 0
    szAvx512Usable_en  db "AVX-512 Usable       : ", 0
    szAvxHint_en       db "  Note: the OS did not enable OSXSAVE/XCR0, so AVX and newer instruction sets are unavailable.", 13, 10, 0

; ---------------------------- Report: AMX ---------------------------------
    szAmxMaxPalette_en db "0x1D Max Subleaf     : ", 0
    szAmxTmulFlags_en  db "0x1E EAX Support     : ", 0
    szAmxNone_en       db "This CPU does not support AMX (max basic leaf < 0x1D)", 13, 10, 0

; ---------------------------- Report: topology -----------------------------
    szSecTopo_en       db 13, 10, "[Topology (CPUID 0x1F / 0x0B)]", 13, 10, 0
    szTopoLeaf_en      db "Topology Leaf        : ", 0
    szTopoApicId_en    db "x2APIC ID            : ", 0
    szTopoThreads_en   db "Threads/Package      : ", 0
    szTopoCores_en     db "Cores/Package        : ", 0
    szTopoDies_en      db "Dies/Package         : ", 0
    szTopoLevels_en    db "Level detail:", 13, 10, 0
    szTopoLevel_en     db "  Level ", 0
    szTopoType_en      db " type=", 0
    szTopoShift_en     db " shift=", 0
    szTopoCount_en     db " count=", 0
    szTopoNone_en      db "No 0x1F / 0x0B topology leaf; falling back to the 0x01 EBX fields", 13, 10, 0
    szTopoTypeSmt_en   db "SMT(thread)", 0
    szTopoTypeCore_en  db "Core", 0
    szTopoTypeModule_en db "Module", 0
    szTopoTypeTile_en  db "Tile", 0
    szTopoTypeDie_en   db "Die", 0
    szTopoTypeOther_en db "Other", 0

; ---------------------------- Report: vendor-specific ----------------------
    szSecVendorInfo_en db 13, 10, "[Vendor-specific Extension Info]", 13, 10, 0
    szVendorClass_en   db "Vendor Class         : ", 0
    szVendorNone_en    db "Unknown vendor ID; vendor-specific leaves are skipped", 13, 10, 0
    szAmdCoreCount_en  db "0x80000008 Cores     : ", 0
    szAmdApicIdBits_en db "0x80000008 APIC Bits : ", 0
    szAmdApicIdAuto_en db "  (unspecified, derived from core count)", 0

; ---------------------------- Report: multi-CPU consistency ----------------
    szSecScan_en       db 13, 10, "[Logical CPU Consistency]", 13, 10, 0
    szScanGroups_en    db "Processor Groups     : ", 0
    szScanCpus_en      db "System Logical CPUs  : ", 0
    szScanScanned_en   db "Compared CPUs        : ", 0
    szScanPartial_en   db "Skipped CPUs         : some logical CPUs are outside this process affinity", 13, 10, 0
    szScanScopeNote_en db "Table Scope          : summaries of all logical CPUs; detailed data covers the marked row only", 13, 10, 0
    szScanSrcMark_en   db "  <= detailed report source", 0
    szScanHeader_en    db "   CPU Group:ID     APIC Family Model Step Cores/Thrd Vendor", 13, 10, 0
    szScanNone_en      db "No logical CPU could be enumerated (processor group query failed)", 13, 10, 0
    szScanConsistent_en db "Consistency          : all logical CPUs share the same vendor, signature and feature bits", 13, 10, 0
    szScanInconsistent_en db "Consistency          : logical CPU differences detected (marked with * at line end)", 13, 10, 0
    szScanDiffTags_en  db "Difference           : ", 0
    szDiffVendor_en    db "vendor ", 0
    szDiffSig_en       db "signature ", 0
    szDiffMaxLeaf_en   db "max-leaf ", 0
    szDiffLeaf1_en     db "0x01-features ", 0
    szDiffLeaf7_en     db "0x07-features ", 0
    szDiffExt_en       db "ext-features ", 0

; ---------------------------- Microarchitecture code names ---------------

; ---------------------------- 语言设置相关 ---------------------------------
    szHelpLang_en: db "  --lang <code>       use the given language for this run (zh / en / ja / auto)", 13, 10, 0
    szHelpSetLang_en: db "  --set-lang <code>   save the language preference (registry, auto = follow system)", 13, 10, 0
    szHelpResetLang_en: db "  --reset-lang        clear the saved preference and follow the system language", 13, 10, 0
    szLangSet_en: db "Language preference saved: ", 0
    szLangReset_en: db "Language preference cleared; following the system language", 13, 10, 0
    szLangAuto_en: db "follow system", 0
    szErrLang_en: db "Error: unsupported language code (expect zh / en / ja / auto): ", 0
    szErrRegWrite_en: db "Error: failed to write the language preference to the registry", 0

; ---------------------------- Version information -------------------------
    szVerTitle_en     db 13, 10, 13, 10, "CPUID Check version ", APP_VERSION, " (", APP_HASH, " ", APP_DATE, ")", 13, 10, 0
    szVerLicense_en   db "License              : ", APP_LICENSE, 13, 10, 0
    szVerBuilder_en   db "Built by             : ", APP_BUILDER, 13, 10, 0
    szVerDate_en      db "Built on             : ", APP_STAMP, 13, 10, 0
    szVerToolchain_en db "Toolchain            : ", APP_TOOLCHAIN, 13, 10, 0
    szVerPlatform_en  db "Platform             : ", APP_PLATFORM, 13, 10, 13, 10, 0
