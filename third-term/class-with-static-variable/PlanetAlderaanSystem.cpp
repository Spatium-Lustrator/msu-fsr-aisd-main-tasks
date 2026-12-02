#include "PlanetAlderaanSystem.hpp"

BlockadeStatus PlanetAlderaanSystem::blockade_status = BEEN_LIFTED; 

PlanetAlderaanSystem::PlanetAlderaanSystem() {

    count_of_spaceports = 0;

    amount_of_food = 0;
    amount_of_water = 0;
    
    population = 0;

}

PlanetAlderaanSystem::PlanetAlderaanSystem(int init_count_of_spaceports, int init_amount_of_food, int init_amount_of_water, int init_population) {

    count_of_spaceports = init_count_of_spaceports;
    
    amount_of_food = init_amount_of_food;
    amount_of_water = init_amount_of_water;
    
    population = init_population;

}

Error PlanetAlderaanSystem::set_blockade_status(BlockadeStatus status) {

    blockade_status = status;

    return OK;

};

Error PlanetAlderaanSystem::get_count_of_spaceports(int &output) const {

    output = count_of_spaceports;

    return OK;

}

Error PlanetAlderaanSystem::get_amount_of_food(int &output) const {
      
    output = amount_of_food;

    return OK;

}

Error PlanetAlderaanSystem::get_amount_of_water(int &output) const {

    output = amount_of_water;
    
    return OK;

}

Error PlanetAlderaanSystem::get_population(int &output) const {

    output = population;
    
    return OK;

}

Error PlanetAlderaanSystem::update_count_of_spaceports(int count_to_update) {

    if (count_of_spaceports + count_to_update >= 0) {

        count_of_spaceports += count_to_update;
        
        return OK;

    }

    return INCORRECT_ARGUMENT;
    
    
}

Error PlanetAlderaanSystem::update_amount_of_food(int amount_to_update) {

    if (blockade_status == BEEN_LIFTED) {
        
        amount_of_food += amount_to_update;

        return OK;

    }

    return BLOCKADE_STATUS_NOT_ALLOWING;

}

Error PlanetAlderaanSystem::update_amount_of_water(int amount_to_update) {

    if (blockade_status != FULL) {

        amount_of_water += amount_to_update;

        return OK;

    }

    return BLOCKADE_STATUS_NOT_ALLOWING;

}