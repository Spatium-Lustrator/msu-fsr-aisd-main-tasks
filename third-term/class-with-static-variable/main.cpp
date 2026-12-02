#include <iostream>
#include "PlanetAlderaanSystem.hpp"

using namespace std;

int main(int argc, char** argv) {

    PlanetAlderaanSystem avirandel;

    Error result_code;

    int output;

    cout << "INITIAL VALUES" << endl;

    result_code = avirandel.get_amount_of_food(output);
    cout << "f" << output << endl;

    result_code = avirandel.get_amount_of_water(output);
    cout << "w" << output << endl;

    cout << "LIFTED" << endl;

    result_code = avirandel.update_amount_of_food(67);
    result_code = avirandel.update_amount_of_water(42);
    
    result_code = avirandel.get_amount_of_food(output);
    cout << "f" << output << endl;

    result_code = avirandel.get_amount_of_water(output);
    cout << "w" << output << endl;

    cout << "FULL" << endl;

    result_code = avirandel.set_blockade_status(FULL);
    result_code = avirandel.update_amount_of_food(42);
    result_code = avirandel.update_amount_of_water(27);
    
    result_code = avirandel.get_amount_of_food(output);
    cout << "f" << output << endl;

    result_code = avirandel.get_amount_of_water(output);
    cout << "w" << output << endl;

    cout << "PARTIAL" << endl;

    result_code = avirandel.set_blockade_status(PARTIAL);
    result_code = avirandel.update_amount_of_food(73);
    result_code = avirandel.update_amount_of_water(54);
    
    result_code = avirandel.get_amount_of_food(output);
    cout << "f" << output << endl;

    result_code = avirandel.get_amount_of_water(output);
    cout << "w" << output << endl;

}
