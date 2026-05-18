#include <stdlib.h>
#include <stdio.h>

#define M 100000

typedef int (*function_from_int_to_int)(int);

typedef struct hash_table_element {
    int key;
    double value;
    int deleted;

    struct hash_table_element *next;

} hash_table_element;

typedef struct hash_table {

    int size;
    hash_table_element **table;
    function_from_int_to_int using_hash_function;

} hash_table;

int hash_function(int key) {
    return key%M;
}

int insert_to_hash(hash_table *hash, int key, double value) {

    int error_code = 0;
    int hash_result;

    hash_table_element *new_element;
    
    hash_result = (hash->using_hash_function)(key);

    new_element = (hash_table_element*) malloc(sizeof(hash_table_element));
    new_element->deleted=0;
    new_element->key = key;
    new_element->value = value;
    new_element->next = hash->table[hash_result];

    hash->table[hash_result] = new_element;

    return error_code;

}

int find_by_key(hash_table *hash, int key, double *value) {

    int error_code = 3;
    int hash_result;

    hash_table_element *current_element;

    hash_result = (hash->using_hash_function)(key);

    current_element = hash->table[hash_result];

    while (current_element && error_code != 0) {
        if (current_element->key == key && current_element->deleted == 0){
            error_code = 0;    
            (*value) = current_element->value;
        }
        current_element = current_element->next;
    }

    return error_code;

}

int del_by_key(hash_table *hash, int key) {
    int error_code = 3;
    int hash_result;

    hash_table_element *current_element;

    hash_result = (hash->using_hash_function)(key);

    current_element = hash->table[hash_result];

    while (current_element && error_code != 0) {
        if (current_element->key == key && current_element->deleted == 0){
            error_code = 0;    
            current_element->deleted = 1;
        }
        current_element = current_element->next;
    }

    return error_code;
}


int clear_the_table(hash_table *hash) {
    int i;

    for (i=0; i<hash->size; i++) {
        free(hash->table[i]);
        hash->table[i] = NULL;
    }

    return 0;
}



int main(void) {

    hash_table *hash;

    int key;
    int command = 1;

    double value, tmp_value;

    hash = (hash_table*) malloc(sizeof(hash_table));
    hash->table = (hash_table_element**) calloc(M, sizeof(hash_table_element*));
    hash->using_hash_function = hash_function;
    hash->size = M;

    while (command) {
        scanf("%d", &command);

        switch (command) {
        case 1:
            scanf("%d %lf", &key, &value);
            if (find_by_key(hash, key, &tmp_value) == 0) {
                printf("2\n");
            } else {
                printf("%d\n", insert_to_hash(hash, key, value));
            }
            
            break;

        case 2:
            scanf("%d", &key);
            if (find_by_key(hash, key, &value) == 0) {
                printf("%lf\n", value);
            } else {
                printf("Not found\n");
            }
            break;

        case 3:
            scanf("%d", &key);
            printf("%d\n", del_by_key(hash, key));
            break;

        case 4:
            printf("%d\n", clear_the_table(hash));
            break;
        
        default:
            break;
        } 
    }

    clear_the_table(hash);
    free(hash);


    return 0;
}