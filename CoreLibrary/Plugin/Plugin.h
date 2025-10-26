#ifndef PLUGIN_H
#define PLUGIN_H

#include <string>

namespace PeaNut {
class IPlugin {
public:
  explicit IPlugin(const std::string &pluginName);
  virtual ~IPlugin();
};
} // namespace PeaNut

#endif
