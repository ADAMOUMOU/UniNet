#include <iostream>

#include <UniNet/Uninet.h>
#include <ostream>

class Player : public uninet::NetworkObject {
public:
};

REGISTER_NETWORK_CLASS(Player)

int main(int argc, char const *argv[]) {
    if constexpr (uninet::IsClient) {
        uninet::NetworkObject *obj = uninet::Instantiate("Player");
        if (obj) {
            std::cout << "Player instancié via Factory ! ID: " << obj->networkID << std::endl;
            // On peut cast pour vérifier
            Player *p = dynamic_cast<Player *>(obj);
            if (p)
                std::cout << "C'est bien un Player." << std::endl;
        } else {
            std::cout << "Echec de la Factory." << std::endl;
        }
    } else {
        std::cout << "serveur" << std::endl;
    }

    return 0;
}
