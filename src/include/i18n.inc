; ===========================================================================
; src/include/i18n.inc - 运行时多语言：内置语言包与语言指针块
;
; 中文/英语/日语三套语言包同时编入同一个可执行文件（不再依赖 -DLANG），
; 运行期由 langBase 指向其中一个指针块完成整界面切换：
;   langBase + 键偏移  ->  该语言下的字符串地址
; 键偏移由 keys.inc 统一规定，三种语言的指针块布局完全一致（blocks.inc）。
;
; 语言选择优先级（实现见 src/cli/lang.asm）：
;   --lang / --set-lang 参数  >  注册表保存的偏好  >  系统 UI 语言  >  英语
;
; 新增界面文本的步骤：
;   1. 在 zh.inc / en.inc / ja.inc 末尾各追加一条同名的 <name>_<lang> 字符串；
;   2. 在 keys.inc 末尾追加 %assign LK_<name> <下一个偏移>；
;   3. 调用点使用 PRINTL LK_<name>。
;
; 版本号等构建期常量由 build/version.inc 提供（%define APP_VERSION 等），
; 只需修改仓库根目录的 version 文件，其余信息由 makefile 从 git 读取。
; ===========================================================================

%include "version.inc"              ; 构建期生成的版本信息（APP_VERSION 等，见 makefile）

%include "include/i18n/keys.inc"    ; 键偏移（编译期常量）

%include "include/i18n/zh.inc"      ; 中文语言包
%include "include/i18n/en.inc"      ; 英语语言包
%include "include/i18n/ja.inc"      ; 日语语言包

%include "include/i18n/blocks.inc"  ; 三种语言的指针块
