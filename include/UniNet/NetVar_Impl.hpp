#ifndef NETVAR_IMPL_HPP
#define NETVAR_IMPL_HPP

#include "NetVar.h"
#include "NetworkObject.h"

namespace uninet {

template <typename T> Netvar<T>::Netvar(NetworkObject *owner, T val) : value(val), isDirty(true) {
    if (owner)
        owner->RegisterNetVar(this);
}

}; // namespace uninet

#endif // NETVAR_IMPL_H
