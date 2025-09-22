#ifndef CORE_NET_INTERFACE_H
#define CORE_NET_INTERFACE_H

#include <string>

namespace core {

class NetInterface
{
public:
    static std::string GetLocalIPAddress();
};

}

#endif
