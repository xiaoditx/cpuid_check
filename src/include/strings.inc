; ===========================================================================
; src/include/strings.inc - 文本资源聚合（.data）
;
; 文本资源目录（新增/修改界面文本时只改这里）：
;   src/include/i18n/common.inc   与语言无关：格式符号、选项字面量、特性名、码名
;   src/include/i18n/zh.inc       中文语言包（_zh 后缀）
;   src/include/i18n/en.inc       英语语言包（_en 后缀）
;   src/include/i18n/ja.inc       日语语言包（_ja 后缀）
;   src/include/i18n/keys.inc     三种语言共用的键偏移（LK_*）
;   src/include/i18n/blocks.inc   三种语言的指针块
;
; 三套语言包同时编入同一个可执行文件，运行期由 langBase 选择（见 i18n.inc）。
; 中文按 2 列宽度计算，标签统一补齐到第 22 列，冒号前后留空格；
; 英语/日语语言包按同样的列宽手工对齐。
; ===========================================================================
section .data

%macro STR 2
%1: db %2, 0
%endmacro

%include "include/i18n/common.inc"  ; 语言无关文本
%include "include/i18n.inc"         ; 当前语言的界面文本
