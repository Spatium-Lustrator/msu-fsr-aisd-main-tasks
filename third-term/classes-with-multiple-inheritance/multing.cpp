#include <iostream>
#include "multinh.hpp"

using namespace std;

Humanoid::Humanoid() {

    age = 0;
    functioning = false;

};

Humanoid::~Humanoid() { cout << "Humanoid destructor" << endl; };

void Humanoid::get_older() { age++; };

Diplomat::Diplomat() {

    count_of_known_languages = 0;   

    allowed_to_be_present_at_imperial_meetings = false;

};

Diplomat::~Diplomat() { cout << "Diplomat destructor" << endl; };

void Diplomat::set_count_of_languages(int count) { count_of_known_languages = count; };

void Diplomat::set_status_of_allowance_at_meetings(bool status) { allowed_to_be_present_at_imperial_meetings = status; };

int Diplomat::get_count_of_languages() { return count_of_known_languages; };

void Diplomat::give_a_speech() { cout << "wow, smb need to do smth with this" << endl; };

void Diplomat::come_to_the_world() {cout << "new diplomat to senate!" << endl; };

void Diplomat::leave_the_world() { cout << "diplomat, who knew over " << count_of_known_languages << "languages left"; };

Droid::Droid() { id_in_official_imperial_register = false; };

Droid::~Droid() { cout << "Droid destructor" << endl; };

void Droid::sign_in_official_imperial_register() { id_in_official_imperial_register = true; };

void Droid::sign_out_of_official_imperial_register() { id_in_official_imperial_register = false; };

void ProtocolDroid::complain() {cout << "We seem to be made to suffer. It's our lot in life" << endl; };

void ProtocolDroid::do_preprogrammed_job() {cout << "I am familiar with more than" << get_count_of_languages() << "forms of communication"; };

WeaponUserUnit::WeaponUserUnit() {

    weapon_damage = 0;
    remaining_number_of_shots = 0;
    magazine_size = 0;

};

WeaponUserUnit::WeaponUserUnit(int damage, int max_number_of_shots) {

    weapon_damage = damage;
    remaining_number_of_shots = 0;
    magazine_size = max_number_of_shots;

};

WeaponUserUnit::~WeaponUserUnit() { cout << "WeaponUserUnit destructor" << endl; };

void WeaponUserUnit::reload() { remaining_number_of_shots = magazine_size; };

int WeaponUserUnit::get_damage() { return weapon_damage; };

BattleDroid::BattleDroid() {

    health = 0;
    shield_points = 0;
    melee_damage = 0;

};

BattleDroid::BattleDroid(int hp, int sp, int md) {

    health = hp;
    shield_points = sp;
    melee_damage = md;

};

void BattleDroid::order_to_surrender() { cout << "ORDER: SURRENDER!" << endl; };

void BattleDroid::deal_damage() {cout << "ACTION: DEALING DAMAGE. [" << get_damage() << "damage was dealt]" << endl;}

void BattleDroid::do_preprogrammed_job() {cout << "ACTION: F.I.G.H.T. [" << melee_damage << "damage was dealt]" << endl;}

void BattleDroid::come_to_the_world() {cout << "new battledroidn arrived" << endl;}

void BattleDroid::leave_the_world() {cout << "ACTION: SELF DESTRUCTION. [" << get_damage()*10 + melee_damage << "damage was dealt]" << endl;}

