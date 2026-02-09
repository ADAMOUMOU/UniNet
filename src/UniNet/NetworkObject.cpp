#include "UniNet/NetVar.h"
#include "UniNet/Stream.h"
#include "UniNet/Uninet.h"
#include <UniNet/NetworkObject.h>

using namespace uninet;

uint32_t NetworkObject::nextID = 0;
std::unordered_map<uint32_t, NetworkObject *> NetworkObject::globalRegistry;

NetworkObject::NetworkObject() {
    this->networkID = nextID;
    nextID++;
    globalRegistry[this->networkID] = this;
}

NetworkObject::~NetworkObject() { globalRegistry.erase(this->networkID); }

void NetworkObject::Sync(Buffer &stream) {
    if constexpr (IsServer) {
        for (auto *var : replicatedVars)
            var->Serialize(stream);
    } else {
        for (auto *var : replicatedVars) {
            var->Deserialize(stream);
        }
    }
}

void NetworkObject::RegisterNetVar(NetVarBase *var) { replicatedVars.push_back(var); }
