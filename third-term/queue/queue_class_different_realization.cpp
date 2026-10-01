#include <iostream>
#include <stdio.h>
#include <fstream>

enum Errors {OK, OUT_OF_BOUNDS, EMPTY, NOT_EMPTY, INVALID_ARGUMENT};

enum Commands {PUSH, POP, SHOW, IS_EMPTY};

enum WeekDays {Monday, Tuesday, Wednesday, Thursday, Friday, Saturday, Sunday};

using namespace std;

string get_day_name(WeekDays day) {
    switch (day) {
        case Monday:
            return "Monday";
            break;

        case Tuesday:
            return "Tuesday";
            break;
        
        case Wednesday:
            return "Wednesday";
            break;

        case Thursday:
            return "Thursday";
            break;

        case Friday:
            return "Friday";
            break;

        case Saturday:
            return "Saturday";
            break;

        case Sunday:
            return "Sunday";
            break;
        
        default:
            break;

    }

    return "-1";
}

class QueueNode {

    public:
        WeekDays day;
        QueueNode *next;

    QueueNode(WeekDays d) {
        day = d;
        next = nullptr;
    }

};

class Queue {

    private:
        int size;
        int capacity;

        QueueNode *head;
        QueueNode *tail;
        

    public:

        Queue() {

            size = 0;
            capacity = 42;

            head = tail = nullptr;

        }
     

        Queue(int capacity_init) {

            size = 0;
            capacity = capacity_init;

            head = tail = nullptr;

        }

        Queue(const Queue &source) {
            size = source.size;
            capacity = source.capacity;

            head = source.head;
            tail = source.tail;
        }

        Queue(Queue &&source) {
            size = source.size;
            capacity = source.capacity;

            head = source.head;
            tail = source.tail;

            source.size = 0;
            source.capacity = 0;
            source.head = nullptr;
            source.tail = nullptr;
        }

        ~Queue() {
            QueueNode *current = head, *tmp;

            while (current) {
                tmp = current->next;
                free(current);
                current = tmp;
            }
            cout << "Destructed";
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
            
            QueueNode *new_node = new QueueNode(value);

            if (size == 0) {
                head = new_node;
            } else {
                tail->next = new_node;
            }
            tail = new_node;
            size = size + 1;

            return OK;

        }

        int pop(WeekDays &output) {

            int is_empty_result;

            is_queue_empty(is_empty_result);

            if (is_empty_result != NOT_EMPTY) return is_empty_result;

            output = head->day;
            head = head->next;
            size = size - 1;

            return OK;
        }


        int show(ostream &out) {

            QueueNode *current;

            int is_empty_res;
            int i;

            is_queue_empty(is_empty_res);

            if (is_empty_res != NOT_EMPTY) return EMPTY;

            current = head;

            out << "|" ;

            while (current) {
                out << " " << get_day_name(current->day);
                current = current->next;
            }            

            out << endl;

            return OK;
        }


};


int main(int argc, char** argv) {
    
    int command, init_arg;
    int err, output; 
    int capacity;

    WeekDays argument;
    WeekDays res;

    /* Примеры вызовов конструкторов */

    Queue q1; // умолчания
    Queue q2(67); // с одним параметром
    Queue q3 = q1; // копирования
    Queue q4(move(q3)); // перемещения

    
    ifstream inFile("tests/inputs/6.txt");
    ofstream outFile("tests/outputs-program/6.txt");
    
    if(!inFile.is_open()) cerr << "Pupupupu";
    
    inFile >> capacity;
    
    Queue q(capacity);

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
                if (err != OK) outFile << "-1\n";
                break;

            case POP:
                err = q.pop(res);
                if (err != OK) {
                    outFile << "-1\n";
                } else {
                    outFile << get_day_name(res) << endl;
                }
                break;

            case SHOW:
                err = q.show(outFile);
                if (err == EMPTY) outFile << "-1\n";
                break;

            case IS_EMPTY:
                err = q.is_queue_empty(output);
                outFile << output << endl;
                break;
            
            default:
                break;
        }
    }

    return 0;
}

