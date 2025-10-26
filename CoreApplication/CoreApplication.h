#ifndef COREAPPLICATION_H
#define COREAPPLICATION_H

#include <string>
#include <vector>
#include <memory>
#include "Core/Plugin.h"

namespace PeaNut
{
    class CoreApplication
    {
    public:
        explicit CoreApplication(int argc, char* argv[]);
        ~CoreApplication();
        
        // 应用程序主循环
        int Run();
        
        // 关闭应用程序
        void Shutdown();
        
        // 获取命令行参数
        const std::vector<std::string>& GetCommandLineArgs() const;
        
        // 获取应用程序实例
        static CoreApplication* Get() { return s_Instance; }
        
    protected:
        // 初始化应用程序
        bool Initialize();
        
        // 每帧更新
        void Update(float deltaTime);
        
        // 加载配置
        bool LoadConfig(const std::string& configPath);
        
        // 初始化插件系统
        bool InitializePluginSystem();
        
        // 处理命令行命令
        bool HandleCommand(const std::string& command);
        
    private:
        // 命令行参数
        std::vector<std::string> m_CommandLineArgs;
        
        // 插件管理器
        std::unique_ptr<PluginManager> m_PluginManager;
        
        // 运行状态
        bool m_IsRunning;
        
        // 单例实例
        static CoreApplication* s_Instance;
    };
}

#endif
