#include "UniNet/NetworkObject.h"
#include <UniNet/Factory.h>
#include <string>
#include <unordered_map>

namespace uninet {

std::unordered_map<std::string, SpawnFunction> factoryMap;

void RegisterClass(const std::string &name, SpawnFunction func) { factoryMap[name] = func; }

NetworkObject *Instantiate(const std::string &name) {
    if (factoryMap.find(name) == factoryMap.end())
        return nullptr;

    SpawnFunction sf = factoryMap[name];
    return sf();
}

} // namespace uninet