#ifndef PLUGINMANAGER_H
#define PLUGINMANAGER_H

class IPlugin;
class PluginFactory;

namespace PeaNut {
class PluginManager {
protected:
  explicit PluginManager();
  virtual ~PluginManager();

public:
  static PluginManager *GetInstance() {
    static PluginManager stInst;
    return &stInst;
  }

protected:
  PluginFactory *m_stPluginFactory;
};
} // namespace PeaNut

#endif
