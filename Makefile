# echo welcome system
# 

# 默认目标
.DEFAULT_GOAL := all

# 定义欢迎信息目标
welcome:
	@echo "=================================================="
	@echo "  PPPP    EEEEE   AAAAA   N    N  U     U TTTTTTT "
	@echo "  P   P   E      A     A  NN   N  U     U    T    "
	@echo "  PPPP    EEEE   AAAAAA   N N  N  U     U    T    "
	@echo "  P       E      A     A  N  N N  U     U    T    "
	@echo "  P       EEEEE  A     A  N   NN  UUUUUUU    T    "
	@echo "                                                  "
	@echo "  Welcome to PeaNut Build System!                 "
	@echo "=================================================="

# 确保所有目标都依赖于 welcome
all: welcome

# 添加其他可能的目标，都依赖于 welcome
# 例如：build, clean, install 等
# 定义一个变量用于存储构建目标
TARGET ?=

# build 目标，接收 TARGET 参数
# 使用方法: make build TARGET=directory_name
build: welcome
	@if [ -z "$(TARGET)" ]; then \
	    echo "错误: 请指定构建目标，例如: make build TARGET=CoreApplication"; \
	    exit 1; \
	elif [ ! -d "$(TARGET)" ]; then \
	    echo "错误: 目标目录 '$(TARGET)' 不存在"; \
	    exit 1; \
	elif [ ! -f "$(TARGET)/Makefile" ]; then \
	    echo "错误: 目标目录 '$(TARGET)' 中不存在 Makefile"; \
	    exit 1; \
	else \
	    echo "正在构建: $(TARGET)"; \
	    $(MAKE) -C $(TARGET); \
	fi

clean: welcome
	@echo "Cleaning project..."

install: welcome
	@echo "Installing project..."

# 声明所有目标为伪目标
.PHONY: all welcome build clean install

