#include <iostream>
#include <cmath>

// #define eps 10e-6

using namespace std;

class Colour {

protected: 

    double col[4];

    static const double eps;

public:

    virtual bool is_black() {return 0;}

    Colour() {

        col[0] = 0.0;
        col[1] = 0.0;
        col[2] = 0.0;
        col[3] = 0.0;
    }

    Colour(double p0, double p1, double p2, double p3) {
        
        col[0] = p0;
        col[1] = p1;
        col[2] = p2;
        col[3] = p3;

    };

    Colour operator+(const Colour &c) {

        double new_p0 = (col[0] + c.col[0] <= 1.0) ? col[0] + c.col[0]: 1.0;
        double new_p1 = (col[1] + c.col[1] <= 1.0) ? col[1] + c.col[1]: 1.0;
        double new_p2 = (col[2] + c.col[2] <= 1.0) ? col[2] + c.col[2]: 1.0;
        double new_p3 = (col[3] + c.col[3] <= 1.0) ? col[3] + c.col[3]: 1.0;
        
        Colour c1(new_p0, new_p1, new_p2, new_p3);
        return c1;
    }

    double get_p0() {return col[0];}
    double get_p1() {return col[1];}
    double get_p2() {return col[2];}
    double get_p3() {return col[3];}

    // void set_eps(double eps) {eps = 10e-6;}
    void set_p0(double new_p0) {col[0] = new_p0;}
    void set_p1(double new_p1) {col[1] = new_p1;}
    void set_p2(double new_p2) {col[2] = new_p2;} // Йоханнеса итана
    void set_p3(double new_p3) {col[3] = new_p3;}


};

const double Colour::eps = 10e-6;

class RGB_a: public Colour {

public:

    RGB_a(double r, double g, double b, double a) {

        set_p0(r);
        set_p1(g);
        set_p2(b);
        set_p3(a);

    };

    virtual bool is_black() {
        return (get_p0() <= eps && get_p1() <= eps && get_p2() <= eps && get_p3() >= 1-eps);
    };

    double get_red() {return get_p0();}
    double get_green() {return get_p1();}
    double get_blue() {return get_p2();}
    double get_alpha() {return get_p3();}

    void set_red(double new_red) {set_p0(new_red);}
    void set_green(double new_green) { set_p1(new_green);}
    void set_blue(double new_blue) { set_p2(new_blue);}
    void set_alpha(double new_alpha) { set_p3(new_alpha);}


};

class CMYK: public Colour {

public:

    CMYK() {
       
        set_p0(0.0);
        set_p1(0.0);
        set_p2(0.0);
        set_p3(0.0);

    }

    CMYK(double c, double m, double y, double k) {
       
        set_p0(c);
        set_p1(m);
        set_p2(y);
        set_p3(k);

    }

    virtual bool is_black() {return get_p3() > 1 - eps;}

    virtual bool is_clear() {

        return (fabs(get_p3()) < eps) && ( (fabs(get_p0()-get_p1())<eps) || (fabs(get_p0()-get_p2())<eps) || (fabs(get_p1()-get_p2())<eps)); 

    } // warm синего net

    double get_cyan() {return get_p0();}
    double get_magenta() {return get_p1();}
    double get_yellow() {return get_p2();}
    double get_black() {return get_p3();}

    void set_cyan(double new_cyan) {set_p0(new_cyan);}
    void set_magenta(double new_magenta) {set_p1(new_magenta);}
    void set_yellow(double new_yellow) {set_p2(new_yellow);}
    void set_black(double new_black) {set_p3(new_black);} 

};

class warm_CMYK: public CMYK {

public:

    warm_CMYK(double m, double y) {\
        set_cyan(-1.0);
        set_magenta(m);
        set_yellow(y);
        set_black(-1.0);
    }

    virtual bool is_clear() {
        return (get_yellow() < eps && get_magenta() >= eps) || (get_yellow() >= eps && get_magenta() < eps);
    }

};

int main() {

    Colour *ptr = new CMYK(0.2, 0.3, 0.4, 1.0);
    cout << ptr->is_black() << endl; // 1
    delete ptr;
    
    ptr = new RGB_a(0.4, 0.9, 0.7, 0.3);
    cout << ptr->is_black() << endl; // 0
    delete ptr;

    CMYK *ptr1 = new warm_CMYK(0.4, 0.2);
    cout << ptr1->is_clear() << endl; // 1
    delete ptr1;

    ptr = new Colour(0.2, 0.2, 0.8, 0.2);
    ptr1 = new CMYK(0.3, 0.3, 0.3, 0.3);

    Colour ptr3 = *ptr + *ptr1;
    cout << ptr3.get_p0() << endl << ptr3.get_p1() << endl << ptr3.get_p2() << endl << ptr3.get_p3() << endl;


    return 0;
}