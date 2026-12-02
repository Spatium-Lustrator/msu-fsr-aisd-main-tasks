#include <fstream>
#include "heap.hpp"

using namespace std;

enum Commands {INSERT, EXTRACT, SHOW};

int main(int argc, char** argv) {

    int command, value;
    int max_size;

    int result;

    string test_number = argv[1];
    string file_name_begin = "/home/toma/msu-fsr-aisd-main-tasks/third-term/heap/tests/";
    string file_name_inputs = "inputs/", file_name_outputs = "outputs-program/";
    string file_extension = ".txt";

    ifstream inFile(file_name_begin + file_name_inputs + test_number + file_extension);
    ofstream outFile(file_name_begin + file_name_outputs + test_number + file_extension);

    inFile >> max_size;

    Heap<int> heap(max_size);

    while (inFile >> command) {
        
        switch (command) {
            
            case INSERT:
            
            inFile >> value;
            
            result = heap.insert(value);

                if (result != 0) outFile << "-1" << endl;

                break;

            case EXTRACT:

                result = heap.extract();

                outFile << ((result) ? result: -1) << endl;

                break;

            case SHOW:
                outFile << heap << endl;
                
                break;

            default:
                
                break;
        }
    }


    return 0;
}