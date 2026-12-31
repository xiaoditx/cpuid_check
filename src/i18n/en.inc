; ===========================================================================
; src/i18n/en.inc - English UI text (.data)
; Labels are padded to column 22 (colon at column 22) to match zh/ja layout
; ===========================================================================
section .data

; ---------------------------- Generic text --------------------------------
    szTitle       db 13, 10, 13, 10, "Local CPU Feature Support", 13, 10, 13, 10, 0
    szNone        db "(none)", 0
    szUnknown     db "Unknown", 0
    szYes         db "Yes", 0
    szNo          db "No", 0
    szSupported   db "Supported", 0
    szUnsupported db "Not supported", 0
    szBytesUnit   db " bytes", 0
    szBitsUnit    db " bits", 0
    szWays        db " ways, line ", 0
    szTscNote     db "  (rough estimate via RDTSC + QPC)", 0

; ---------------------------- Command line --------------------------------
    ; --help
    szHelpTitle     db 13, 10, 13, 10, "cpuid_check 1.0.0 - local CPU feature query", 13, 10, 13, 10, 0
    szHelpUsage     db "Usage: cpuid_check [options]", 13, 10, 13, 10, 0
    szHelpRaw       db "  -r, --raw           dump raw CPUID registers without decoding", 13, 10, 0
    szHelpCpu       db "      --cpu <index>   decode only the given logical CPU (0-63, default 0)", 13, 10, 0
    szHelpOneCpu    db "      --one-cpu       decode a single processor only (same as --cpu 0)", 13, 10, 0
    szHelpScan      db "      --scan          enumerate all logical CPUs and compare signatures/features", 13, 10, 0
    szHelpVersion   db "      --version       show version information", 13, 10, 0
    szHelpHelp      db "  -h, --help          show this help", 13, 10, 13, 10, 0
    szHelpNote1     db "Notes:", 13, 10, 0
    szHelpNote2     db "  * The thread is bound to the target logical CPU at startup, so results are repeatable.", 13, 10, 0
    szHelpNote3     db "  * Without --raw a decoded, human-readable report is printed.", 13, 10, 13, 10, 0

    ; Errors (written to stderr)
    szErrUnknown    db "Error: unknown argument: ", 0
    szErrMissing    db "Error: option requires an argument: ", 0
    szErrNumber     db "Error: argument is not a valid number: ", 0
    szErrCpuRange   db "Error: --cpu out of range (0-63)", 0
    szErrCpuUnavail db "Error: the specified processor is not available to this process", 0

    ; --raw output
    szRawTitle      db "[Raw CPUID dump]", 13, 10, 0
    szRawScope      db "Data Coverage        : 1 logical CPU only (use --cpu to pick one, --scan for the whole machine)", 13, 10, 13, 10, 0

    ; Sampling scope (multi-socket binding result)
    szSecScope      db "[Sampling Scope]", 13, 10, 0
    szCpuBound      db "Sampled CPU          : ", 0
    szScopeCover    db "Data Coverage        : 1 / ", 0
    szScopeCoverTail db " logical CPUs (others compared by summary; see [Logical CPU Consistency] at the end)", 13, 10, 13, 10, 0

; ---------------------------- Report: basic info --------------------------
    szSecBasic      db "[Basic Information]", 13, 10, 0
    szVendor        db "Vendor               : ", 0
    szBrand         db "Brand                : ", 0
    szFamily        db "Family               : ", 0
    szModel         db "Model                : ", 0
    szCodeName      db "Code Name            : ", 0
    szStepping      db "Stepping             : ", 0
    szType          db "Processor Type       : ", 0
    szMaxBasic      db "Max Basic Leaf       : ", 0
    szMaxExt        db "Max Extended Leaf    : ", 0
    szBrandIdx      db "Brand Index          : ", 0
    szClflushSize   db "CLFLUSH Line Size    : ", 0
    szLogicalProcs  db "Logical CPUs/Package : ", 0
    szApicId        db "Initial APIC ID      : ", 0
    szHypervisor    db "Hypervisor           : ", 0
    szLongMode      db "Long Mode (LM)       : ", 0
    szPhysBits      db "Physical Addr Bits   : ", 0
    szLinBits       db "Linear Addr Bits     : ", 0
    szTscFreq       db "TSC Frequency        : ", 0

    ; Basic info details
    szFamDetail     db "  (base ", 0
    szCommaExt      db ", ext ", 0
    szHexDetail     db "  (0x", 0
    szHyperYes      db "detected (running under virtualization)", 0
    szHyperNo       db "not detected", 0

    szTypeOEM       db "Original OEM", 0
    szTypeOD        db "Intel OverDrive", 0
    szTypeDual      db "Dual Processor", 0
    szTypeReserved  db "Reserved", 0

; ---------------------------- Report: section titles ----------------------
    szSec1EDX       db 13, 10, "[CPUID 0x01 EDX features]", 13, 10, 0
    szSec1ECX       db 13, 10, "[CPUID 0x01 ECX features]", 13, 10, 0
    szSec7EBX       db 13, 10, "[CPUID 0x07:0 EBX features]", 13, 10, 0
    szSec7ECX       db 13, 10, "[CPUID 0x07:0 ECX features]", 13, 10, 0
    szSec7EDX       db 13, 10, "[CPUID 0x07:0 EDX features]", 13, 10, 0
    szSec7S1        db 13, 10, "[CPUID 0x07:1 features]", 13, 10, 0
    szSec6EAX       db 13, 10, "[CPUID 0x06 EAX thermal & power management]", 13, 10, 0
    szSec6ECX       db 13, 10, "[CPUID 0x06 ECX thermal & power management]", 13, 10, 0
    szSecCache      db 13, 10, "[CPUID 0x04 deterministic cache parameters]", 13, 10, 0
    szSecXsave      db 13, 10, "[CPUID 0x0D XSAVE area]", 13, 10, 0
    szSecE1ECX      db 13, 10, "[CPUID 0x80000001 ECX features]", 13, 10, 0
    szSecE1EDX      db 13, 10, "[CPUID 0x80000001 EDX features]", 13, 10, 0
    szSecAmdCache   db 13, 10, "[CPUID 0x80000005 / 0x80000006 cache descriptors]", 13, 10, 0
    szSecAVX        db 13, 10, "[AVX / AVX-512 availability]", 13, 10, 0
    szSecAMX        db 13, 10, "[AMX information (CPUID 0x1D / 0x1E)]", 13, 10, 0

; ---------------------------- Report: subleaf 1 flags ---------------------
    szS1Flags       db "EAX flags: ", 0
    szS1FlagsEDX    db "EDX flags: ", 0

; ---------------------------- Report: cache ------------------------------
    szCacheItem     db "Cache ", 0
    szCacheLevel    db " level=", 0
    szCacheType     db " type=", 0
    szCacheSize     db " size=", 0
    szCacheDetail   db "      line size=", 0
    szCacheWays     db " ways=", 0
    szCacheSets     db " sets=", 0
    szCachePart     db " partitions=", 0
    szCacheShared   db " shared logical CPUs=", 0
    szCacheCores    db " cores per package=", 0
    szSelfInit      db " self-initializing", 0
    szFullyAssoc    db " fully associative", 0
    szCacheFlags    db "      EDX flags: ", 0
    szCacheData     db "Data", 0
    szCacheInst     db "Instruction", 0
    szCacheUnified  db "Unified", 0
    szCacheNone     db "No cache information returned (EAX[4:0] = 0)", 0

; ---------------------------- Report: XSAVE ------------------------------
    szXsaveXcr0     db "XCR0 Support Bits    : ", 0
    szXsaveEnabled  db "Enabled Area Size    : ", 0
    szXsaveMax      db "Max Area Size        : ", 0
    szXsaveFeats    db "XSAVE Features       : ", 0
    szXcompPrefix   db "Component ", 0
    szXcompName     db " (", 0
    szXcompSize     db ") size=", 0
    szXcompOffset   db " offset=", 0
    szXsaveNone     db "This CPU provides no XSAVE component information", 0

; ---------------------------- Report: AMD cache --------------------------
    szAmdL1D        db "L1 Data Cache        : ", 0
    szAmdL1I        db "L1 Instruction Cache : ", 0
    szAmdL2         db "L2 Cache             : ", 0
    szAmdL3         db "L3 Cache             : ", 0
    szAmdCacheNone  db "This CPU provides none of these cache descriptors (use leaf 0x00000004 on Intel)", 0

; ---------------------------- Report: AVX availability -------------------
    szOsxsave       db "OSXSAVE              : ", 0
    szXcr0          db "XCR0                 : ", 0
    szXmmState      db "XMM State Enabled    : ", 0
    szYmmState      db "YMM State Enabled    : ", 0
    szZmmState      db "ZMM State Enabled    : ", 0
    szAvxUsable     db "AVX Usable           : ", 0
    szAvx2Usable    db "AVX2 Usable          : ", 0
    szAvx512Usable  db "AVX-512 Usable       : ", 0
    szAvxHint       db "  Note: the OS did not enable OSXSAVE/XCR0, so AVX and newer instruction sets are unavailable.", 13, 10, 0

; ---------------------------- Report: AMX ---------------------------------
    szAmxMaxPalette db "0x1D Max Subleaf     : ", 0
    szAmxTmulFlags  db "0x1E EAX Support     : ", 0
    szAmxNone       db "This CPU does not support AMX (max basic leaf < 0x1D)", 13, 10, 0

; ---------------------------- Report: topology -----------------------------
    szSecTopo       db 13, 10, "[Topology (CPUID 0x1F / 0x0B)]", 13, 10, 0
    szTopoLeaf      db "Topology Leaf        : ", 0
    szTopoApicId    db "x2APIC ID            : ", 0
    szTopoThreads   db "Threads/Package      : ", 0
    szTopoCores     db "Cores/Package        : ", 0
    szTopoDies      db "Dies/Package         : ", 0
    szTopoLevels    db "Level detail:", 13, 10, 0
    szTopoLevel     db "  Level ", 0
    szTopoType      db " type=", 0
    szTopoShift     db " shift=", 0
    szTopoCount     db " count=", 0
    szTopoNone      db "No 0x1F / 0x0B topology leaf; falling back to the 0x01 EBX fields", 13, 10, 0
    szTopoTypeSmt   db "SMT(thread)", 0
    szTopoTypeCore  db "Core", 0
    szTopoTypeModule db "Module", 0
    szTopoTypeTile  db "Tile", 0
    szTopoTypeDie   db "Die", 0
    szTopoTypeOther db "Other", 0

; ---------------------------- Report: vendor-specific ----------------------
    szSecVendorInfo db 13, 10, "[Vendor-specific Extension Info]", 13, 10, 0
    szVendorClass   db "Vendor Class         : ", 0
    szVendorNone    db "Unknown vendor ID; vendor-specific leaves are skipped", 13, 10, 0
    szAmdCoreCount  db "0x80000008 Cores     : ", 0
    szAmdApicIdBits db "0x80000008 APIC Bits : ", 0
    szAmdApicIdAuto db "  (unspecified, derived from core count)", 0

; ---------------------------- Report: multi-CPU consistency ----------------
    szSecScan       db 13, 10, "[Logical CPU Consistency]", 13, 10, 0
    szScanGroups    db "Processor Groups     : ", 0
    szScanCpus      db "System Logical CPUs  : ", 0
    szScanScanned   db "Compared CPUs        : ", 0
    szScanPartial   db "Skipped CPUs         : some logical CPUs are outside this process affinity", 13, 10, 0
    szScanScopeNote db "Table Scope          : summaries of all logical CPUs; detailed data covers the marked row only", 13, 10, 0
    szScanSrcMark   db "  <= detailed report source", 0
    szScanHeader    db "   CPU Group:ID     APIC Family Model Step Cores/Thrd Vendor", 13, 10, 0
    szScanNone      db "No logical CPU could be enumerated (processor group query failed)", 13, 10, 0
    szScanConsistent db "Consistency          : all logical CPUs share the same vendor, signature and feature bits", 13, 10, 0
    szScanInconsistent db "Consistency          : logical CPU differences detected (marked with * at line end)", 13, 10, 0
    szScanDiffTags  db "Difference           : ", 0
    szDiffVendor    db "vendor ", 0
    szDiffSig       db "signature ", 0
    szDiffMaxLeaf   db "max-leaf ", 0
    szDiffLeaf1     db "0x01-features ", 0
    szDiffLeaf7     db "0x07-features ", 0
    szDiffExt       db "ext-features ", 0

; ---------------------------- Microarchitecture code names ---------------
    STR szCnBulldozer,  "AMD Bulldozer / Piledriver / Steamroller / Excavator series"
