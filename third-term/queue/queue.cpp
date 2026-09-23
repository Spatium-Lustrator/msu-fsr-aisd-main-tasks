#include <iostream>
#include <stdio.h>
#include <fstream>

#define OK 0
#define OUT_OF_BOUNDS 1
#define EMPTY 2
#define NOT_EMPTY 3

#define PUSH 0
#define POP 1
#define SHOW 2

using namespace std;

struct queue_tmp {

    int capacity;
    int size;
    int start;
    
    int *array;

} typedef queue;

queue create_queue(int capacity=42) {

    queue new_q;

    new_q.size = 0;
    new_q.capacity = capacity;
    new_q.array = new int[capacity];
    new_q.start = 0;

    return new_q;

}

int get_size(queue q, int *output) {

    *output = q.size;

    return OK;
} 

int is_queue_empty(queue q, int *output) {

    int size;

    get_size(q, &size);

    if (size == 0) *output = EMPTY;

    if (size < 0) *output = OUT_OF_BOUNDS;

    if (size > 0) *output = NOT_EMPTY;

    return OK;
}

int push(queue &q, int value=42) {

    if (q.size >= q.capacity) return OUT_OF_BOUNDS;

    q.array[(q.start + q.size) % q.capacity] = value;
    q.size = q.size + 1;

    return OK;

}

int pop(queue &q, int &output) {

    int is_empty_result;

    is_queue_empty(q, &is_empty_result);

    if (is_empty_result != NOT_EMPTY) return is_empty_result;

    output = q.array[q.start];
    q.start = (q.start + 1) % q.capacity;
    q.size = q.size - 1;

    return OK;
}

int show_queue(queue q) {

    int is_empty_res;
    int i;

    is_queue_empty(q, &is_empty_res);

    if (is_empty_res != NOT_EMPTY) return EMPTY;

    printf("|");

    for (i=0; i<q.size; i++) printf(" %d", q.array[(q.start + i) % q.capacity]);

    printf("\n");

    return OK;

}


int main(int argc, char** argv) {
    
    int command, argument;
    int res, err; 
    int size;

    ifstream inFile("tests/inputs/5.txt");

    if(!inFile.is_open()) cerr << "Pupupupu";

    inFile >> size;

    queue q =  create_queue(size);

    while (inFile >> command) {

        switch (command) {
            case PUSH:
                inFile >> argument;
                err = push(q, argument);
                if (err != OK) printf("-1\n");
                break;

            case POP:
                err = pop(q, res);
                if (err != OK) {
                    printf("-1\n");
                } else {
                    printf("%d\n", res);
                }
                break;

            case SHOW:
                err = show_queue(q);
                if (err == EMPTY) printf("-1\n");
                break;
            
            default:
                break;
        }
    }

    return 0;
}