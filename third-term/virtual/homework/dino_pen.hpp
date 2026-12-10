#include <iostream>

using namespace std;

class DinoPen {

private: 

    int count_of_dinos; 

public:

    DinoPen();

    virtual ~DinoPen() = default;

    void update_count_of_dinos(int count_to_update);

    int get_count_of_dinos();

    virtual void raise_electric_fence() = 0;

    virtual void remove_electric_fence() = 0;

};

class HarmlessDinoPen: public DinoPen {

private:

    bool pen_opened_for_visiting;

public: 

    HarmlessDinoPen();

    ~HarmlessDinoPen() override;

    void open_pen_for_visiting();

    void close_pen_for_visiting();


};

class HarmfulDinoPen: public DinoPen {

private: 

    bool fence_electrecuted;

public:

    HarmfulDinoPen();

    ~HarmfulDinoPen() override;

    bool get_fence_status();
    
    void show_warning_about_fence(ostream &out);

    void raise_electric_fence() override;

    void remove_electric_fence() override;

};

class HarmfulFlyingDinoPen: public HarmfulDinoPen {

private:

    bool dome_electrecuted;

public:

    HarmfulFlyingDinoPen();

    ~HarmfulFlyingDinoPen();

    bool get_dome_status();

    void show_warning_for_nearest_aircrafts(ostream &out);

    void raise_electric_fence() override;

    void remove_electric_fence() override;
    

};