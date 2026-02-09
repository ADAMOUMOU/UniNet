#ifndef UNINET_H
#define UNINET_H

namespace uninet {
#ifdef IS_SERVER
constexpr bool IsServer = true;
constexpr bool IsClient = false;
#elif defined(IS_CLIENT)
constexpr bool IsServer = false;
constexpr bool IsClient = true;
#endif
} // namespace uninet

#include "Stream.h"
#include "NetVar.h"
#include "NetworkObject.h"
#include "Factory.h"
#include "NetVar_Impl.hpp"

#endif // UNINET_H