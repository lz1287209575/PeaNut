#ifndef PLUGINFACTORY_H
#define PLUGINFACTORY_H

namespace PeaNut {

class IPlugin;
class PluginManager;
class PString;

class PluginFactory {
public:
  static PluginFactory *GetInstance() {
    static PluginFactory stInst;
    return &stInst;
  }

  IPlugin *CreatePlugin(const PString &strPluingPath);

private:
  PluginFactory();
  virtual ~PluginFactory();
};

} // namespace PeaNut

#endif
