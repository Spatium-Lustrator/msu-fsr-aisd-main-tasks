#include <iostream>

#include "temp_prac.hpp"

class ComparatorFirst {

public:

    bool operator() (RGB &color_first, RGB &color_second) { return color_first.get_sum() > color_second.get_sum(); }

};

class ComparatorSecond {

public:

    bool operator() (RGB &color_first, RGB &color_second) { return color_first.get_R() > color_second.get_R(); }

};

class ComparatorThird {

public:

    bool operator() (int num_first, int num_second) { return num_first % 10 >= num_second % 10; }

};


int main(int argc, char** argv) {

    int i, n;

    JustArray<RGB> rgb_arr(7);
    JustArray<int> int_arr(4);

    std::cin >> n;
    for (i=0; i<n; i++) { std::cin >> rgb_arr; }

    std::cin >> n;
    for (i=0; i<n; i++) { std::cin >> int_arr;; }

    std::cout << rgb_arr;

    bubble_sort(rgb_arr, ComparatorFirst());
    std::cout << rgb_arr;

    bubble_sort(rgb_arr, ComparatorSecond());
    std::cout << rgb_arr;

    std::cout << int_arr;

    bubble_sort(int_arr, ComparatorThird());
    std::cout << int_arr;


    return 0;
}