#ifndef PLUGINMANAGER_H
#define PLUGINMANAGER_H

#include "Plugin.h"

namespace PeaNut
{
class PluginManager
{
protected:
    explicit PluginManager();
    virtual ~PluginManager();

public:
    static PluginManager* GetInstance()
    {
        static PluginManager stInst;
        return &stInst;
    }
    
    
};
}

#endif