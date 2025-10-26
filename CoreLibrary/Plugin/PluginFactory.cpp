#include "Plugin/PluginFactory.h"
#include "STL/String.h"

#include <iostream>

namespace PeaNut {
PluginFactory::PluginFactory() {}

PluginFactory::~PluginFactory() {}

IPlugin *CreatePlugin(const PString &strPluginPath) {}

} // namespace PeaNut
