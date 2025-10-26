#ifndef PLUGIN_H
#define PLUGIN_H

#include <string>

namespace PeaNut
{
class Plugin
{
public:
    explicit Plugin(const std::string& pluginName);
    ~Plugin();
};
}


#endif
