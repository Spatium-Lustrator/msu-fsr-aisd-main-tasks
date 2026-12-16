#include <fstream>
#include <iostream>

template <class DataType>
class JustArray{

private:

    int size_max;
    int size_current;

    DataType *data;

public:

    explicit JustArray(int n) {

        data = new DataType[n];

        size_max = n;
        size_current = 0;

    };
    
    ~JustArray() {

        delete[] data;

    };

    JustArray(const JustArray<DataType> &source_array) {

        int i;

        data = new DataType[source_array.size_max];

        size_max = source_array.size_max;
        size_current = source_array.size_current;

        for (i=0; i<size_current; i++) data[i] = source_array.data[i];

    };

    JustArray(JustArray<DataType> &&source_array) {

        int i;

        data = new DataType[source_array.size_max];

        size_max = source_array.size_max;
        size_current = source_array.size_current;

        for (i=0; i<size_current; i++) data[i] = source_array.data[i];
        
        source_array.data = nullptr;
        source_array.size_current = 0;
        source_array.size_max = 0;

    };

    const JustArray<DataType>& operator=(const JustArray<DataType> &array_second) {
        
        int i;

        DataType *data_copied = new DataType[array_second.size_max];

        delete[] data;

        size_current = array_second.size_current;
        size_max = array_second.size_max;

        for (i=0; i<array_second.size_current; i++) data_copied[i] = array_second.data[i];

        data = data_copied;

        return *this;

    };

    const JustArray<DataType>& operator=(JustArray<DataType> &&array_second) {

        int i;

        DataType *data_copied = new DataType[array_second.size_max];

        delete[] data;

        size_current = array_second.size_current;
        size_max = array_second.size_max;

        for (i=0; i<array_second.size_current; i++) data_copied[i] = array_second.data[i];

        data = data_copied;

        array_second.data = nullptr;
        array_second.size_current = 0;
        array_second.size_max = 0;

        return *this;

    };

    DataType& operator[ ](int i) {

        return data[i];

    };

    void swap(int i, int j) {

        DataType tmp = data[i];

        data[i] = data[j];
        data[j] = tmp;

    };

    void resize(int n) {

        int i;

        DataType *data_resized = new DataType[n];

        for (i=0; i<(n > size_current ? size_current: n); i++) data_resized[i] = data[i];

        delete[] data;

        data = data_resized;
        size_current = (n > size_current ? size_current: n);
        size_max = n;

    };

    int get_size_current() const {

        return size_current;

    };

    int get_size_max() const {

        return size_max;

    };

    void size_up() {

        size_current++;

    }

};

template <class DataType>
std::istream& operator>>(std::istream &in, JustArray<DataType> &array) {

    DataType tmp;

    // int i = 0;

    // while (in >> tmp && i < array.get_size_max()) array[++i] = tmp;

    if (array.get_size_current() < array.get_size_max()) {
        
        // in >> array[array.get_size_current()];
        in >> tmp;

        array[array.get_size_current()] = tmp;
        array.size_up();
    
    }

    return in;

};

template <class DataType>
std::ostream& operator<<(std::ostream &out, JustArray<DataType> &array) {

    int i;

    for (i=0;  i<array.get_size_current(); i++) out << array[i];

    out << std::endl;

    return out;

};

class RGB {

private:

    int R;
    int G;
    int B;

public:

    RGB() {

        R = 0;
        G = 0;
        B = 0;

    };

    RGB(int value_R, int value_G, int value_B) {

        R = value_R % 256;
        G = value_G % 256;
        B = value_B % 256;

    };

    int get_R() const { return R; };
    int get_G() const { return G; };
    int get_B() const { return B; };

    void set_R(int new_value_R) { R = new_value_R % 256; };
    void set_G(int new_value_G) { G = new_value_G % 256; };
    void set_B(int new_value_B) { B = new_value_B % 256; };

    int get_sum() {return R+G+B; }


};

std::istream& operator>>(std::istream &in, RGB &color) {

    int r,g,b;

    in >> r >> g >> b;

    color.set_R(r);
    color.set_G(g);
    color.set_B(b);

    return in;

};

std::ostream& operator<<(std::ostream &out, const RGB &color) {

    out << color.get_R() << " " << color.get_G() << " " << color.get_B() << "| ";

    return out;

};

template <class Container, class Comparator>
void bubble_sort(Container &container, Comparator comparator) {

    int i, j;

    bool flag = true;

    for (i=0; i<container.get_size_current() && flag; i++) {

        flag = false;

        for (j=0; j<container.get_size_current() - i - 1; j++) {

            if (comparator(container[j], container[j+1])) {

                container.swap(j, j+1);
                flag = true;
            
            }


        }


    }



}