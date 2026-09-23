#include <iostream>
#include <stdio.h>
#include <fstream>

enum Errors {OK, OUT_OF_BOUNDS, EMPTY, NOT_EMPTY};

enum Commands {PUSH, POP, SHOW};

enum InitStart {INIT_START};

using namespace std;

class Queue {

    private:
        int size;
        int capacity;
        int *array;
        int start;

    public:

        void init(int capacity_init=42) {

            size = 0;
            start = INIT_START;
            capacity = capacity_init;
            array = new int[capacity_init];

        }

        int get_size(int &output) { 
            
            output = size;

            return OK; 
        }
        
        int is_queue_empty(int &output) {
            

            if (size == 0) output = EMPTY;

            if (size < 0) output = OUT_OF_BOUNDS;

            if (size > 0) output = NOT_EMPTY;

            return OK;
                    
        }


        int push(int value=42) {

            if (size >= capacity) return OUT_OF_BOUNDS;

            array[(start + size) % capacity] = value;
            size = size + 1;

            return OK;

        }

        int pop(int &output) {

            int is_empty_result;

            is_queue_empty(is_empty_result);

            if (is_empty_result != NOT_EMPTY) return is_empty_result;

            output = array[start];
            start = (start + 1) % capacity;
            size = size - 1;

            return OK;
        }


        int show() {

            int is_empty_res;
            int i;

            is_queue_empty(is_empty_res);

            if (is_empty_res != NOT_EMPTY) return EMPTY;

            printf("|");

            for (i=0; i<size; i++) printf(" %d", array[(start + i) % capacity]);

            printf("\n");

            return OK;
        }


};


int main(int argc, char** argv) {
    
    int command, argument;
    int res, err; 
    int capacity;

    Queue q;

    ifstream inFile("tests/inputs/1.txt");

    if(!inFile.is_open()) cerr << "Pupupupu";

    inFile >> capacity;

    q.init(capacity);

    while (inFile >> command) {

        switch (command) {
            case PUSH:
                inFile >> argument;
                err = q.push(argument);
                if (err != OK) printf("-1\n");
                break;

            case POP:
                err = q.pop(res);
                if (err != OK) {
                    printf("-1\n");
                } else {
                    printf("%d\n", res);
                }
                break;

            case SHOW:
                err = q.show();
                if (err == EMPTY) printf("-1\n");
                break;
            
            default:
                break;
        }
    }

    return 0;
}