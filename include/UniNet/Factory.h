#ifndef FACTORY_H
#define FACTORY_H

#include <string>
#include <unordered_map>

namespace uninet {

class NetworkObject;

using SpawnFunction = NetworkObject *(*)();

extern std::unordered_map<std::string, SpawnFunction> factoryMap;

void RegisterClass(const std::string &name, SpawnFunction func);
NetworkObject *Instantiate(const std::string &name);

#define REGISTER_NETWORK_CLASS(TYPE)                                                                                   \
    static uninet::NetworkObject *Spawn_##TYPE() { return new TYPE(); }                                                \
    struct AutoRegister_##TYPE {                                                                                       \
        AutoRegister_##TYPE() { uninet::RegisterClass(#TYPE, Spawn_##TYPE); }                                          \
    };                                                                                                                 \
    static AutoRegister_##TYPE global_autoregister_##TYPE;

} // namespace uninet
#endif // FACTORY_H