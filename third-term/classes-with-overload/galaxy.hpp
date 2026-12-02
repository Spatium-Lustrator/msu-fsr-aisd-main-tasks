#include <iostream>

using namespace std;

enum Error {OK};

enum StarColor {BLUE, WHITE, YELLOW, RED};

enum PlanetTypeByComposition {CHTHONIAN, CARBON, CORELESS, GAS_DWARF, GAS_GIGANT, HELIUM, HYCEAN, ICE, IRON, LAVA, OCEAN, PUFFY, STEAM, SILICATE, TERRESTRIAL};
enum PlanetTypeBySize {SUPER_JUPITER, GIANT_PLANET, SUPER_NEPTUNE, SUB_NEPTUNE, MEGA_EARTH, SUPER_EARTH, SUB_EARTH};

enum SpaceshipType {CARGO, CIVILIAN, DIPLOMATIC, BATTLESHIP};

class Star {

private:

    double mass;
    double age;
    double luminosity;

    double x;
    double y;

    StarColor color;

public:

    Star();

    Star(double init_mass, double init_age, double init_luminosity, double x, double y, StarColor init_color);

    Error get_mass(double &output);
    Error get_age(double &output);
    Error get_luminosity(double &output);
    Error get_x(double &output);
    Error get_y(double &output);
    Error get_color(StarColor &output);

    Error set_mass(double new_mass);
    Error set_age(double new_age);
    Error set_luminosity(double new_luminosity);
    Error set_x(double new_x);
    Error set_y(double new_y);
    Error set_color(StarColor new_color);

    Error update_mass(double update_value_mass);
    Error update_age(double update_value_age);
    Error update_luminosity(double update_value_luminosity);
    Error update_x(double update_value_x);
    Error update_y(double update_value_y);

    bool operator<(Star other_star);
    bool operator>(Star other_star);
    Star& operator/=(double value);

    Star& operator++();
    Star& operator--();

    operator double();
    operator int();

};

istream& operator>>(istream &c, Star &s);
ostream& operator<<(ostream &out, Star &s);

class Planet {

private:

    double mass;
    double radius;

    double x;
    double y;

    PlanetTypeByComposition type_composition;
    PlanetTypeBySize type_size;

public:

    Planet();

    Planet(double init_mass, double init_radius, double x, double y, PlanetTypeByComposition init_type_composition, PlanetTypeBySize init_type_size);

    Error get_mass(double &output);
    Error get_radius(double &output);
    Error get_x(double &output);
    Error get_y(double &output);
    Error get_type_composition(PlanetTypeByComposition &output);
    Error get_type_size(PlanetTypeBySize &output);

    Error set_mass(double new_mass);
    Error set_radius(double new_radius);
    Error set_x(double new_x);
    Error set_y(double new_y);
    Error set_type_composition(PlanetTypeByComposition new_type_composition);
    Error set_type_size(PlanetTypeBySize new_type_size);

    Error update_mass(double update_value_mass);
    Error update_radius(double update_value_radius);
    Error update_x(double update_value_x);
    Error update_y(double update_value_y);

    bool operator<(Planet other_planet);
    bool operator>(Planet other_planet);
    Planet& operator/(double value);

    Planet& operator++();
    Planet& operator--();

    operator Star();

};

ostream& operator<<(ostream &out, Planet &p);
istream& operator>>(istream &in, Planet &p);

class Spaceship {

private:

    double fuel_amount;
    double fuel_per_parsec;

    double x;
    double y;
    
    SpaceshipType type;


public:

    Spaceship();

    Spaceship(double init_fuel_amount, double init_fuel_per_parsec, double init_x, double init_y, SpaceshipType init_type);

    Error get_fuel_amount(double &output);
    Error get_fuel_per_parsec(double &output);
    Error get_type(SpaceshipType &output);
    Error get_x(double &output);
    Error get_y(double &output);

    Error set_fuel_amount(double new_fuel_amount);
    Error set_fuel_per_parsec(double new_fuel_per_parsec);
    Error set_type(SpaceshipType new_type);
    Error set_x(double new_x);
    Error set_y(double new_y);

    Error update_fuel_amount(double update_value_fuel_amount);
    Error update_x(double update_value_x);
    Error update_y(double update_value_y);

    bool operator||(Spaceship other_spaceship);
    bool operator&&(Spaceship other_spaceship);
    bool operator==(Spaceship other_spaceship);

    Spaceship& operator++();
    Spaceship& operator--();

};

ostream& operator<<(ostream &out, Spaceship &s);
istream& operator>>(istream &in, Spaceship &s);

bool operator>(Star star, Spaceship Spaceship);