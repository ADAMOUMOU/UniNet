#ifndef NETWORKOBJECT_H
#define NETWORKOBJECT_H

#include "NetVar.h"
#include "Stream.h"
#include <_types.h>
#include <cstdint>
#include <memory.h>
#include <unordered_map>

namespace uninet {

class NetworkObject {
private:
    static uint32_t nextID;
    static std::unordered_map<uint32_t, NetworkObject *> globalRegistry;
    std::vector<NetVarBase *> replicatedVars;

public:
    uint32_t networkID;

    NetworkObject();
    virtual ~NetworkObject();

    void RegisterNetVar(NetVarBase *);
    void Sync(Buffer &stream);
};

} // namespace uninet
#endif // NETWORKOBJECT_H