// Plugin.cpp - 插件系统实现
#include "Plugin.h"
#include "PluginManager.h"
#include <iostream>

#ifdef PLATFORM_WINDOWS
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace PeaNut {

PluginManager::PluginManager() {
  std::cout << "PluginManager: Initialized" << std::endl;
}

PluginManager::~PluginManager() {
  std::cout << "PluginManager: Shutting down" << std::endl;
  ShutdownAllPlugins();
}

bool PluginManager::LoadPlugin(const std::string &pluginPath) {}

bool PluginManager::UnloadPlugin(const std::string &pluginName) {
  auto it = m_Plugins.find(pluginName);
  if (it == m_Plugins.end()) {
    std::cerr << "Plugin not found: " << pluginName << std::endl;
    return false;
  }

  // 获取析构函数
#ifdef PLATFORM_WINDOWS
  HMODULE handle = m_PluginHandles[pluginName];
  if (handle) {
    DestroyPluginFunc destroyFunc =
        (DestroyPluginFunc)GetProcAddress(handle, "DestroyPlugin");
    if (destroyFunc) {
      destroyFunc(it->second);
    }
    FreeLibrary(handle);
  }
#else
  void *handle = m_PluginHandles[pluginName];
  if (handle) {
    DestroyPluginFunc destroyFunc =
        (DestroyPluginFunc)dlsym(handle, "DestroyPlugin");
    if (destroyFunc) {
      destroyFunc(it->second);
    }
    dlclose(handle);
  }
#endif

  // 移除插件记录
  m_Plugins.erase(it);
  m_PluginHandles.erase(pluginName);

  std::cout << "Plugin unloaded: " << pluginName << std::endl;
  return true;
}

Plugin *PluginManager::GetPlugin(const std::string &pluginName) {
  auto it = m_Plugins.find(pluginName);
  if (it != m_Plugins.end()) {
    return it->second;
  }
  return nullptr;
}

bool PluginManager::InitializeAllPlugins() {
  std::cout << "PluginManager: Initializing all plugins" << std::endl;

  for (auto &pair : m_Plugins) {
    Plugin *plugin = pair.second;
    std::cout << "Initializing plugin: " << plugin->GetName() << std::endl;

    if (!plugin->Initialize()) {
      std::cerr << "Failed to initialize plugin: " << plugin->GetName()
                << std::endl;
      return false;
    }
  }

  std::cout << "All plugins initialized successfully" << std::endl;
  return true;
}

void PluginManager::ShutdownAllPlugins() {
  std::cout << "PluginManager: Shutting down all plugins" << std::endl;

  for (auto &pair : m_Plugins) {
    Plugin *plugin = pair.second;
    std::cout << "Shutting down plugin: " << plugin->GetName() << std::endl;
    plugin->Shutdown();
  }

  // 清理所有插件
  for (auto &pair : m_PluginHandles) {
#ifdef PLATFORM_WINDOWS
    FreeLibrary(pair.second);
#else
    dlclose(pair.second);
#endif
  }

  m_Plugins.clear();
  m_PluginHandles.clear();
}

std::vector<std::string> PluginManager::GetLoadedPluginNames() const {
  std::vector<std::string> names;
  for (const auto &pair : m_Plugins) {
    names.push_back(pair.first);
  }
  return names;
}

} // namespace PeaNut
