; ===========================================================================
; src/i18n.inc - 界面语言选择
;
; 语言在汇编期确定：nasm -DLANG=<lang> ...
;   zh  中文（未指定 -DLANG 时的默认值）
;   en  英语
;   ja  日语
; 每种语言的界面文本位于 src/i18n/<lang>.inc，
; 与语言无关的文本（指令集/特性名等）位于 src/i18n/common.inc。
; ===========================================================================

%ifndef LANG
    %define LANG zh
%endif

%ifidn LANG, zh
    %include "i18n/zh.inc"
%elifidn LANG, en
    %include "i18n/en.inc"
%elifidn LANG, ja
    %include "i18n/ja.inc"
%else
    %fatal "unsupported LANG (expect zh / en / ja)"
%endif
