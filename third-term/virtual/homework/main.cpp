#include <fstream>

#include "dino_pen.hpp"

int main(int argc, char** argv) {

    HarmfulFlyingDinoPen *quetzalcoatlus_den = new HarmfulFlyingDinoPen();

    DinoPen *ptera_den = new HarmfulFlyingDinoPen();

    quetzalcoatlus_den->show_warning_about_fence(cout);
    
    quetzalcoatlus_den->update_count_of_dinos(42);
    cout << "Current count of dinos: " << quetzalcoatlus_den->get_count_of_dinos() << endl;
    
    quetzalcoatlus_den->remove_electric_fence();

    quetzalcoatlus_den->show_warning_about_fence(cout);

    quetzalcoatlus_den->raise_electric_fence();
    cout << "Dome: " << quetzalcoatlus_den->get_dome_status() << " Fence: " << quetzalcoatlus_den->get_fence_status() << endl;


    return 0;
}