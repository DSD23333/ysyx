# ============================================================
# colors.mk - 终端颜色/样式定义
# 用法：在 Makefile 中 `include colors.mk`
# 示例：$(info $(RED)这是红色$(RESET))
# ============================================================

# 使用 ANSI 转义序列，注意要用真实的 ESC 字符（$(shell printf '\033')）
# 或者直接使用 $$ 让 make 展开为 \033（推荐，避免依赖 shell）
ESC := $(shell printf '\033')
# 如果你的 make 支持，也可以直接用：
# ESC := \033

# ---------- 重置 ----------
RESET      := $(ESC)[0m
BOLD       := $(ESC)[1m
DIM        := $(ESC)[2m
ITALIC     := $(ESC)[3m
UNDERLINE  := $(ESC)[4m
BLINK      := $(ESC)[5m
REVERSE    := $(ESC)[7m
HIDDEN     := $(ESC)[8m
STRIKE     := $(ESC)[9m

# 关闭单项样式
NO_BOLD      := $(ESC)[22m
NO_ITALIC    := $(ESC)[23m
NO_UNDERLINE := $(ESC)[24m
NO_BLINK     := $(ESC)[25m
NO_REVERSE   := $(ESC)[27m
NO_STRIKE    := $(ESC)[29m

# ---------- 前景色（普通）----------
BLACK   := $(ESC)[30m
RED     := $(ESC)[31m
GREEN   := $(ESC)[32m
YELLOW  := $(ESC)[33m
BLUE    := $(ESC)[34m
MAGENTA := $(ESC)[35m
CYAN    := $(ESC)[36m
WHITE   := $(ESC)[37m

# ---------- 前景色（亮色 / 高亮）----------
BRIGHT_BLACK   := $(ESC)[90m
BRIGHT_RED     := $(ESC)[91m
BRIGHT_GREEN   := $(ESC)[92m
BRIGHT_YELLOW  := $(ESC)[93m
BRIGHT_BLUE    := $(ESC)[94m
BRIGHT_MAGENTA := $(ESC)[95m
BRIGHT_CYAN    := $(ESC)[96m
BRIGHT_WHITE   := $(ESC)[97m

# ---------- 背景色（普通）----------
BG_BLACK   := $(ESC)[40m
BG_RED     := $(ESC)[41m
BG_GREEN   := $(ESC)[42m
BG_YELLOW  := $(ESC)[43m
BG_BLUE    := $(ESC)[44m
BG_MAGENTA := $(ESC)[45m
BG_CYAN    := $(ESC)[46m
BG_WHITE   := $(ESC)[47m

# ---------- 背景色（亮色）----------
BG_BRIGHT_BLACK   := $(ESC)[100m
BG_BRIGHT_RED     := $(ESC)[101m
BG_BRIGHT_GREEN   := $(ESC)[102m
BG_BRIGHT_YELLOW  := $(ESC)[103m
BG_BRIGHT_BLUE    := $(ESC)[104m
BG_BRIGHT_MAGENTA := $(ESC)[105m
BG_BRIGHT_CYAN    := $(ESC)[106m
BG_BRIGHT_WHITE   := $(ESC)[107m

# ---------- 便捷组合（常用日志级别）----------
INFO    := $(BRIGHT_CYAN)
OK      := $(BRIGHT_GREEN)
WARN    := $(BRIGHT_YELLOW)
ERROR   := $(BRIGHT_RED)
DEBUG   := $(DIM)$(BRIGHT_BLACK)
SUCCESS := $(BOLD)$(BRIGHT_GREEN)
FAIL    := $(BOLD)$(BRIGHT_RED)

