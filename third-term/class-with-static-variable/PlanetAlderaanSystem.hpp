enum Error {OK, BLOCKADE_STATUS_NOT_ALLOWING, INCORRECT_ARGUMENT};

enum BlockadeStatus {BEEN_LIFTED, PARTIAL, FULL};

class PlanetAlderaanSystem {

private:
    
    int count_of_spaceports;
    
    int amount_of_food;
    int amount_of_water;
    
    int population;

    static BlockadeStatus blockade_status;

public:

    PlanetAlderaanSystem();

    PlanetAlderaanSystem(int init_count_of_spaceports, int init_amount_of_food, int init_amount_of_water, int init_population); 

    Error static set_blockade_status(BlockadeStatus status);

    Error get_count_of_spaceports(int &output) const; 

    Error get_amount_of_food(int &output) const; 
    
    Error get_amount_of_water(int &output) const; 
    
    Error get_population(int &output) const;

    Error update_count_of_spaceports(int count_to_update);

    Error update_amount_of_food(int amount_to_update);

    Error update_amount_of_water(int amount_to_update);
    
};
