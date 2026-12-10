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

    friend std::ostream& operator<<(std::ostream &out, Heap<DataType> &heap) {

        int i;

        if (heap.current_size > 0) {
            
            for (i=0; i<heap.current_size-1; i++) { out << heap.data[i] << " "; }
            out<<heap.data[i];

        } else {

            out << "-1";

        }

        return out;
    }

};

//template <class DataType>
//std::ostream& operator<<(std::ostream &out, Heap<DataType> &heap);

template <class DataType>
Heap<DataType>::Heap(int max_size_value) {

    max_size = max_size_value;
    current_size = 0;

    data = new DataType[max_size_value];

};

template <class DataType>
Heap<DataType>::~Heap() {

    delete[] data;

};

template <class DataType>
void Heap<DataType>::swap(int index_first, int index_second) {

    DataType tmp = data[index_first];

    data[index_first] = data[index_second];
    data[index_second] = tmp;

};

template <class DataType>
void Heap<DataType>::sift_up(int index) {

    while (index != 0 && data[(index-1)/2] > data[index]) {

        swap(index, (index-1)/2);
        
        index = (index-1)/2;

    }

};

template <class DataType>
void Heap<DataType>::sift_down(int index) {

    int left = 2*index+1, right = 2*index+2;
    int least = index;

    if (left < current_size && data[left] < data[least]) {
        least = left;
    }


    if (right < current_size && data[right] < data[least]) {
        least = right;
    }

    if (least != index) {
        swap(index, least);
        sift_down(least);
    }

};

template <class DataType>
int Heap<DataType>::insert(DataType value) {

    if (current_size < max_size) {
        
        data[current_size] = value;
        
        sift_up(current_size);
       
        current_size++;

        return 0;

    }

    return -1;

};

template <class DataType>
DataType Heap<DataType>::view() {

    if (current_size > 0) return data[0];

    return 0;

};

template <class DataType>
DataType Heap<DataType>::extract() {

    DataType tmp = 0;

    if (current_size > 0) {

        tmp = data[0];
        data[0] = data[current_size-1];

        current_size--;

        sift_down(0);

    }

    return tmp;

};

template <class DataType>
void Heap<DataType>::clear() {current_size = 0;};

// template <class DataType>
// std::ostream& operator<<(std::ostream &out, Heap<DataType> &heap) {

//     int i;

//     if (heap.current_size > 0) {
        
//         for (i=0; i<heap.current_size; i++) { out << heap.data[i] << " "; }

//     } else {

//         out << "-1\n";

//     }

//     return out;

// };

class Complex {

private:

    double real;
    double imaginary;

public:

    Complex() {
        real = 0;
        imaginary = 0;
    }

    Complex(double r, double im) {
        real = r;
        imaginary = im;
    };

    double get_real() {
        return real;
    }

    double get_im() {
        return imaginary;
    }

    bool operator>(Complex c2) {
        return this->real > c2.real;
    }

    bool operator<(Complex c2) {
        return this->real < c2.real;
    }

    friend class Heap<Complex>;

};

template <>
class Heap<Complex>{

private:

    int current_size;

    int max_size;

    Complex *data;

    void swap(int index_first, int index_second) {
        Complex tmp = data[index_first];

        data[index_first] = data[index_second];
        data[index_second] = tmp;
    };
    
    void sift_up(int index) {

        while (index != 0 && data[(index-1)/2] > data[index]) {

            swap(index, (index-1)/2);
            
            index = (index-1)/2;
        }

    };

    void sift_down(int index) {        

        int left = 2*index+1, right = 2*index+2;
        int least = index;

        if (left < current_size && data[left] < data[least]) {
            least = left;
        }


        if (right < current_size && data[right] < data[least]) {
            least = right;
        }

        if (least != index) {
            swap(index, least);
            sift_down(least);
        }

    };

public:

    Heap(int max_size_value) {

        max_size = max_size_value;
        current_size = 0;

        data = new Complex[max_size_value];

};

    ~Heap() {
        delete[] data;
    };

    int insert(Complex value) {

        if (current_size < max_size) {
            
            data[current_size] = value;
            
            sift_up(current_size);
        
            current_size++;

            return 0;

        }

        return -1;

};

    Complex view() {

        Complex c;

        if (current_size > 0) return data[0];

        return c;

    };


    Complex extract() {

        Complex tmp;

        if (current_size > 0) {

            tmp = data[0];
            data[0] = data[current_size-1];

            current_size--;

            sift_down(0);

        }

        return tmp;

    };

    void clear() {current_size = 0;};
    
    friend std::ostream& operator<<(std::ostream &out, Heap<Complex> &heap) {

        int i;

        if (heap.current_size > 0) {
            
            for (i=0; i<heap.current_size-1; i++) { out << "R" << heap.data[i].get_real() << " Im" << heap.data[i].get_im() << "| "; }
            out << "R" << heap.data[i].get_real() << "Im" << heap.data[i].get_im();

        } else {

            out << "-1";

        }

        return out;
    }

};

//template <class DataType>
//std::ostream& operator<<(std::ostream &out, Heap<DataType> &heap);

// template <class Complex>
// Heap<Complex>::Heap(int max_size_value) {

//     max_size = max_size_value;
//     current_size = 0;

//     data = new Complex[max_size_value];

// };

// template <class Complex>
// Heap<Complex>::~Heap() {

//     delete[] data;

// };

// template <class Complex>
// void Heap<Complex>::swap(int index_first, int index_second) {

//     Complex tmp = data[index_first];

//     data[index_first] = data[index_second];
//     data[index_second] = tmp;

// };

// template <class Complex>
// void Heap<Complex>::sift_up(int index) {

//     while (index != 0 && data[(index-1)/2] > data[index]) {

//         swap(index, (index-1)/2);
        
//         index = (index-1)/2;

//     }

// };

// template <class Complex>
// void Heap<Complex>::sift_down(int index) {

//     int left = 2*index+1, right = 2*index+2;
//     int least = index;

//     if (left < current_size && data[left] < data[least]) {
//         least = left;
//     }


//     if (right < current_size && data[right] < data[least]) {
//         least = right;
//     }

//     if (least != index) {
//         swap(index, least);
//         sift_down(least);
//     }

// };

// template <class Complex>
// int Heap<Complex>::insert(Complex value) {

//     if (current_size < max_size) {
        
//         data[current_size] = value;
        
//         sift_up(current_size);
       
//         current_size++;

//         return 0;

//     }

//     return -1;

// };

// template <class Complex>
// Complex Heap<Complex>::view() {

//     if (current_size > 0) return data[0];

//     return 0;

// };

// template <class Complex>
// Complex Heap<Complex>::extract() {

//     DataType tmp = 0;

//     if (current_size > 0) {

//         tmp = data[0];
//         data[0] = data[current_size-1];

//         current_size--;

//         sift_down(0);

//     }

//     return tmp;

// };

// template <class Complex>
// void Heap<Complex>::clear() {current_size = 0;};
