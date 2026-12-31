; ===========================================================================
; src/i18n/ja.inc - 日本語の画面テキスト（.data）
; 全角文字は 2 桁幅で計算し、ラベルは 22 桁目にコロンが来るよう調整
; ===========================================================================
section .data

; ---------------------------- 共通テキスト --------------------------------
    szTitle       db 13, 10, 13, 10, "本機 CPU 機能サポート", 13, 10, 13, 10, 0
    szNone        db "(なし)", 0
    szUnknown     db "不明", 0
    szYes         db "はい", 0
    szNo          db "いいえ", 0
    szSupported   db "対応", 0
    szUnsupported db "非対応", 0
    szBytesUnit   db " バイト", 0
    szBitsUnit    db " ビット", 0
    szWays        db " ウェイ, 行 ", 0
    szTscNote     db "  (RDTSC + QPC による概算)", 0

; ---------------------------- コマンドライン ------------------------------
    ; --help
    szHelpTitle     db 13, 10, 13, 10, "cpuid_check 1.0.0 - 本機 CPU 機能サポートの照会", 13, 10, 13, 10, 0
    szHelpUsage     db "使い方: cpuid_check [オプション]", 13, 10, 13, 10, 0
    szHelpRaw       db "  -r, --raw           生の CPUID レジスタを解析せずに出力", 13, 10, 0
    szHelpCpu       db "      --cpu <index>   指定した論理 CPU のみ解析（0-63、既定 0）", 13, 10, 0
    szHelpOneCpu    db "      --one-cpu       単一プロセッサのみ解析（--cpu 0 と同じ）", 13, 10, 0
    szHelpScan      db "      --scan          全論理 CPU を列挙し、署名と機能ビットを比較", 13, 10, 0
    szHelpVersion   db "      --version       バージョン情報を表示", 13, 10, 0
    szHelpHelp      db "  -h, --help          このヘルプを表示", 13, 10, 13, 10, 0
    szHelpNote1     db "説明:", 13, 10, 0
    szHelpNote2     db "  * 起動時に対象の論理 CPU へスレッドを固定するため、実行結果は毎回同じになります。", 13, 10, 0
    szHelpNote3     db "  * --raw を指定しない場合は解析済みのレポートを出力します。", 13, 10, 13, 10, 0

    ; エラーメッセージ（stderr へ出力）
    szErrUnknown    db "エラー: 不明な引数: ", 0
    szErrMissing    db "エラー: オプションに引数がありません: ", 0
    szErrNumber     db "エラー: 引数が数値として不正です: ", 0
    szErrCpuRange   db "エラー: --cpu が範囲外です（0-63）", 0
    szErrCpuUnavail db "エラー: 指定したプロセッサは現在のプロセスで使用できません", 0

    ; --raw 出力
    szRawTitle      db "[生の CPUID ダンプ]", 13, 10, 0
    szRawScope      db "データ範囲           : 論理 CPU 1 個のみ（--cpu で指定、--scan でマシン全体を比較）", 13, 10, 13, 10, 0

    ; サンプリング範囲
    szSecScope      db "[サンプリング範囲]", 13, 10, 0
    szCpuBound      db "サンプリング CPU     : ", 0
    szScopeCover    db "データ範囲           : 1 / ", 0
    szScopeCoverTail db " 個の論理 CPU（残りは要約比較のみ／末尾の [論理 CPU の一致性] を参照）", 13, 10, 13, 10, 0

; ---------------------------- レポート: 基本情報 --------------------------
    szSecBasic      db "[基本情報]", 13, 10, 0
    szVendor        db "ベンダー (Vendor)    : ", 0
    szBrand         db "ブランド (Brand)     : ", 0
    szFamily        db "ファミリ (Family)    : ", 0
    szModel         db "モデル (Model)       : ", 0
    szCodeName      db "コード名             : ", 0
    szStepping      db "ステッピング         : ", 0
    szType          db "プロセッサ種別       : ", 0
    szMaxBasic      db "最大基本リーフ       : ", 0
    szMaxExt        db "最大拡張リーフ       : ", 0
    szBrandIdx      db "ブランドインデックス : ", 0
    szClflushSize   db "CLFLUSH 行サイズ     : ", 0
    szLogicalProcs  db "パッケージ内論理 CPU : ", 0
    szApicId        db "初期 APIC ID         : ", 0
    szHypervisor    db "ハイパーバイザ       : ", 0
    szLongMode      db "ロングモード (LM)    : ", 0
    szPhysBits      db "物理アドレス幅       : ", 0
    szLinBits       db "線形アドレス幅       : ", 0
    szTscFreq       db "TSC 周波数           : ", 0

    ; 基本情報の補足
    szFamDetail     db "  (基本 ", 0
    szCommaExt      db ", 拡張 ", 0
    szHexDetail     db "  (0x", 0
    szHyperYes      db "検出（仮想化環境で実行中）", 0
    szHyperNo       db "未検出", 0

    szTypeOEM       db "Original OEM", 0
    szTypeOD        db "Intel OverDrive", 0
    szTypeDual      db "Dual Processor", 0
    szTypeReserved  db "予約", 0

; ---------------------------- レポート: 各節タイトル ----------------------
    szSec1EDX       db 13, 10, "[CPUID 0x01 EDX 機能]", 13, 10, 0
    szSec1ECX       db 13, 10, "[CPUID 0x01 ECX 機能]", 13, 10, 0
    szSec7EBX       db 13, 10, "[CPUID 0x07:0 EBX 機能]", 13, 10, 0
    szSec7ECX       db 13, 10, "[CPUID 0x07:0 ECX 機能]", 13, 10, 0
    szSec7EDX       db 13, 10, "[CPUID 0x07:0 EDX 機能]", 13, 10, 0
    szSec7S1        db 13, 10, "[CPUID 0x07:1 機能]", 13, 10, 0
    szSec6EAX       db 13, 10, "[CPUID 0x06 EAX 温度・電力管理]", 13, 10, 0
    szSec6ECX       db 13, 10, "[CPUID 0x06 ECX 温度・電力管理]", 13, 10, 0
    szSecCache      db 13, 10, "[CPUID 0x04 決定論的キャッシュ情報]", 13, 10, 0
    szSecXsave      db 13, 10, "[CPUID 0x0D XSAVE 領域]", 13, 10, 0
    szSecE1ECX      db 13, 10, "[CPUID 0x80000001 ECX 機能]", 13, 10, 0
    szSecE1EDX      db 13, 10, "[CPUID 0x80000001 EDX 機能]", 13, 10, 0
    szSecAmdCache   db 13, 10, "[CPUID 0x80000005 / 0x80000006 キャッシュ記述子]", 13, 10, 0
    szSecAVX        db 13, 10, "[AVX / AVX-512 の可用性]", 13, 10, 0
    szSecAMX        db 13, 10, "[AMX 情報 (CPUID 0x1D / 0x1E)]", 13, 10, 0

; ---------------------------- レポート: サブリーフ 1 のフラグ --------------
    szS1Flags       db "EAX フラグ: ", 0
    szS1FlagsEDX    db "EDX フラグ: ", 0

; ---------------------------- レポート: キャッシュ ------------------------
    szCacheItem     db "キャッシュ ", 0
    szCacheLevel    db " レベル=", 0
    szCacheType     db " 種別=", 0
    szCacheSize     db " 容量=", 0
    szCacheDetail   db "      行サイズ=", 0
    szCacheWays     db " ウェイ数=", 0
    szCacheSets     db " セット数=", 0
    szCachePart     db " パーティション数=", 0
    szCacheShared   db " 共有論理 CPU=", 0
    szCacheCores    db " パッケージ内コア=", 0
    szSelfInit      db " 自動初期化", 0
    szFullyAssoc    db " フルアソシアティブ", 0
    szCacheFlags    db "      EDX フラグ: ", 0
    szCacheData     db "データ", 0
    szCacheInst     db "命令", 0
    szCacheUnified  db "統合", 0
    szCacheNone     db "キャッシュ情報が返されませんでした（EAX[4:0] = 0）", 0

; ---------------------------- レポート: XSAVE ----------------------------
    szXsaveXcr0     db "XCR0 対応ビット      : ", 0
    szXsaveEnabled  db "有効領域サイズ       : ", 0
    szXsaveMax      db "最大領域サイズ       : ", 0
    szXsaveFeats    db "XSAVE 機能           : ", 0
    szXcompPrefix   db "コンポーネント ", 0
    szXcompName     db " (", 0
    szXcompSize     db ") サイズ=", 0
    szXcompOffset   db " オフセット=", 0
    szXsaveNone     db "この CPU は XSAVE コンポーネント情報を提供しません", 0

; ---------------------------- レポート: AMD キャッシュ --------------------
    szAmdL1D        db "L1 データキャッシュ  : ", 0
    szAmdL1I        db "L1 命令キャッシュ    : ", 0
    szAmdL2         db "L2 キャッシュ        : ", 0
    szAmdL3         db "L3 キャッシュ        : ", 0
    szAmdCacheNone  db "この CPU はこれらのキャッシュ記述子を提供しません（Intel では 0x00000004 を参照）", 0

; ---------------------------- レポート: AVX の可用性 ----------------------
    szOsxsave       db "OSXSAVE              : ", 0
    szXcr0          db "XCR0                 : ", 0
    szXmmState      db "XMM 状態有効         : ", 0
    szYmmState      db "YMM 状態有効         : ", 0
    szZmmState      db "ZMM 状態有効         : ", 0
    szAvxUsable     db "AVX 使用可能         : ", 0
    szAvx2Usable    db "AVX2 使用可能        : ", 0
    szAvx512Usable  db "AVX-512 使用可能     : ", 0
    szAvxHint       db "  説明: OS が OSXSAVE/XCR0 を有効にしていないため、AVX 以降の命令セットは使用できません。", 13, 10, 0

; ---------------------------- レポート: AMX ------------------------------
    szAmxMaxPalette db "0x1D 最大サブリーフ   : ", 0
    szAmxTmulFlags  db "0x1E EAX 対応        : ", 0
    szAmxNone       db "この CPU は AMX に対応していません（最大基本リーフ < 0x1D）", 13, 10, 0

; ---------------------------- レポート: トポロジ --------------------------
    szSecTopo       db 13, 10, "[トポロジ (CPUID 0x1F / 0x0B)]", 13, 10, 0
    szTopoLeaf      db "トポロジリーフ       : ", 0
    szTopoApicId    db "x2APIC ID            : ", 0
    szTopoThreads   db "スレッド / パッケージ : ", 0
    szTopoCores     db "コア / パッケージ     : ", 0
    szTopoDies      db "ダイ / パッケージ     : ", 0
    szTopoLevels    db "階層の詳細:", 13, 10, 0
    szTopoLevel     db "  階層 ", 0
    szTopoType      db " 種類=", 0
    szTopoShift     db " ビット位置=", 0
    szTopoCount     db " 数=", 0
    szTopoNone      db "0x1F / 0x0B トポロジリーフがないため、0x01 EBX の項目で代替します", 13, 10, 0
    szTopoTypeSmt   db "SMT(スレッド)", 0
    szTopoTypeCore  db "コア", 0
    szTopoTypeModule db "モジュール", 0
    szTopoTypeTile  db "タイル", 0
    szTopoTypeDie   db "ダイ", 0
    szTopoTypeOther db "その他", 0

; ---------------------------- レポート: ベンダー固有情報 ------------------
    szSecVendorInfo db 13, 10, "[ベンダー固有の拡張情報]", 13, 10, 0
    szVendorClass   db "ベンダー区分         : ", 0
    szVendorNone    db "未知のベンダー ID のため、ベンダー固有リーフを省略します", 13, 10, 0
    szAmdCoreCount  db "0x80000008 コア数    : ", 0
    szAmdApicIdBits db "0x80000008 APIC 幅   : ", 0
    szAmdApicIdAuto db "  (未指定、コア数から算出)", 0

; ---------------------------- レポート: 論理 CPU の一致 -------------------
    szSecScan       db 13, 10, "[論理 CPU の一致性]", 13, 10, 0
    szScanGroups    db "プロセッサグループ数 : ", 0
    szScanCpus      db "システム論理 CPU 数  : ", 0
    szScanScanned   db "比較対象 CPU 数      : ", 0
    szScanPartial   db "未比較               : プロセス親和性外の論理 CPU があります", 13, 10, 0
    szScanScopeNote db "表の範囲             : 全論理 CPU の要約比較です。詳細情報はマークされた行のみです", 13, 10, 0
    szScanSrcMark   db "  <= 詳細情報の取得元", 0
    szScanHeader    db "   CPU グループ:番号 APIC Family Model Step コア/スレッド ベンダー", 13, 10, 0
    szScanNone      db "論理 CPU を列挙できませんでした（プロセッサグループの取得失敗）", 13, 10, 0
    szScanConsistent db "一致性               : すべての論理 CPU でベンダー・署名・機能ビットが一致", 13, 10, 0
    szScanInconsistent db "一致性               : 論理 CPU 間の差異を検出（行末の * 印）", 13, 10, 0
    szScanDiffTags  db "差異の種類           : ", 0
    szDiffVendor    db "ベンダー ", 0
    szDiffSig       db "署名 ", 0
    szDiffMaxLeaf   db "機能番号 ", 0
    szDiffLeaf1     db "0x01機能 ", 0
    szDiffLeaf7     db "0x07機能 ", 0
    szDiffExt       db "拡張機能 ", 0

; ---------------------------- マイクロアーキテクチャ名 --------------------
    STR szCnBulldozer,  "AMD Bulldozer/Piledriver/Steamroller/Excavator シリーズ"
