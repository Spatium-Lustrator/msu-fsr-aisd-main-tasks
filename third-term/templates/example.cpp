#include <list>
#include <algorithm>
#include <iostream>

class FunctorClass{

public:
    void operator() (char &c) {c++;}

};

struct FunctorStruct{

    void operator() (char &c) {c++;}

};


int main(int argc, char** argv) { 
    
    std::list<char> list;

    std::list<char>::iterator iter;

    

    
    
    list.insert(list.begin(), '5');
    list.insert(list.begin(), 'A');
    list.insert(list.begin(), 'b');

    std::for_each(list.begin(), list.end(), FunctorStruct());

    for (iter = list.begin(); iter != list.end(); iter ++) std::cout << *iter << " ";
    std::cout << std::endl;
    
    std::for_each(list.begin(), list.end(), FunctorClass());

    for (iter = list.begin(); iter != list.end(); iter ++) std::cout << *iter << " ";
    std::cout << std::endl;

    std::for_each(list.begin(), list.end(), [](char &c){c++; return;});

    for (iter = list.begin(); iter != list.end(); iter ++) std::cout << *iter << " ";
    std::cout << std::endl;


    return 0;
}