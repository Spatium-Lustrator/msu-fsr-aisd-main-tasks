class Humanoid {

private:

    int age;

    bool functioning;

public:

    Humanoid();

    ~Humanoid();

    void get_older();

    virtual void come_to_the_world();

    virtual void leave_the_world();

};

class Diplomat: Humanoid {
    
private:
    
    int count_of_known_languages;

    bool allowed_to_be_present_at_imperial_meetings;

public:

    Diplomat();

    ~Diplomat();

    void give_a_speech();

    void set_count_of_languages(int count);

    void set_status_of_allowance_at_meetings(bool status);

    int get_count_of_languages();

    void come_to_the_world() override;

    void leave_the_world() override;

};

class Droid {

private:

    bool id_in_official_imperial_register;


public:

    Droid();

    ~Droid();

    void sign_in_official_imperial_register();

    void sign_out_of_official_imperial_register();

    virtual void do_preprogrammed_job();

};


class ProtocolDroid:  Diplomat, Droid {

private:


public:

    void complain();

    void do_preprogrammed_job() override;

};

class WeaponUserUnit {

private:

    int weapon_damage;

    int remaining_number_of_shots;

    int magazine_size;

public:

    WeaponUserUnit();

    WeaponUserUnit(int damage, int max_number_of_shots);

    ~WeaponUserUnit();

    virtual void deal_damage();

    void reload();

    int get_damage();

};

class BattleDroid: Humanoid, Droid, WeaponUserUnit {

private:
    
    int health;

    int shield_points;

    int melee_damage;

public:

    BattleDroid();

    BattleDroid(int hp, int sp, int md);

    ~BattleDroid();

    void order_to_surrender();

    void deal_damage() override;

    void do_preprogrammed_job() override;

    void come_to_the_world() override;

    void leave_the_world() override;


};
