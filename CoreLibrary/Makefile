# CoreLibaray 目录的 Makefile

# 编译器设置
CXX = g++
CXXFLAGS = -std=c++20 -fPIC -I.
AR = ar
ARFLAGS = rcs

# 源文件（这里添加实际的源文件）
SRCS = Plugin/Plugin.cpp Plugin/PluginFactory.cpp Plugin/PluginManager.cpp 
OBJS = $(SRCS:.cpp=.o)

# 目标库
TARGET = libCoreLibaray.a

all: $(TARGET)
	@echo "Build CoreLibaray Finish!"

$(TARGET): $(OBJS)
	$(AR) $(ARFLAGS) $(TARGET) $(OBJS)

# 如果源文件不存在，先创建一个空的实现文件
$(SRCS):
	mkdir -p src
	touch $@
	@echo "// Auto-generated implementation file" > $@
	@echo "#include <Core/Plugin.h>" >> $@
	@echo "namespace PeaNut { /* Plugin implementation will be added here */ }" >> $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 清理目标
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
