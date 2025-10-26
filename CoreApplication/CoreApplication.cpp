// CoreApplication.cpp
#include "CoreApplication.h"
#include "Core/Plugin.h"

// 平台定义宏
#ifndef PLATFORM_WINDOWS
    #ifndef PLATFORM_LINUX
        #define PLATFORM_LINUX
    #endif
#endif

// 调试定义宏
#ifndef DEBUG
    #define DEBUG 0
#endif

namespace PeaNut {

// 初始化静态成员变量
CoreApplication* CoreApplication::s_Instance = nullptr;

CoreApplication::CoreApplication(int argc, char* argv[]) {
    std::cout << "CoreApplication: Initializing..." << std::endl;
    
    // 设置单例实例
    s_Instance = this;
    
    // 保存命令行参数
    for (int i = 0; i < argc; ++i) {
        m_CommandLineArgs.push_back(argv[i]);
    }
    
    // 初始化运行状态
    m_IsRunning = false;
    
#if DEBUG
    std::cout << "[DEBUG] CoreApplication initialized in debug mode" << std::endl;
#endif
    
    std::cout << "CoreApplication: Initialized." << std::endl;
}

CoreApplication::~CoreApplication() {
    std::cout << "CoreApplication: Shutting down..." << std::endl;
    
    // 清理插件管理器
    m_PluginManager.reset();
    
    // 重置单例
    s_Instance = nullptr;
    
    std::cout << "CoreApplication: Shutdown complete." << std::endl;
}

int CoreApplication::Run() {
    std::cout << "CoreApplication: Starting main loop..." << std::endl;
    
    // 初始化应用程序
    if (!Initialize()) {
        std::cerr << "CoreApplication: Failed to initialize!" << std::endl;
        return -1;
    }
    
    m_IsRunning = true;
    
    // 主循环
    auto lastFrameTime = std::chrono::high_resolution_clock::now();
    
    while (m_IsRunning) {
        // 计算帧率
        auto currentFrameTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<float> deltaTime = currentFrameTime - lastFrameTime;
        lastFrameTime = currentFrameTime;
        
        // 更新应用程序
        Update(deltaTime.count());
        
        // 简单的命令处理
        std::string command;
        std::cout << ">> " << std::flush;
        std::getline(std::cin, command);
        
        if (!HandleCommand(command)) {
            m_IsRunning = false;
        }
    }
    
    return 0;
}

void CoreApplication::Shutdown() {
    std::cout << "CoreApplication: Initiating shutdown..." << std::endl;
    m_IsRunning = false;
}

const std::vector<std::string>& CoreApplication::GetCommandLineArgs() const {
    return m_CommandLineArgs;
}

bool CoreApplication::Initialize() {
    std::cout << "CoreApplication: Performing initialization..." << std::endl;
    
#if DEBUG
    std::cout << "[DEBUG] Starting initialization process" << std::endl;
#endif
    
    // 加载配置
    if (!LoadConfig("../Config/config.json")) {
        std::cerr << "Warning: Could not load config file, using defaults." << std::endl;
    }
    
    // 初始化插件系统
    if (!InitializePluginSystem()) {
        std::cerr << "Warning: Plugin system initialization failed!" << std::endl;
        return false;
    }
    
#if DEBUG
    std::cout << "[DEBUG] Initialization completed successfully" << std::endl;
#endif
    
    return true;
}

void CoreApplication::Update(float deltaTime) {
    // 更新应用程序状态
    // 这里可以添加游戏逻辑更新、网络更新等
    
    // 简单的帧率显示
    static int frameCount = 0;
    static float elapsedTime = 0.0f;
    
    frameCount++;
    elapsedTime += deltaTime;
    
    if (elapsedTime >= 1.0f) {
        std::cout << "FPS: " << frameCount << std::endl;
        frameCount = 0;
        elapsedTime = 0.0f;
    }
}

bool CoreApplication::LoadConfig(const std::string& configPath) {
    std::cout << "CoreApplication: Loading config from " << configPath << std::endl;
    
    // 这里应该实现实际的配置加载逻辑
    // 暂时返回true表示成功
    return true;
}

bool CoreApplication::InitializePluginSystem() {
    std::cout << "CoreApplication: Initializing plugin system..." << std::endl;
    
    // 创建插件管理器
    m_PluginManager = std::make_unique<PluginManager>();
    
    std::cout << "CoreApplication: Plugin system initialized." << std::endl;
    return true;
}

bool CoreApplication::HandleCommand(const std::string& command) {
    if (command == "exit" || command == "quit" || command == "q") {
        std::cout << "Exiting application..." << std::endl;
        return false;
    }
    else if (command == "help" || command == "h") {
        std::cout << "Available commands:" << std::endl;
        std::cout << "  help, h       - Show this help" << std::endl;
        std::cout << "  exit, quit, q - Exit application" << std::endl;
        std::cout << "  status        - Show application status" << std::endl;
        std::cout << "  list plugins  - List loaded plugins" << std::endl;
    }
    else if (command == "status") {
        std::cout << "Application Status:" << std::endl;
        std::cout << "  Running: " << (m_IsRunning ? "Yes" : "No") << std::endl;
        std::cout << "  Command line args: " << m_CommandLineArgs.size() << std::endl;
    }
    else if (command == "list plugins") {
        if (m_PluginManager) {
            auto plugins = m_PluginManager->GetLoadedPluginNames();
            std::cout << "Loaded plugins: " << plugins.size() << std::endl;
            for (const auto& name : plugins) {
                std::cout << "  - " << name << std::endl;
            }
        } else {
            std::cout << "Plugin manager not initialized." << std::endl;
        }
    }
    else if (!command.empty()) {
        std::cout << "Unknown command: " << command << std::endl;
        std::cout << "Type 'help' for available commands." << std::endl;
    }
    
    return true;
}

} // namespace PeaNut