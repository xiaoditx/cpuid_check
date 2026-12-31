; ===========================================================================
; src/include/i18n/zh.inc - 中文界面文本（.data）
; 符号统一加 _zh 后缀；中/英/日三套语言包同时编入同一个可执行文件，运行时由 langBase 选择
; 中文按 2 列宽度计算，标签统一补齐到第 22 列，冒号前后留空格
; ===========================================================================
section .data

; ---------------------------- 通用文本 -----------------------------------
    szTitle_zh       db 13, 10, 13, 10, "本机 CPU 功能支持", 13, 10, 13, 10, 0
    szNone_zh        db "(无)", 0
    szUnknown_zh     db "未知", 0
    szYes_zh         db "是", 0
    szNo_zh          db "否", 0
    szSupported_zh   db "支持", 0
    szUnsupported_zh db "不支持", 0
    szBytesUnit_zh   db " 字节", 0
    szBitsUnit_zh    db " 位", 0
    szWays_zh        db " 路, 行 ", 0
    szTscNote_zh     db "  (RDTSC + QPC 粗测)", 0

; ---------------------------- 命令行参数 -----------------------------------
    ; --help
    szHelpTitle_zh     db 13, 10, 13, 10, "cpuid_check ", APP_VERSION, " - 本机 CPU 功能支持查询", 13, 10, 13, 10, 0
    szHelpUsage_zh     db "用法: cpuid_check [选项]", 13, 10, 13, 10, 0
    szHelpRaw_zh       db "  -r, --raw           直接输出原始 CPUID 寄存器，不做解析", 13, 10, 0
    szHelpCpu_zh       db "  --cpu <index>       只解析指定逻辑处理器的 CPUID（0-63，默认 0）", 13, 10, 0
    szHelpOneCpu_zh    db "  --one-cpu           多路系统中只解析单个处理器（等价于 --cpu 0）", 13, 10, 0
    szHelpScan_zh      db "  --scan              枚举全部逻辑处理器，输出签名与特性一致性对比", 13, 10, 0
    szHelpVersion_zh   db "  --version           显示版本信息", 13, 10, 0
    szHelpHelp_zh      db "  -h, --help          显示本帮助", 13, 10, 13, 10, 0
    szHelpNote1_zh     db "说明:", 13, 10, 0
    szHelpNote2_zh     db "  * 启动时把当前线程绑定到目标逻辑处理器，多次运行结果一致。", 13, 10, 0
    szHelpNote3_zh     db "  * 不带 --raw 时输出解析后的可读报告。", 13, 10, 13, 10, 0

    ; 错误信息（输出到 stderr）
    szErrUnknown_zh    db "错误: 无法识别的参数: ", 0
    szErrMissing_zh    db "错误: 选项缺少参数: ", 0
    szErrNumber_zh     db "错误: 参数不是合法的数值: ", 0
    szErrCpuRange_zh   db "错误: --cpu 超出范围（0-63）", 0
    szErrCpuUnavail_zh db "错误: 指定的处理器不在当前进程可用集合中", 0

    ; --raw 输出
    szRawTitle_zh      db "[原始 CPUID 转储]", 13, 10, 0
    szRawScope_zh      db "数据覆盖             : 仅 1 个逻辑处理器（--cpu 指定，--scan 整机对比）", 13, 10, 13, 10, 0

    ; 采样范围（多路系统绑定结果）
    szSecScope_zh      db "[采样范围]", 13, 10, 0
    szCpuBound_zh      db "采样 CPU             : ", 0
    szScopeCover_zh    db "数据覆盖             : 1 / ", 0
    szScopeCoverTail_zh db " 个逻辑处理器（其余仅做摘要对比，见末尾 [多逻辑处理器一致性]）", 13, 10, 13, 10, 0

; ---------------------------- 报告：基础信息 -------------------------------
    szSecBasic_zh      db "[基础信息]", 13, 10, 0
    szVendor_zh        db "厂商 (Vendor)        : ", 0
    szBrand_zh         db "品牌 (Brand)         : ", 0
    szFamily_zh        db "系列 (Family)        : ", 0
    szModel_zh         db "型号 (Model)         : ", 0
    szCodeName_zh      db "微架构 (Code Name)   : ", 0
    szStepping_zh      db "步进 (Stepping)      : ", 0
    szType_zh          db "处理器类型 (Type)    : ", 0
    szMaxBasic_zh      db "最大基础功能号       : ", 0
    szMaxExt_zh        db "最大扩展功能号       : ", 0
    szBrandIdx_zh      db "品牌索引 (Brand)     : ", 0
    szClflushSize_zh   db "CLFLUSH 行大小       : ", 0
    szLogicalProcs_zh  db "封装逻辑处理器       : ", 0
    szApicId_zh        db "初始 APIC ID         : ", 0
    szHypervisor_zh    db "虚拟化监控器         : ", 0
    szLongMode_zh      db "长模式 (LM)          : ", 0
    szPhysBits_zh      db "物理地址位数         : ", 0
    szLinBits_zh       db "线性地址位数         : ", 0
    szTscFreq_zh       db "TSC 频率估算         : ", 0

    ; 基础信息细节
    szFamDetail_zh     db "  (基础 ", 0
    szCommaExt_zh      db ", 扩展 ", 0
    szHexDetail_zh     db "  (0x", 0
    szHyperYes_zh      db "检测到（运行于虚拟化环境）", 0
    szHyperNo_zh       db "未检测到", 0

    szTypeOEM_zh       db "Original OEM", 0
    szTypeOD_zh        db "Intel OverDrive", 0
    szTypeDual_zh      db "Dual Processor", 0
    szTypeReserved_zh  db "保留", 0

; ---------------------------- 报告：各节标题 -------------------------------
    szSec1EDX_zh       db 13, 10, "[CPUID 0x01 EDX 特性]", 13, 10, 0
    szSec1ECX_zh       db 13, 10, "[CPUID 0x01 ECX 特性]", 13, 10, 0
    szSec7EBX_zh       db 13, 10, "[CPUID 0x07:0 EBX 特性]", 13, 10, 0
    szSec7ECX_zh       db 13, 10, "[CPUID 0x07:0 ECX 特性]", 13, 10, 0
    szSec7EDX_zh       db 13, 10, "[CPUID 0x07:0 EDX 特性]", 13, 10, 0
    szSec7S1_zh        db 13, 10, "[CPUID 0x07:1 特性]", 13, 10, 0
    szSec6EAX_zh       db 13, 10, "[CPUID 0x06 EAX 热与电源管理]", 13, 10, 0
    szSec6ECX_zh       db 13, 10, "[CPUID 0x06 ECX 热与电源管理]", 13, 10, 0
    szSecCache_zh      db 13, 10, "[CPUID 0x04 确定性缓存参数]", 13, 10, 0
    szSecXsave_zh      db 13, 10, "[CPUID 0x0D XSAVE 区域]", 13, 10, 0
    szSecE1ECX_zh      db 13, 10, "[CPUID 0x80000001 ECX 特性]", 13, 10, 0
    szSecE1EDX_zh      db 13, 10, "[CPUID 0x80000001 EDX 特性]", 13, 10, 0
    szSecAmdCache_zh   db 13, 10, "[CPUID 0x80000005 / 0x80000006 缓存描述符]", 13, 10, 0
    szSecAVX_zh        db 13, 10, "[AVX / AVX-512 可用性]", 13, 10, 0
    szSecAMX_zh        db 13, 10, "[AMX 信息 (CPUID 0x1D / 0x1E)]", 13, 10, 0

; ---------------------------- 报告：子叶 1 标志 -----------------------------
    szS1Flags_zh       db "EAX 标志: ", 0
    szS1FlagsEDX_zh    db "EDX 标志: ", 0

; ---------------------------- 报告：缓存 ----------------------------------
    szCacheItem_zh     db "缓存 ", 0
    szCacheLevel_zh    db " 级别=", 0
    szCacheType_zh     db " 类型=", 0
    szCacheSize_zh     db " 容量=", 0
    szCacheDetail_zh   db "      行大小=", 0
    szCacheWays_zh     db " 相联度=", 0
    szCacheSets_zh     db " 组数=", 0
    szCachePart_zh     db " 分区=", 0
    szCacheShared_zh   db " 共享逻辑处理器=", 0
    szCacheCores_zh    db " 封装内核心=", 0
    szSelfInit_zh      db " 自初始化", 0
    szFullyAssoc_zh    db " 全相联", 0
    szCacheFlags_zh    db "      EDX 标志: ", 0
    szCacheData_zh     db "数据", 0
    szCacheInst_zh     db "指令", 0
    szCacheUnified_zh  db "统一", 0
    szCacheNone_zh     db "未返回缓存信息（EAX[4:0] = 0）", 0

; ---------------------------- 报告：XSAVE ---------------------------------
    szXsaveXcr0_zh     db "XCR0 支持位          : ", 0
    szXsaveEnabled_zh  db "已启用区域大小       : ", 0
    szXsaveMax_zh      db "最大区域大小         : ", 0
    szXsaveFeats_zh    db "XSAVE 特性           : ", 0
    szXcompPrefix_zh   db "组件 ", 0
    szXcompName_zh     db " (", 0
    szXcompSize_zh     db ") 大小=", 0
    szXcompOffset_zh   db " 偏移=", 0
    szXsaveNone_zh     db "该 CPU 不提供 XSAVE 组件信息", 0

; ---------------------------- 报告：AMD 缓存 -------------------------------
    szAmdL1D_zh        db "L1 数据缓存          : ", 0
    szAmdL1I_zh        db "L1 指令缓存          : ", 0
    szAmdL2_zh         db "L2 缓存              : ", 0
    szAmdL3_zh         db "L3 缓存              : ", 0
    szAmdCacheNone_zh  db "该 CPU 未提供这些缓存描述符（Intel 平台请以 0x00000004 为准）", 0

; ---------------------------- 报告：AVX 可用性 -----------------------------
    szOsxsave_zh       db "OSXSAVE              : ", 0
    szXcr0_zh          db "XCR0                 : ", 0
    szXmmState_zh      db "XMM 状态已启用       : ", 0
    szYmmState_zh      db "YMM 状态已启用       : ", 0
    szZmmState_zh      db "ZMM 状态已启用       : ", 0
    szAvxUsable_zh     db "AVX 实际可用         : ", 0
    szAvx2Usable_zh    db "AVX2 实际可用        : ", 0
    szAvx512Usable_zh  db "AVX-512 实际可用     : ", 0
    szAvxHint_zh       db "  说明: OS 未启用 OSXSAVE/XCR0，AVX 及更高指令集不可用。", 13, 10, 0

; ---------------------------- 报告：AMX -----------------------------------
    szAmxMaxPalette_zh db "0x1D 最高子叶        : ", 0
    szAmxTmulFlags_zh  db "0x1E EAX 支持        : ", 0
    szAmxNone_zh       db "本机 CPU 不支持 AMX（最高基础功能号 < 0x1D）", 13, 10, 0

; ---------------------------- 报告：拓扑结构 -------------------------------
    szSecTopo_zh       db 13, 10, "[拓扑结构 (CPUID 0x1F / 0x0B)]", 13, 10, 0
    szTopoLeaf_zh      db "拓扑叶               : ", 0
    szTopoApicId_zh    db "x2APIC ID            : ", 0
    szTopoThreads_zh   db "线程 / 封装          : ", 0
    szTopoCores_zh     db "核心 / 封装          : ", 0
    szTopoDies_zh      db "晶粒 / 封装          : ", 0
    szTopoLevels_zh    db "层级明细:", 13, 10, 0
    szTopoLevel_zh     db "  层级 ", 0
    szTopoType_zh      db " 类型=", 0
    szTopoShift_zh     db " 位偏移=", 0
    szTopoCount_zh     db " 数量=", 0
    szTopoNone_zh      db "本机未提供 0x1F / 0x0B 拓扑叶，已回退到 0x01 EBX 字段", 13, 10, 0
    szTopoTypeSmt_zh   db "SMT(线程)", 0
    szTopoTypeCore_zh  db "核心", 0
    szTopoTypeModule_zh db "模块", 0
    szTopoTypeTile_zh  db "瓦片", 0
    szTopoTypeDie_zh   db "晶粒", 0
    szTopoTypeOther_zh db "其他", 0

; ---------------------------- 报告：厂商相关扩展信息 -----------------------
    szSecVendorInfo_zh db 13, 10, "[厂商相关扩展信息]", 13, 10, 0
    szVendorClass_zh   db "厂商类别             : ", 0
    szVendorNone_zh    db "未识别的厂商 ID，跳过厂商专属叶解析", 13, 10, 0
    szAmdCoreCount_zh  db "0x80000008 核心数    : ", 0
    szAmdApicIdBits_zh db "0x80000008 APIC 位宽 : ", 0
    szAmdApicIdAuto_zh db "  (未指定，按核心数推导)", 0

; ---------------------------- 报告：多逻辑处理器一致性 ---------------------
    szSecScan_zh       db 13, 10, "[多逻辑处理器一致性]", 13, 10, 0
    szScanGroups_zh    db "处理器组数           : ", 0
    szScanCpus_zh      db "系统逻辑处理器数     : ", 0
    szScanScanned_zh   db "参与对比处理器数     : ", 0
    szScanPartial_zh   db "未纳入对比           : 部分逻辑处理器不在本进程亲和性内", 13, 10, 0
    szScanScopeNote_zh db "上表范围             : 全部逻辑处理器的摘要对比，详细数据仅来自标记行", 13, 10, 0
    szScanSrcMark_zh   db "  <= 详细数据来源", 0
    szScanHeader_zh    db "   CPU  组:号     APIC Family Model Step 核心/线程 厂商", 13, 10, 0
    szScanNone_zh      db "未能枚举到任何逻辑处理器（处理器组查询失败）", 13, 10, 0
    szScanConsistent_zh db "一致性               : 全部逻辑处理器的厂商、签名与特性位一致", 13, 10, 0
    szScanInconsistent_zh db "一致性               : 检测到逻辑处理器差异（行尾 * 标记）", 13, 10, 0
    szScanDiffTags_zh  db "差异类别             : ", 0
    szDiffVendor_zh    db "厂商 ", 0
    szDiffSig_zh       db "签名 ", 0
    szDiffMaxLeaf_zh   db "功能号 ", 0
    szDiffLeaf1_zh     db "0x01特性 ", 0
    szDiffLeaf7_zh     db "0x07特性 ", 0
    szDiffExt_zh       db "扩展特性 ", 0

; ---------------------------- 微架构码名（带语言后缀） ---------------------

; ---------------------------- 语言设置相关 ---------------------------------
    szHelpLang_zh: db "  --lang <code>       本次运行使用指定语言（zh / en / ja / auto）", 13, 10, 0
    szHelpSetLang_zh: db "  --set-lang <code>   保存语言偏好（写入注册表，auto = 跟随系统）", 13, 10, 0
    szHelpResetLang_zh: db "  --reset-lang        清除已保存的语言偏好，恢复跟随系统", 13, 10, 0
    szLangSet_zh: db "已保存语言偏好: ", 0
    szLangReset_zh: db "已清除语言偏好，恢复跟随系统语言", 13, 10, 0
    szLangAuto_zh: db "跟随系统", 0
    szErrLang_zh: db "错误: 不支持的语言代码（可用 zh / en / ja / auto）: ", 0
    szErrRegWrite_zh: db "错误: 无法把语言偏好写入注册表", 0

; ---------------------------- 版本信息 -------------------------------------
    szVerTitle_zh     db 13, 10, 13, 10, "CPUID Check 版本 ", APP_VERSION, " (", APP_HASH, " ", APP_DATE, ")", 13, 10, 0
    szVerLicense_zh   db "许可证               : ", APP_LICENSE, 13, 10, 0
    szVerBuilder_zh   db "构建者               : ", APP_BUILDER, 13, 10, 0
    szVerDate_zh      db "构建时间             : ", APP_STAMP, 13, 10, 0
    szVerToolchain_zh db "工具链               : ", APP_TOOLCHAIN, 13, 10, 0
    szVerPlatform_zh  db "平台                 : ", APP_PLATFORM, 13, 10, 13, 10, 0
