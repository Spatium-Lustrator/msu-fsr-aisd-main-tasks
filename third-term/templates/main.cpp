#include "set.hpp"
#include <iostream>
#include <algorithm>

using namespace std;

struct FunctorStruct{

    void operator() (int &c) {cout << c << " ";}

};


int main(int argc, char** argv) {

    CustomSet<int> s;
    
    s.insert(42);
    s.insert(73);
    s.insert(67);
    s.insert(7);

    for_each(s.begin(), s.end(), FunctorStruct());
    cout << endl;

    for_each(lower_bound(s.begin(), s.end(), 41), s.end(), FunctorStruct());
    cout << endl;

    for_each(s.begin(),  upper_bound(s.begin(), s.end(), 72), FunctorStruct());
    cout << endl;


    // std::cout << s.count(42) << std::endl;

    // s.erase(42);

    // std::cout << s.count(42) << std::endl;
    
    
    // CustomIterator<int> i = s.find(42);

    // for (; i != s.end(); ++i) {
    //     std::cout << *i << std::endl;
    // }


    return 0;

}