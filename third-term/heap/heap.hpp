#include <iostream>

template <class DataType>
class Heap {

private:

    int current_size;
    int max_size;

    DataType *data;

    void swap(int index_first, int index_second);
    
    void sift_up(int index);

    void sift_down(int index);

public:

    Heap(int max_size_value);

    ~Heap();

    int insert(DataType value);

    DataType view();

    DataType extract();

    void clear();

};

template <class DataType>
std::ostream& operator<<(std::ostream &out, Heap<DataType> &heap);