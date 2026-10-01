#include <iostream>
#include <stdio.h>
#include <fstream>

enum Errors {OK, OUT_OF_BOUNDS, EMPTY, NOT_EMPTY, INVALID_ARGUMENT};

enum Commands {PUSH, POP, SHOW, IS_EMPTY};

enum WeekDays {Monday, Tuesday, Wednesday, Thursday, Friday, Saturday, Sunday};

using namespace std;

class Queue {

    private:
        int size;
        int capacity;
        WeekDays *array;
        int start;
        

    public:  

        void init(int capacity_init=42) {

            size = 0;
            start = 0;
            capacity = capacity_init;
            array = new WeekDays[capacity_init];

        }

        int get_size(int &output) { 
            
            output = size;

            return OK; 
        }
        
        int is_queue_empty(int &output) {
            

            if (size == 0) {
                output = EMPTY;

            } else if (size < 0) {

                output = OUT_OF_BOUNDS;
                return OUT_OF_BOUNDS;
                
            } else if (size > 0) {

                output = NOT_EMPTY;

            }

            return OK;
                    
        }


        int push(WeekDays value=Monday) {

            if (size >= capacity) return OUT_OF_BOUNDS;

            array[(start + size) % capacity] = value;
            size = size + 1;

            return OK;

        }

        int pop(WeekDays &output) {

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
    
    int command, init_arg;
    int err, output; 
    int capacity;

    WeekDays argument;
    WeekDays res;

    Queue q;

    ifstream inFile("tests/inputs/5.txt");

    if(!inFile.is_open()) cerr << "Pupupupu";

    inFile >> capacity;

    q.init(capacity);

    while (inFile >> command) {

        switch (command) {
            case PUSH:
                inFile >> init_arg;
                argument = static_cast<WeekDays> (init_arg);
                if (argument < 7 && argument >= 0) {
                    err = q.push(argument);
                } else {
                    err = INVALID_ARGUMENT;
                }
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

            case IS_EMPTY:
                err = q.is_queue_empty(output);
                cout << output << endl;
                break;
            
            default:
                break;
        }
    }

    return 0;
}

