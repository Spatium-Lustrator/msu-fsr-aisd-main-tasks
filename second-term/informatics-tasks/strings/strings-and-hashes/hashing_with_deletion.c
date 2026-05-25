#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 2000003
#define MAX_WORD_LENGTH_WITH_END_SYMBOL 11

typedef int (*function_from_string_to_int)(char[MAX_WORD_LENGTH_WITH_END_SYMBOL]);

typedef struct hash_table_element {

    char value[MAX_WORD_LENGTH_WITH_END_SYMBOL];
    int deleted;

} hash_table_element;

typedef struct hash_table {

    int size;
    hash_table_element **table;
    function_from_string_to_int using_hash_function;

} hash_table;

int hash_function(char value[MAX_WORD_LENGTH_WITH_END_SYMBOL]) {
    
    int result = 0;
    int i;
    
    for (i=0; i<strlen(value); i++, result = (result*53 + value[i]) % M);

    return result;
}

int insert_to_hash(hash_table *hash, char value[MAX_WORD_LENGTH_WITH_END_SYMBOL]) {
    
    int hash_result, base_hash_result;
    int iteration_count = 0;
    int error_code = 0;
    int step;

    base_hash_result = hash_result = hash->using_hash_function(value);
    step = (base_hash_result % (M-1)) + 1;

    while (iteration_count < M && (hash->table[hash_result] != NULL && (hash->table[hash_result] != NULL && hash->table[hash_result]->deleted != 1)) && !error_code) {
        hash_result = (hash_result + step) % M; 
        iteration_count++;
    }

    if (!error_code) {
        if (hash->table[hash_result] == NULL) {
            hash->table[hash_result] = (hash_table_element*) malloc(sizeof(hash_table_element));
        } 
        
        strcpy(hash->table[hash_result]->value, value);
        hash->table[hash_result]->deleted = 0;
    }

    return error_code;

}

int find_in_hash(hash_table *hash, char value[MAX_WORD_LENGTH_WITH_END_SYMBOL]) {
    int error_code = 0;
    int iteration_count = 0;
    int hash_result, base_hash_result;
    int step;

    base_hash_result = hash_result = hash->using_hash_function(value);
    step = (base_hash_result % (M-1)) + 1;

    while (iteration_count < M && (hash_result < hash->size) && ((hash->table[hash_result] != NULL) && strcmp(hash->table[hash_result]->value, value) != 0)) {
        hash_result = (hash_result + step) % M;
        iteration_count++;
    }

    if ((hash_result < hash->size) && ((hash->table[hash_result] != NULL) && strcmp(hash->table[hash_result]->value, value) == 0 && hash->table[hash_result]->deleted == 0)) {
        error_code = 1;
    } else {
        error_code = 3;
    }

    return error_code;
    
}

int delete_from_hash(hash_table *hash, char value[MAX_WORD_LENGTH_WITH_END_SYMBOL]) {
    
    int error_code = 0;
    int hash_result, base_hash_result;
    int iteration_count = 0;
    int step;

    base_hash_result = hash_result = hash->using_hash_function(value);
    step = (base_hash_result % (M-1)) + 1;

    while (iteration_count < M && (hash_result < hash->size) && strcmp(hash->table[hash_result]->value, value) != 0) {
        hash_result = (hash_result+step) % M;
        iteration_count++;
    }

    if ((hash_result < hash->size) && strcmp(hash->table[hash_result]->value, value) == 0 && hash->table[hash_result]->deleted == 0) {
        hash->table[hash_result]->deleted = 1;
    } else {
        error_code = 3;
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

    char current_word[MAX_WORD_LENGTH_WITH_END_SYMBOL];
    char command;

    hash = (hash_table*) malloc(sizeof(hash_table));
    hash->table = (hash_table_element**) calloc(M, sizeof(hash_table_element*));
    hash->using_hash_function = hash_function;
    hash->size = M;
    
    scanf("%c", &command);
    
    while (command != '#') {
        
        scanf("%s", current_word);
        getchar();

        switch (command) {
            case '+':
                if (find_in_hash(hash, current_word) != 1) insert_to_hash(hash, current_word);
                break;

            case '-':
                if (find_in_hash(hash, current_word) == 1) delete_from_hash(hash, current_word);
                break;

            case '?':
                printf("%s\n", (find_in_hash(hash, current_word) == 1) ? "YES" : "NO");
                break;
            
            default:
                break;
        }

        scanf("%c", &command);
    } 
    

    clear_the_table(hash);
    free(hash);


    return 0;
}