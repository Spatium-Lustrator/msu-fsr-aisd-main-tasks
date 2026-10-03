#include <iostream>
#include <stdio.h>
#include <fstream>

enum Error {OK, BLOCKADE_STATUS_NOT_ALLOWING, INCORRECT_ARGUMENT};

enum BlockadeStatus {BEEN_LIFTED, PARTIAL, FULL};

class Planet {

private:

    static BlockadeStatus blockade_status;
    
    int count_of_spaceports;
    
    int amount_of_food;
    int amount_of_water;
    
    int population;


public:

    Planet() {

        count_of_spaceports = 0;

        amount_of_food = 0;
        amount_of_water = 0;
        
        population = 0;

    }

    Planet(int init_count_of_spaceports, int init_amount_of_food, int init_amount_of_water, int init_population) {

        count_of_spaceports = init_count_of_spaceports;
        
        amount_of_food = init_amount_of_food;
        amount_of_water = init_amount_of_water;
        
        population = init_population;

    }

    const Error get_count_of_spaceports(int &output) {

        output = count_of_spaceports;
    
        return OK;
    
    }

    const Error get_amount_of_food(int &output) {
      
        output = amount_of_food;

        return OK;

    }

    const Error get_amount_of_water(int &output) {

        output = amount_of_water;
        
        return OK;
    
    }

    const Error get_population(int &output) {

        output = population;
        
        return OK;
    
    }

    Error update_count_of_spaceports(int count_to_update) {

        if (count_of_spaceports + count_to_update >= 0) {

            count_of_spaceports += count_to_update;
            
            return OK;

        }

        return INCORRECT_ARGUMENT;
        
        
    }

    Error update_amount_of_food(int amount_to_update) {

        if (blockade_status != FULL) {
            
            amount_of_food += amount_to_update;

            return OK;

        }

        return BLOCKADE_STATUS_NOT_ALLOWING;
    
    }
    
    Error update_amount_of_water(int amount_to_update) {
    
        if (blockade_status != FULL) {

            amount_of_water += amount_to_update;

            return OK;

        }

        return BLOCKADE_STATUS_NOT_ALLOWING;

    }

};

int main(int argc, char** argv) {

    int Planet::blockade_status = BEEN_LIFTED; // посмотреть, как правильно 

}
