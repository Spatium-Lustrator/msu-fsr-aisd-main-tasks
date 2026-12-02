#include "dino_pen.hpp"

using std::cout;

DinoPen::DinoPen() {

    count_of_dinos = 0;

};

DinoPen::~DinoPen() {

    cout << "DinoPen destructor";
    
};

void DinoPen::update_count_of_dinos(int count_to_update) {

    count_of_dinos += count_to_update;

};

int DinoPen::get_count_of_dinos() {

    return count_of_dinos;

};

HarmlessDinoPen::HarmlessDinoPen() {
    
    pen_opened_for_visiting = 0;

};

void HarmlessDinoPen::open_pen_for_visiting() {

    pen_opened_for_visiting = 1;

};

void HarmlessDinoPen::close_pen_for_visiting() {

    pen_opened_for_visiting = 0;
};

HarmfulDinoPen::HarmfulDinoPen() {

    fence_electrecuted = 1;

};

bool HarmfulDinoPen::get_fence_status() {

    return fence_electrecuted;

};

void HarmfulDinoPen::raise_electric_fence() {

    fence_electrecuted = 1;

}

void HarmfulDinoPen::remove_electric_fence() {

    fence_electrecuted = 0;

};

void HarmfulDinoPen::show_warning_about_fence(ostream &out) {

    if (this->get_fence_status()) {
        out << "THE FENCE IS UNDER VOLTAGE! DO NOT TOUCH OR YOU WILL DIE!" << endl;
    } else {
        out << "Fence is not under voltage and you can touch it, but PLEASE DO NOT" << endl;
    }

};

HarmfulFlyingDinoPen::HarmfulFlyingDinoPen() {

    dome_electrecuted = 1;
    HarmfulDinoPen::raise_electric_fence();

};

bool HarmfulFlyingDinoPen::get_dome_status() {

    return dome_electrecuted;

};

void HarmfulFlyingDinoPen::show_warning_for_nearest_aircrafts(ostream &out) {
    
    if (this->get_dome_status()) {
        out << "PLEASE BE CAREFUL! Guidance systems may malfunction in the vicinity of the pen!" << endl;
    } else {
        out << "The airspace is free (but please do not collide with dome)" << endl;
    }

};

void HarmfulFlyingDinoPen::raise_electric_fence() {

    dome_electrecuted = 1;
    HarmfulDinoPen::raise_electric_fence();

};

void HarmfulFlyingDinoPen::remove_electric_fence() {

    dome_electrecuted = 0;
    HarmfulDinoPen::remove_electric_fence();

};


