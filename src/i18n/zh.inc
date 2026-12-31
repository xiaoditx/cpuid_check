; ===========================================================================
; src/i18n/zh.inc - 中文界面文本（.data，默认语言）
; 中文按 2 列宽度计算，标签统一补齐到第 22 列，冒号前后留空格
; ===========================================================================
section .data

; ---------------------------- 通用文本 -----------------------------------
    szTitle       db 13, 10, 13, 10, "本机 CPU 功能支持", 13, 10, 13, 10, 0
    szNone        db "(无)", 0
    szUnknown     db "未知", 0
    szYes         db "是", 0
    szNo          db "否", 0
    szSupported   db "支持", 0
    szUnsupported db "不支持", 0
    szBytesUnit   db " 字节", 0
    szBitsUnit    db " 位", 0
    szWays        db " 路, 行 ", 0
    szTscNote     db "  (RDTSC + QPC 粗测)", 0

; ---------------------------- 命令行参数 -----------------------------------
    ; --help
    szHelpTitle     db 13, 10, 13, 10, "cpuid_check 1.0.0 - 本机 CPU 功能支持查询", 13, 10, 13, 10, 0
    szHelpUsage     db "用法: cpuid_check [选项]", 13, 10, 13, 10, 0
    szHelpRaw       db "  -r, --raw           直接输出原始 CPUID 寄存器，不做解析", 13, 10, 0
    szHelpCpu       db "      --cpu <index>   只解析指定逻辑处理器的 CPUID（0-63，默认 0）", 13, 10, 0
    szHelpOneCpu    db "      --one-cpu       多路系统中只解析单个处理器（等价于 --cpu 0）", 13, 10, 0
    szHelpScan      db "      --scan          枚举全部逻辑处理器，输出签名与特性一致性对比", 13, 10, 0
    szHelpVersion   db "      --version       显示版本信息", 13, 10, 0
    szHelpHelp      db "  -h, --help          显示本帮助", 13, 10, 13, 10, 0
    szHelpNote1     db "说明:", 13, 10, 0
    szHelpNote2     db "  * 启动时把当前线程绑定到目标逻辑处理器，多次运行结果一致。", 13, 10, 0
    szHelpNote3     db "  * 不带 --raw 时输出解析后的可读报告。", 13, 10, 13, 10, 0

    ; 错误信息（输出到 stderr）
    szErrUnknown    db "错误: 无法识别的参数: ", 0
    szErrMissing    db "错误: 选项缺少参数: ", 0
    szErrNumber     db "错误: 参数不是合法的数值: ", 0
    szErrCpuRange   db "错误: --cpu 超出范围（0-63）", 0
    szErrCpuUnavail db "错误: 指定的处理器不在当前进程可用集合中", 0

    ; --raw 输出
    szRawTitle      db "[原始 CPUID 转储]", 13, 10, 0
    szRawScope      db "数据覆盖             : 仅 1 个逻辑处理器（--cpu 指定，--scan 整机对比）", 13, 10, 13, 10, 0

    ; 采样范围（多路系统绑定结果）
    szSecScope      db "[采样范围]", 13, 10, 0
    szCpuBound      db "采样 CPU             : ", 0
    szScopeCover    db "数据覆盖             : 1 / ", 0
    szScopeCoverTail db " 个逻辑处理器（其余仅做摘要对比，见末尾 [多逻辑处理器一致性]）", 13, 10, 13, 10, 0

; ---------------------------- 报告：基础信息 -------------------------------
    szSecBasic      db "[基础信息]", 13, 10, 0
    szVendor        db "厂商 (Vendor)        : ", 0
    szBrand         db "品牌 (Brand)         : ", 0
    szFamily        db "系列 (Family)        : ", 0
    szModel         db "型号 (Model)         : ", 0
    szCodeName      db "微架构 (Code Name)   : ", 0
    szStepping      db "步进 (Stepping)      : ", 0
    szType          db "处理器类型 (Type)    : ", 0
    szMaxBasic      db "最大基础功能号       : ", 0
    szMaxExt        db "最大扩展功能号       : ", 0
    szBrandIdx      db "品牌索引 (Brand)     : ", 0
    szClflushSize   db "CLFLUSH 行大小       : ", 0
    szLogicalProcs  db "封装逻辑处理器       : ", 0
    szApicId        db "初始 APIC ID         : ", 0
    szHypervisor    db "虚拟化监控器         : ", 0
    szLongMode      db "长模式 (LM)          : ", 0
    szPhysBits      db "物理地址位数         : ", 0
    szLinBits       db "线性地址位数         : ", 0
    szTscFreq       db "TSC 频率估算         : ", 0

    ; 基础信息细节
    szFamDetail     db "  (基础 ", 0
    szCommaExt      db ", 扩展 ", 0
    szHexDetail     db "  (0x", 0
    szHyperYes      db "检测到（运行于虚拟化环境）", 0
    szHyperNo       db "未检测到", 0

    szTypeOEM       db "Original OEM", 0
    szTypeOD        db "Intel OverDrive", 0
    szTypeDual      db "Dual Processor", 0
    szTypeReserved  db "保留", 0

; ---------------------------- 报告：各节标题 -------------------------------
    szSec1EDX       db 13, 10, "[CPUID 0x01 EDX 特性]", 13, 10, 0
    szSec1ECX       db 13, 10, "[CPUID 0x01 ECX 特性]", 13, 10, 0
    szSec7EBX       db 13, 10, "[CPUID 0x07:0 EBX 特性]", 13, 10, 0
    szSec7ECX       db 13, 10, "[CPUID 0x07:0 ECX 特性]", 13, 10, 0
    szSec7EDX       db 13, 10, "[CPUID 0x07:0 EDX 特性]", 13, 10, 0
    szSec7S1        db 13, 10, "[CPUID 0x07:1 特性]", 13, 10, 0
    szSec6EAX       db 13, 10, "[CPUID 0x06 EAX 热与电源管理]", 13, 10, 0
    szSec6ECX       db 13, 10, "[CPUID 0x06 ECX 热与电源管理]", 13, 10, 0
    szSecCache      db 13, 10, "[CPUID 0x04 确定性缓存参数]", 13, 10, 0
    szSecXsave      db 13, 10, "[CPUID 0x0D XSAVE 区域]", 13, 10, 0
    szSecE1ECX      db 13, 10, "[CPUID 0x80000001 ECX 特性]", 13, 10, 0
    szSecE1EDX      db 13, 10, "[CPUID 0x80000001 EDX 特性]", 13, 10, 0
    szSecAmdCache   db 13, 10, "[CPUID 0x80000005 / 0x80000006 缓存描述符]", 13, 10, 0
    szSecAVX        db 13, 10, "[AVX / AVX-512 可用性]", 13, 10, 0
    szSecAMX        db 13, 10, "[AMX 信息 (CPUID 0x1D / 0x1E)]", 13, 10, 0

; ---------------------------- 报告：子叶 1 标志 -----------------------------
    szS1Flags       db "EAX 标志: ", 0
    szS1FlagsEDX    db "EDX 标志: ", 0

; ---------------------------- 报告：缓存 ----------------------------------
    szCacheItem     db "缓存 ", 0
    szCacheLevel    db " 级别=", 0
    szCacheType     db " 类型=", 0
    szCacheSize     db " 容量=", 0
    szCacheDetail   db "      行大小=", 0
    szCacheWays     db " 相联度=", 0
    szCacheSets     db " 组数=", 0
    szCachePart     db " 分区=", 0
    szCacheShared   db " 共享逻辑处理器=", 0
    szCacheCores    db " 封装内核心=", 0
    szSelfInit      db " 自初始化", 0
    szFullyAssoc    db " 全相联", 0
    szCacheFlags    db "      EDX 标志: ", 0
    szCacheData     db "数据", 0
    szCacheInst     db "指令", 0
    szCacheUnified  db "统一", 0
    szCacheNone     db "未返回缓存信息（EAX[4:0] = 0）", 0

; ---------------------------- 报告：XSAVE ---------------------------------
    szXsaveXcr0     db "XCR0 支持位          : ", 0
    szXsaveEnabled  db "已启用区域大小       : ", 0
    szXsaveMax      db "最大区域大小         : ", 0
    szXsaveFeats    db "XSAVE 特性           : ", 0
    szXcompPrefix   db "组件 ", 0
    szXcompName     db " (", 0
    szXcompSize     db ") 大小=", 0
    szXcompOffset   db " 偏移=", 0
    szXsaveNone     db "该 CPU 不提供 XSAVE 组件信息", 0

; ---------------------------- 报告：AMD 缓存 -------------------------------
    szAmdL1D        db "L1 数据缓存          : ", 0
    szAmdL1I        db "L1 指令缓存          : ", 0
    szAmdL2         db "L2 缓存              : ", 0
    szAmdL3         db "L3 缓存              : ", 0
    szAmdCacheNone  db "该 CPU 未提供这些缓存描述符（Intel 平台请以 0x00000004 为准）", 0

; ---------------------------- 报告：AVX 可用性 -----------------------------
    szOsxsave       db "OSXSAVE              : ", 0
    szXcr0          db "XCR0                 : ", 0
    szXmmState      db "XMM 状态已启用       : ", 0
    szYmmState      db "YMM 状态已启用       : ", 0
    szZmmState      db "ZMM 状态已启用       : ", 0
    szAvxUsable     db "AVX 实际可用         : ", 0
    szAvx2Usable    db "AVX2 实际可用        : ", 0
    szAvx512Usable  db "AVX-512 实际可用     : ", 0
    szAvxHint       db "  说明: OS 未启用 OSXSAVE/XCR0，AVX 及更高指令集不可用。", 13, 10, 0

; ---------------------------- 报告：AMX -----------------------------------
    szAmxMaxPalette db "0x1D 最高子叶        : ", 0
    szAmxTmulFlags  db "0x1E EAX 支持        : ", 0
    szAmxNone       db "本机 CPU 不支持 AMX（最高基础功能号 < 0x1D）", 13, 10, 0

; ---------------------------- 报告：拓扑结构 -------------------------------
    szSecTopo       db 13, 10, "[拓扑结构 (CPUID 0x1F / 0x0B)]", 13, 10, 0
    szTopoLeaf      db "拓扑叶               : ", 0
    szTopoApicId    db "x2APIC ID            : ", 0
    szTopoThreads   db "线程 / 封装          : ", 0
    szTopoCores     db "核心 / 封装          : ", 0
    szTopoDies      db "晶粒 / 封装          : ", 0
    szTopoLevels    db "层级明细:", 13, 10, 0
    szTopoLevel     db "  层级 ", 0
    szTopoType      db " 类型=", 0
    szTopoShift     db " 位偏移=", 0
    szTopoCount     db " 数量=", 0
    szTopoNone      db "本机未提供 0x1F / 0x0B 拓扑叶，已回退到 0x01 EBX 字段", 13, 10, 0
    szTopoTypeSmt   db "SMT(线程)", 0
    szTopoTypeCore  db "核心", 0
    szTopoTypeModule db "模块", 0
    szTopoTypeTile  db "瓦片", 0
    szTopoTypeDie   db "晶粒", 0
    szTopoTypeOther db "其他", 0

; ---------------------------- 报告：厂商相关扩展信息 -----------------------
    szSecVendorInfo db 13, 10, "[厂商相关扩展信息]", 13, 10, 0
    szVendorClass   db "厂商类别             : ", 0
    szVendorNone    db "未识别的厂商 ID，跳过厂商专属叶解析", 13, 10, 0
    szAmdCoreCount  db "0x80000008 核心数    : ", 0
    szAmdApicIdBits db "0x80000008 APIC 位宽 : ", 0
    szAmdApicIdAuto db "  (未指定，按核心数推导)", 0

; ---------------------------- 报告：多逻辑处理器一致性 ---------------------
    szSecScan       db 13, 10, "[多逻辑处理器一致性]", 13, 10, 0
    szScanGroups    db "处理器组数           : ", 0
    szScanCpus      db "系统逻辑处理器数     : ", 0
    szScanScanned   db "参与对比处理器数     : ", 0
    szScanPartial   db "未纳入对比           : 部分逻辑处理器不在本进程亲和性内", 13, 10, 0
    szScanScopeNote db "上表范围             : 全部逻辑处理器的摘要对比，详细数据仅来自标记行", 13, 10, 0
    szScanSrcMark   db "  <= 详细数据来源", 0
    szScanHeader    db "   CPU  组:号     APIC Family Model Step 核心/线程 厂商", 13, 10, 0
    szScanNone      db "未能枚举到任何逻辑处理器（处理器组查询失败）", 13, 10, 0
    szScanConsistent db "一致性               : 全部逻辑处理器的厂商、签名与特性位一致", 13, 10, 0
    szScanInconsistent db "一致性               : 检测到逻辑处理器差异（行尾 * 标记）", 13, 10, 0
    szScanDiffTags  db "差异类别             : ", 0
    szDiffVendor    db "厂商 ", 0
    szDiffSig       db "签名 ", 0
    szDiffMaxLeaf   db "功能号 ", 0
    szDiffLeaf1     db "0x01特性 ", 0
    szDiffLeaf7     db "0x07特性 ", 0
    szDiffExt       db "扩展特性 ", 0

; ---------------------------- 微架构码名（带语言后缀） ---------------------
    STR szCnBulldozer,  "AMD Bulldozer/Piledriver/Steamroller/Excavator 系列"
