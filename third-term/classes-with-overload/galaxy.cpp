#include "galaxy.hpp"

#include <cmath>

Star::Star() {

    mass = 0.0; 
    age = 0.0;
    luminosity = 0.0;
    
    x = 0.0;
    y = 0.0;
    
    color = RED;
};

Star::Star(double init_mass, double init_age, double init_luminosity, double init_x, double init_y, StarColor init_color) {

    mass = init_mass; 
    age = init_age;
    luminosity = init_luminosity;
    
    x = init_x;
    y = init_y;
    
    color = init_color;
};

Error Star::get_mass(double &output) {
    output = mass;
    return OK;
};

Error Star::get_age(double &output) {
    output = age;
    return OK;
};

Error Star::get_luminosity(double &output) {
    output = luminosity;
    return OK;
};

Error Star::get_x(double &output) {
    output = x;
    return OK;
};

Error Star::get_y(double &output) {
    output = y;
    return OK;
};

Error Star::get_color(StarColor &output) {
    output = color;
    return OK;
};


Error Star::set_mass(double new_mass) {
    mass = new_mass;
    return OK;
};

Error Star::set_age(double new_age) {
    age = new_age;
    return OK;
};

Error Star::set_luminosity(double new_luminosity) {
    luminosity = new_luminosity;
    return OK;
};

Error Star::set_x(double new_x) {
    x = new_x;
    return OK;
};

Error Star::set_y(double new_y) {
    y = new_y;
    return OK;
};

Error Star::set_color(StarColor new_color) {
    color = new_color;
    return OK;
};


Error Star::update_mass(double update_value_mass) {
    mass += update_value_mass;
    return OK;
};

Error Star::update_age(double update_value_age) {
    age += update_value_age;
    return OK;
};

Error Star::update_luminosity(double update_value_luminosity) {
    luminosity += update_value_luminosity;
    return OK;
};

Error Star::update_x(double update_value_x) {
    x += update_value_x;
    return OK;
};
Error Star::update_y(double update_value_y) {
    y += update_value_y;
    return OK;
};

bool Star::operator<(Star other_star) {
    return this->luminosity < other_star.luminosity;
};

bool Star::operator>(Star other_star) {
    return this->luminosity > other_star.luminosity;
};

Star& Star::operator/=(double value) {


    if (fabs(value) >= 1e-6) {
        mass /= value;
        luminosity /= value;
        age /= value;
    } 

    return *this;

};

Star& Star::operator++() {

    color = static_cast<StarColor>((color + 1) % 4);
    return *this;
};

Star& Star::operator--() {

    color = static_cast<StarColor>((color > 0) ? color - 1: 3);
    return *this;
};

ostream& operator<<(ostream &out, Star &s) {

    double mass, age, luminosity;
    double x, y;

    StarColor color;

    s.get_mass(mass);
    s.get_age(age);
    s.get_luminosity(luminosity);

    s.get_x(x);
    s.get_y(y);

    s.get_color(color);

    out << "Mass: " << mass << " Age: " << age << " Luminosity: " << luminosity << " Color: " << color << " X: " << x << " Y: " << y;
    return out;
};

istream& operator>>(istream &in, Star &s) {
    
    double new_x, new_y, update_age;

    if (in >> new_x >> new_y >> update_age) {

        s.set_x(new_x);
        s.set_y(new_y);
        s.update_age(update_age);
    }

    return in;
};

Star::operator double() {
    
    return luminosity;

};

Star:: operator int() {
    return (int)age;
}

Planet::Planet() {

    mass = 0.0;
    radius = 0.0;

    x = 0.0;
    y = 0.0;

    type_composition = OCEAN;
    type_size = SUB_EARTH;

};

Planet::Planet(double init_mass, double init_radius, double init_x, double init_y, PlanetTypeByComposition init_type_composition, PlanetTypeBySize init_type_size) {

    mass = init_mass;
    radius = init_radius;

    x = init_x;
    y = init_y;

    type_composition = init_type_composition;
    type_size = init_type_size;

};

Error Planet::get_mass(double &output) {
    output = mass;
    return OK;
};

Error Planet::get_radius(double &output) {
    output = radius;
    return OK;
};

Error Planet::get_x(double &output) {
    output = x;
    return OK;
};

Error Planet::get_y(double &output) {
    output = y;
    return OK;
};

Error Planet::get_type_composition(PlanetTypeByComposition &output) {
    output = type_composition;
    return OK;
};

Error Planet::get_type_size(PlanetTypeBySize &output) {
    output = type_size;
    return OK;
};

Error Planet::set_mass(double new_mass) {
    mass = new_mass;
    return OK;
};

Error Planet::set_radius(double new_radius) {
    radius = new_radius;
    return OK;
};

Error Planet::set_x(double new_x) {
    x = new_x;
    return OK;
};

Error Planet::set_y(double new_y) {
    y = new_y;
    return OK;
};

Error Planet::set_type_composition(PlanetTypeByComposition new_type_composition) {
    type_composition = new_type_composition;
    return OK;
};

Error Planet::set_type_size(PlanetTypeBySize new_type_size) {
    type_size = new_type_size;
    return OK;
};


Error Planet::update_mass(double update_value_mass) {
    mass += update_value_mass;
    return OK;
};

Error Planet::update_radius(double update_value_radius) {
    radius += update_value_radius;
    return OK;
};

Error Planet::update_x(double update_value_x) {
    x += update_value_x;
    return OK;
};

Error Planet::update_y(double update_value_y) {
    y += update_value_y;
    return OK;
};


bool Planet::operator<(Planet other_planet) {
    return this->mass < other_planet.mass;
};

bool Planet::operator>(Planet other_planet) {
    return this->mass > other_planet.mass;
};

Planet& Planet::operator/(double value) {
    
    if (fabs(value) >= 1e-6) {
        mass /= value;
        radius /= value;
    } 

    return *this;
};


Planet& Planet::operator++() {
    
    type_size = static_cast<PlanetTypeBySize>((type_size + 1) % 7);
    return *this;

};

Planet& Planet::operator--() {

    type_size = static_cast<PlanetTypeBySize>((type_size > 0) ? type_size - 1: 6);
    return *this;

};

ostream& operator<<(ostream &out, Planet &p) {

    double mass, radius;
    double x, y;

    PlanetTypeByComposition type_composition;
    PlanetTypeBySize type_size;

    p.get_mass(mass);
    p.get_radius(radius);

    p.get_x(x);
    p.get_y(y);

    p.get_type_composition(type_composition);
    p.get_type_size(type_size);

    out << "Mass: " << mass << " Radius: " << radius << " Composition: " << type_composition << " Size: " << type_size << " X: " << x << " Y: " << y;
    return out;

};

istream& operator>>(istream &in, Planet &p) {

    double new_x, new_y;
    
    if (in >> new_x >> new_y) {
        
        p.set_x(new_x);
        p.set_y(new_y);

    }

    return in;

};

Planet::operator Star() {

    return Star(mass, 0.0, radius*3, x, y, RED);

}

Spaceship::Spaceship() {

    fuel_amount = 0.0;

    fuel_per_parsec = 100.0;

    x = 0.0;

    y = 0.0;

    type = CARGO;


};

Spaceship::Spaceship(double init_fuel_amount, double init_fuel_per_parsec, double init_x, double init_y, SpaceshipType init_type) {

    fuel_amount = init_fuel_amount;

    fuel_per_parsec = (init_fuel_per_parsec > 1e-6) ? init_fuel_per_parsec: 100.0;

    x = init_x;

    y = init_y;

    type = init_type;

};

Error Spaceship::get_fuel_amount(double &output) {
    output = fuel_amount;
    return OK;
};

Error Spaceship::get_fuel_per_parsec(double &output) {
    output = fuel_per_parsec;
    return OK;
};

Error Spaceship::get_type(SpaceshipType &output) {
    output = type;
    return OK;
};

Error Spaceship::get_x(double &output) {
    output = x;
    return OK;
};

Error Spaceship::get_y(double &output) {
    output = y;
    return OK;
};


Error Spaceship::set_fuel_amount(double new_fuel_amount) {
    fuel_amount = new_fuel_amount;
    return OK;
};

Error Spaceship::set_fuel_per_parsec(double new_fuel_per_parsec) {
    fuel_per_parsec = new_fuel_per_parsec;
    return OK;
};

Error Spaceship::set_type(SpaceshipType new_type) {
    type = new_type;
    return OK;
};

Error Spaceship::set_x(double new_x) {
    x = new_x;
    return OK;
};

Error Spaceship::set_y(double new_y) {
    y = new_y;
    return OK;
};


Error Spaceship::update_fuel_amount(double update_value_fuel_amount) {
    fuel_amount += update_value_fuel_amount;
    return OK;
};

Error Spaceship::update_x(double update_value_x) {
    x += update_value_x;
    return OK;
};

Error Spaceship::update_y(double update_value_y) {
    y += update_value_y;
    return OK;
};


bool Spaceship::operator||(Spaceship other_spaceship) {

    return (this->type == BATTLESHIP || other_spaceship.type == BATTLESHIP);

};

bool Spaceship::operator&&(Spaceship other_spaceship) {
    return (this->type == BATTLESHIP && other_spaceship.type == BATTLESHIP);
};

bool Spaceship::operator==(Spaceship other_spaceship) {
    return (this->type == other_spaceship.type);
};

Spaceship& Spaceship::operator++() {
    type = static_cast<SpaceshipType>((type + 1) % 4);
    return *this;
};
Spaceship& Spaceship::operator--() {
    type = static_cast<SpaceshipType>((type > 0) ? type - 1: 3);
    return *this;
};

ostream& operator<<(ostream &out, Spaceship &s) {

    double fuel_amount, fuel_per_parsec;
    double x, y;

    SpaceshipType type;

    s.get_fuel_amount(fuel_amount);
    s.get_fuel_per_parsec(fuel_per_parsec);

    s.get_x(x);
    s.get_y(y);

    s.get_type(type);

    out << "Fuel amount: " << fuel_amount << " Fuel per parsec: " << fuel_per_parsec << " Type: " << type << " X: " << x << " Y: " << y;
    return out;
};

istream& operator>>(istream& in, Spaceship &s) {

    double new_x, new_y;

    if (in >> new_x >> new_y) {
        s.set_x(new_x);
        s.set_y(new_y);
    }

    return in;

};

bool operator>(Star star, Spaceship spaceship) {

    double star_x, star_y;
    double spaceship_x, spaceship_y;
    double distance_star_spaceship;
    double spaceship_fuel, spaceship_fuel_per_parsec;

    star.get_x(star_x);
    star.get_y(star_y);

    spaceship.get_x(spaceship_x);
    spaceship.get_y(spaceship_y);

    spaceship.get_fuel_amount(spaceship_fuel);
    spaceship.get_fuel_per_parsec(spaceship_fuel_per_parsec);
    
    distance_star_spaceship = sqrt(pow(star_x - spaceship_x, 2) + pow(star_y - spaceship_y, 2));

    return distance_star_spaceship > (spaceship_fuel / spaceship_fuel_per_parsec);

};
