#include "multinh.hpp"

int main() {

    BattleDroid *hk47 = new BattleDroid(42, 73, 7);

    Droid *hk47_droid = static_cast<Droid*> (hk47);
    
    Droid *c3p0 = dynamic_cast<Droid*> (hk47_droid);

    return 0;
}