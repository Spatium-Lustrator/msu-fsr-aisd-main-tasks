#include <iostream>
#include <sstream>
#include "galaxy.hpp"

void f(ostream &cout, int s) {
    cout << "int";
}

void f(ostream &cout, double s) {
    cout << "double";
} // приоритет 3


int main() {

    Star sun(1.0, 4.6, 1.0, 0.0, 0.0, YELLOW);
    Star sirius(2.0, 0.25, 25.0, 8.6, 0.0, WHITE);
    
    Star casted_star;

    Planet earth(1.0, 1.0, 1.0, 0.0, OCEAN, SUB_EARTH);
    Planet jupiter(317.8, 11.2, 5.2, 0.0, GAS_GIGANT, GIANT_PLANET);

    Spaceship cargo(50.0, 5.0, 0.0, 0.0, CARGO);
    Spaceship battleship(10.0, 2.0, 1.0, 1.0, BATTLESHIP);

    double sirius_luminosity;

    cout << "--- Star ---" << endl;
    // sun << cout;
    // cout << endl;
    // sirius << cout;
    // cout << endl;
    cout << sun << endl << sirius << endl;

    cout << "sun < sirius: " << (sun < sirius) << endl;
    cout << "sun > sirius: " << (sun > sirius) << endl;

    sun /=  2.0;
    // sun << cout;
    // cout << endl;
    // cout << "sun after /";
    // sun << cout;
    // cout << endl;
    cout << sun << endl << "sun after /" << endl;

    ++sun;
    // cout << "sun after ++ (color): ";
    // sun << cout;
    // cout << endl;
    // --sun;
    // --sun;
    // cout << "sun after two -- (color): ";
    // sun << cout;
    // cout << endl;
    cout << "sun after ++ (color): " << sun << endl;
    --sun;
    --sun;
    cout << "sun after two -- (color): " << sun << endl;

    istringstream star_input("3.5 -1.5 0.4");
    // sun >> star_input;      
    // sun << cout;
    // cout << endl;
    star_input >> sun;
    cout << sun << endl;

    cout << "--- Planet ---" << endl;
    // earth << cout;
    // cout << endl;
    // cout << "earth < jupiter: " << (earth < jupiter) << endl;
    cout << earth << endl << "earth < jupiter: " << (earth < jupiter) << endl;

    ++earth;
    // cout << "earth after ++ (size): ";
    // earth << cout;
    // cout << endl;
    cout << "earth after ++ (size): " << earth << endl;

    istringstream planet_input("7.0 8.0");
    // earth >> planet_input;
    // earth << cout;
    // cout << endl;
    planet_input >> earth;
    cout << earth << endl;

    cout << "--- Spaceship ---" << endl;
    // cargo << cout;
    cout << cargo << endl;
    cout << "cargo || battleship: " << (cargo || battleship) << endl;
    cout << "cargo && battleship: " << (cargo && battleship) << endl;
    cout << "cargo == battleship: " << (cargo == battleship) << endl;

    istringstream ship_input("4.0 3.0");
    // cargo >> ship_input;      
    // cargo << cout;
    // cout << endl;
    ship_input >> cargo;
    cout << cargo << endl;

    cout << "--- Star > Spaceship ---" << endl;
    cout << "sirius > cargo: " << (sirius > cargo) << endl;

    cout << "--- Conversions ---" << endl;
    // sirius_luminosity = static_cast<double>(sirius);
    sirius_luminosity = sirius;
    cout << "double(sirius) = " << sirius_luminosity << endl;

    casted_star = static_cast<Star>(jupiter);
    cout << "casted star:" << casted_star << endl;

    f(cout, sirius);

    return 0;
}