; ===========================================================================
; src/include/i18n/ja.inc - 日本語の画面テキスト（.data）
; 記号には _ja 接尾辞を付け、3 言語を 1 つの実行ファイルに同梱して実行時に langBase で切り替える
; 全角文字は 2 桁幅で計算し、ラベルは 22 桁目にコロンが来るよう調整
; ===========================================================================
section .data

; ---------------------------- 共通テキスト --------------------------------
    szTitle_ja       db 13, 10, 13, 10, "本機 CPU 機能サポート", 13, 10, 13, 10, 0
    szNone_ja        db "(なし)", 0
    szUnknown_ja     db "不明", 0
    szYes_ja         db "はい", 0
    szNo_ja          db "いいえ", 0
    szSupported_ja   db "対応", 0
    szUnsupported_ja db "非対応", 0
    szBytesUnit_ja   db " バイト", 0
    szBitsUnit_ja    db " ビット", 0
    szWays_ja        db " ウェイ, 行 ", 0
    szTscNote_ja     db "  (RDTSC + QPC による概算)", 0

; ---------------------------- コマンドライン ------------------------------
    ; --help
    szHelpTitle_ja     db 13, 10, 13, 10, "cpuid_check ", APP_VERSION, " - 本機 CPU 機能サポートの照会", 13, 10, 13, 10, 0
    szHelpUsage_ja     db "使い方: cpuid_check [オプション]", 13, 10, 13, 10, 0
    szHelpRaw_ja       db "  -r, --raw           生の CPUID レジスタを解析せずに出力", 13, 10, 0
    szHelpCpu_ja       db "  --cpu <index>       指定した論理 CPU のみ解析（0-63、既定 0）", 13, 10, 0
    szHelpOneCpu_ja    db "  --one-cpu           単一プロセッサのみ解析（--cpu 0 と同じ）", 13, 10, 0
    szHelpScan_ja      db "  --scan              全論理 CPU を列挙し、署名と機能ビットを比較", 13, 10, 0
    szHelpVersion_ja   db "  --version           バージョン情報を表示", 13, 10, 0
    szHelpHelp_ja      db "  -h, --help          このヘルプを表示", 13, 10, 13, 10, 0
    szHelpNote1_ja     db "説明:", 13, 10, 0
    szHelpNote2_ja     db "  * 起動時に対象の論理 CPU へスレッドを固定するため、実行結果は毎回同じになります。", 13, 10, 0
    szHelpNote3_ja     db "  * --raw を指定しない場合は解析済みのレポートを出力します。", 13, 10, 13, 10, 0

    ; エラーメッセージ（stderr へ出力）
    szErrUnknown_ja    db "エラー: 不明な引数: ", 0
    szErrMissing_ja    db "エラー: オプションに引数がありません: ", 0
    szErrNumber_ja     db "エラー: 引数が数値として不正です: ", 0
    szErrCpuRange_ja   db "エラー: --cpu が範囲外です（0-63）", 0
    szErrCpuUnavail_ja db "エラー: 指定したプロセッサは現在のプロセスで使用できません", 0

    ; --raw 出力
    szRawTitle_ja      db "[生の CPUID ダンプ]", 13, 10, 0
    szRawScope_ja      db "データ範囲           : 論理 CPU 1 個のみ（--cpu で指定、--scan でマシン全体を比較）", 13, 10, 13, 10, 0

    ; サンプリング範囲
    szSecScope_ja      db "[サンプリング範囲]", 13, 10, 0
    szCpuBound_ja      db "サンプリング CPU     : ", 0
    szScopeCover_ja    db "データ範囲           : 1 / ", 0
    szScopeCoverTail_ja db " 個の論理 CPU（残りは要約比較のみ／末尾の [論理 CPU の一致性] を参照）", 13, 10, 13, 10, 0

; ---------------------------- レポート: 基本情報 --------------------------
    szSecBasic_ja      db "[基本情報]", 13, 10, 0
    szVendor_ja        db "ベンダー (Vendor)    : ", 0
    szBrand_ja         db "ブランド (Brand)     : ", 0
    szFamily_ja        db "ファミリ (Family)    : ", 0
    szModel_ja         db "モデル (Model)       : ", 0
    szCodeName_ja      db "コード名             : ", 0
    szStepping_ja      db "ステッピング         : ", 0
    szType_ja          db "プロセッサ種別       : ", 0
    szMaxBasic_ja      db "最大基本リーフ       : ", 0
    szMaxExt_ja        db "最大拡張リーフ       : ", 0
    szBrandIdx_ja      db "ブランドインデックス : ", 0
    szClflushSize_ja   db "CLFLUSH 行サイズ     : ", 0
    szLogicalProcs_ja  db "パッケージ内論理 CPU : ", 0
    szApicId_ja        db "初期 APIC ID         : ", 0
    szHypervisor_ja    db "ハイパーバイザ       : ", 0
    szLongMode_ja      db "ロングモード (LM)    : ", 0
    szPhysBits_ja      db "物理アドレス幅       : ", 0
    szLinBits_ja       db "線形アドレス幅       : ", 0
    szTscFreq_ja       db "TSC 周波数           : ", 0

    ; 基本情報の補足
    szFamDetail_ja     db "  (基本 ", 0
    szCommaExt_ja      db ", 拡張 ", 0
    szHexDetail_ja     db "  (0x", 0
    szHyperYes_ja      db "検出（仮想化環境で実行中）", 0
    szHyperNo_ja       db "未検出", 0

    szTypeOEM_ja       db "Original OEM", 0
    szTypeOD_ja        db "Intel OverDrive", 0
    szTypeDual_ja      db "Dual Processor", 0
    szTypeReserved_ja  db "予約", 0

; ---------------------------- レポート: 各節タイトル ----------------------
    szSec1EDX_ja       db 13, 10, "[CPUID 0x01 EDX 機能]", 13, 10, 0
    szSec1ECX_ja       db 13, 10, "[CPUID 0x01 ECX 機能]", 13, 10, 0
    szSec7EBX_ja       db 13, 10, "[CPUID 0x07:0 EBX 機能]", 13, 10, 0
    szSec7ECX_ja       db 13, 10, "[CPUID 0x07:0 ECX 機能]", 13, 10, 0
    szSec7EDX_ja       db 13, 10, "[CPUID 0x07:0 EDX 機能]", 13, 10, 0
    szSec7S1_ja        db 13, 10, "[CPUID 0x07:1 機能]", 13, 10, 0
    szSec6EAX_ja       db 13, 10, "[CPUID 0x06 EAX 温度・電力管理]", 13, 10, 0
    szSec6ECX_ja       db 13, 10, "[CPUID 0x06 ECX 温度・電力管理]", 13, 10, 0
    szSecCache_ja      db 13, 10, "[CPUID 0x04 決定論的キャッシュ情報]", 13, 10, 0
    szSecXsave_ja      db 13, 10, "[CPUID 0x0D XSAVE 領域]", 13, 10, 0
    szSecE1ECX_ja      db 13, 10, "[CPUID 0x80000001 ECX 機能]", 13, 10, 0
    szSecE1EDX_ja      db 13, 10, "[CPUID 0x80000001 EDX 機能]", 13, 10, 0
    szSecAmdCache_ja   db 13, 10, "[CPUID 0x80000005 / 0x80000006 キャッシュ記述子]", 13, 10, 0
    szSecAVX_ja        db 13, 10, "[AVX / AVX-512 の可用性]", 13, 10, 0
    szSecAMX_ja        db 13, 10, "[AMX 情報 (CPUID 0x1D / 0x1E)]", 13, 10, 0

; ---------------------------- レポート: サブリーフ 1 のフラグ --------------
    szS1Flags_ja       db "EAX フラグ: ", 0
    szS1FlagsEDX_ja    db "EDX フラグ: ", 0

; ---------------------------- レポート: キャッシュ ------------------------
    szCacheItem_ja     db "キャッシュ ", 0
    szCacheLevel_ja    db " レベル=", 0
    szCacheType_ja     db " 種別=", 0
    szCacheSize_ja     db " 容量=", 0
    szCacheDetail_ja   db "      行サイズ=", 0
    szCacheWays_ja     db " ウェイ数=", 0
    szCacheSets_ja     db " セット数=", 0
    szCachePart_ja     db " パーティション数=", 0
    szCacheShared_ja   db " 共有論理 CPU=", 0
    szCacheCores_ja    db " パッケージ内コア=", 0
    szSelfInit_ja      db " 自動初期化", 0
    szFullyAssoc_ja    db " フルアソシアティブ", 0
    szCacheFlags_ja    db "      EDX フラグ: ", 0
    szCacheData_ja     db "データ", 0
    szCacheInst_ja     db "命令", 0
    szCacheUnified_ja  db "統合", 0
    szCacheNone_ja     db "キャッシュ情報が返されませんでした（EAX[4:0] = 0）", 0

; ---------------------------- レポート: XSAVE ----------------------------
    szXsaveXcr0_ja     db "XCR0 対応ビット      : ", 0
    szXsaveEnabled_ja  db "有効領域サイズ       : ", 0
    szXsaveMax_ja      db "最大領域サイズ       : ", 0
    szXsaveFeats_ja    db "XSAVE 機能           : ", 0
    szXcompPrefix_ja   db "コンポーネント ", 0
    szXcompName_ja     db " (", 0
    szXcompSize_ja     db ") サイズ=", 0
    szXcompOffset_ja   db " オフセット=", 0
    szXsaveNone_ja     db "この CPU は XSAVE コンポーネント情報を提供しません", 0

; ---------------------------- レポート: AMD キャッシュ --------------------
    szAmdL1D_ja        db "L1 データキャッシュ  : ", 0
    szAmdL1I_ja        db "L1 命令キャッシュ    : ", 0
    szAmdL2_ja         db "L2 キャッシュ        : ", 0
    szAmdL3_ja         db "L3 キャッシュ        : ", 0
    szAmdCacheNone_ja  db "この CPU はこれらのキャッシュ記述子を提供しません（Intel では 0x00000004 を参照）", 0

; ---------------------------- レポート: AVX の可用性 ----------------------
    szOsxsave_ja       db "OSXSAVE              : ", 0
    szXcr0_ja          db "XCR0                 : ", 0
    szXmmState_ja      db "XMM 状態有効         : ", 0
    szYmmState_ja      db "YMM 状態有効         : ", 0
    szZmmState_ja      db "ZMM 状態有効         : ", 0
    szAvxUsable_ja     db "AVX 使用可能         : ", 0
    szAvx2Usable_ja    db "AVX2 使用可能        : ", 0
    szAvx512Usable_ja  db "AVX-512 使用可能     : ", 0
    szAvxHint_ja       db "  説明: OS が OSXSAVE/XCR0 を有効にしていないため、AVX 以降の命令セットは使用できません。", 13, 10, 0

; ---------------------------- レポート: AMX ------------------------------
    szAmxMaxPalette_ja db "0x1D 最大サブリーフ   : ", 0
    szAmxTmulFlags_ja  db "0x1E EAX 対応        : ", 0
    szAmxNone_ja       db "この CPU は AMX に対応していません（最大基本リーフ < 0x1D）", 13, 10, 0

; ---------------------------- レポート: トポロジ --------------------------
    szSecTopo_ja       db 13, 10, "[トポロジ (CPUID 0x1F / 0x0B)]", 13, 10, 0
    szTopoLeaf_ja      db "トポロジリーフ       : ", 0
    szTopoApicId_ja    db "x2APIC ID            : ", 0
    szTopoThreads_ja   db "スレッド / パッケージ : ", 0
    szTopoCores_ja     db "コア / パッケージ     : ", 0
    szTopoDies_ja      db "ダイ / パッケージ     : ", 0
    szTopoLevels_ja    db "階層の詳細:", 13, 10, 0
    szTopoLevel_ja     db "  階層 ", 0
    szTopoType_ja      db " 種類=", 0
    szTopoShift_ja     db " ビット位置=", 0
    szTopoCount_ja     db " 数=", 0
    szTopoNone_ja      db "0x1F / 0x0B トポロジリーフがないため、0x01 EBX の項目で代替します", 13, 10, 0
    szTopoTypeSmt_ja   db "SMT(スレッド)", 0
    szTopoTypeCore_ja  db "コア", 0
    szTopoTypeModule_ja db "モジュール", 0
    szTopoTypeTile_ja  db "タイル", 0
    szTopoTypeDie_ja   db "ダイ", 0
    szTopoTypeOther_ja db "その他", 0

; ---------------------------- レポート: ベンダー固有情報 ------------------
    szSecVendorInfo_ja db 13, 10, "[ベンダー固有の拡張情報]", 13, 10, 0
    szVendorClass_ja   db "ベンダー区分         : ", 0
    szVendorNone_ja    db "未知のベンダー ID のため、ベンダー固有リーフを省略します", 13, 10, 0
    szAmdCoreCount_ja  db "0x80000008 コア数    : ", 0
    szAmdApicIdBits_ja db "0x80000008 APIC 幅   : ", 0
    szAmdApicIdAuto_ja db "  (未指定、コア数から算出)", 0

; ---------------------------- レポート: 論理 CPU の一致 -------------------
    szSecScan_ja       db 13, 10, "[論理 CPU の一致性]", 13, 10, 0
    szScanGroups_ja    db "プロセッサグループ数 : ", 0
    szScanCpus_ja      db "システム論理 CPU 数  : ", 0
    szScanScanned_ja   db "比較対象 CPU 数      : ", 0
    szScanPartial_ja   db "未比較               : プロセス親和性外の論理 CPU があります", 13, 10, 0
    szScanScopeNote_ja db "表の範囲             : 全論理 CPU の要約比較です。詳細情報はマークされた行のみです", 13, 10, 0
    szScanSrcMark_ja   db "  <= 詳細情報の取得元", 0
    szScanHeader_ja    db "   CPU グループ:番号 APIC Family Model Step コア/スレッド ベンダー", 13, 10, 0
    szScanNone_ja      db "論理 CPU を列挙できませんでした（プロセッサグループの取得失敗）", 13, 10, 0
    szScanConsistent_ja db "一致性               : すべての論理 CPU でベンダー・署名・機能ビットが一致", 13, 10, 0
    szScanInconsistent_ja db "一致性               : 論理 CPU 間の差異を検出（行末の * 印）", 13, 10, 0
    szScanDiffTags_ja  db "差異の種類           : ", 0
    szDiffVendor_ja    db "ベンダー ", 0
    szDiffSig_ja       db "署名 ", 0
    szDiffMaxLeaf_ja   db "機能番号 ", 0
    szDiffLeaf1_ja     db "0x01機能 ", 0
    szDiffLeaf7_ja     db "0x07機能 ", 0
    szDiffExt_ja       db "拡張機能 ", 0

; ---------------------------- マイクロアーキテクチャ名 --------------------

; ---------------------------- 语言设置相关 ---------------------------------
    szHelpLang_ja: db "  --lang <code>       今回の実行のみ表示言語を指定（zh / en / ja / auto）", 13, 10, 0
    szHelpSetLang_ja: db "  --set-lang <code>   表示言語の設定を保存（レジストリ、auto = システムに従う）", 13, 10, 0
    szHelpResetLang_ja: db "  --reset-lang        保存した設定を削除し、システム言語に従う", 13, 10, 0
    szLangSet_ja: db "表示言語の設定を保存しました: ", 0
    szLangReset_ja: db "設定を削除しました。システム言語に従います", 13, 10, 0
    szLangAuto_ja: db "システムに従う", 0
    szErrLang_ja: db "エラー: 未対応の言語コードです（zh / en / ja / auto）: ", 0
    szErrRegWrite_ja: db "エラー: 表示言語の設定をレジストリに書き込めませんでした", 0

; ---------------------------- バージョン情報 -------------------------------
    szVerTitle_ja     db 13, 10, 13, 10, "CPUID Check バージョン ", APP_VERSION, " (", APP_HASH, " ", APP_DATE, ")", 13, 10, 0
    szVerLicense_ja   db "ライセンス           : ", APP_LICENSE, 13, 10, 0
    szVerBuilder_ja   db "ビルド実行者         : ", APP_BUILDER, 13, 10, 0
    szVerDate_ja      db "ビルド日時           : ", APP_STAMP, 13, 10, 0
    szVerToolchain_ja db "ツールチェーン       : ", APP_TOOLCHAIN, 13, 10, 0
    szVerPlatform_ja  db "プラットフォーム   : ", APP_PLATFORM, 13, 10, 13, 10, 0
