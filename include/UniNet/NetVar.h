#ifndef NETVAR_H
#define NETVAR_H

#include "Stream.h"

namespace uninet {
class NetworkObject;

class NetVarBase {
public:
    virtual void Serialize(Buffer &stream) = 0;
    virtual void Deserialize(Buffer &stream) = 0;
};

template <typename T> class Netvar : public NetVarBase {
private:
    T value;
    bool isDirty;

public:
    Netvar(NetworkObject *owner, T val = T());

    T &operator=(T val) {
        this->value = val;
        this->isDirty = true;
        return this->value;
    }

    operator T() { return value; }

    void MarkClean() { this->isDirty = false; }

    void Serialize(Buffer &stream) override {
        // For later serialize only dirty properties
        // if (isDirty) {
        stream << value;
        MarkClean();
        // }
    }

    void Deserialize(Buffer &stream) override { stream >> value; }
};

}; // namespace uninet
#endif // NETVAR_H