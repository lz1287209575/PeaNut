# CoreApplication 目录的 Makefile

# 编译器设置
CXX = g++
CXXFLAGS = -std=c++17 -I../CoreLibaray/include -I.
LDFLAGS = -L../CoreLibaray -lCoreLibaray

# 源文件
SRCS = CoreApplication.cpp Main.cpp
OBJS = $(SRCS:.cpp=.o)

# 目标
TARGET = ../Binaries/CoreApplication

all: $(TARGET)
	@echo "Build CoreApplication Finish!"

$(TARGET): $(OBJS)
	mkdir -p ../Binaries
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 清理目标
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean