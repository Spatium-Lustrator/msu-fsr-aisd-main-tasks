#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 2000003
#define MAX_WORD_LENGTH_WITH_END_SYMBOL 16

typedef int (*function_from_string_to_int)(char[MAX_WORD_LENGTH_WITH_END_SYMBOL]);

typedef struct hash_table_element {

    char key[MAX_WORD_LENGTH_WITH_END_SYMBOL];
    char value[MAX_WORD_LENGTH_WITH_END_SYMBOL];
    int deleted;

    struct hash_table_element *next;

} hash_table_element;

typedef struct latin_word_info {

    char key[MAX_WORD_LENGTH_WITH_END_SYMBOL];
    int hash_result;

} latin_word_info;

typedef struct hash_table {

    int size;
    hash_table_element **table;
    function_from_string_to_int using_hash_function;

} hash_table;

int hash_function(char key[MAX_WORD_LENGTH_WITH_END_SYMBOL]) {
    
    int result = 0;
    int i;
    
    for (i=0; i<strlen(key); i++, result = (result*53 + key[i]) % M);

    return result;
}

int insert_to_hash(hash_table *hash, char key[MAX_WORD_LENGTH_WITH_END_SYMBOL], char value[MAX_WORD_LENGTH_WITH_END_SYMBOL]) {
    
    int hash_result;

    hash_table_element *new_element;

    hash_result = hash->using_hash_function(key);

    new_element = (hash_table_element*) malloc(sizeof(hash_table_element));
    new_element->deleted=0;
    new_element->next = hash->table[hash_result];
    strcpy(new_element->value, value);
    strcpy(new_element->key, key);

    hash->table[hash_result] = new_element;
    
    return hash_result;

}

int find_in_hash_current_key(hash_table *hash, char key[MAX_WORD_LENGTH_WITH_END_SYMBOL]) {
    int error_code = 3;
    int hash_result;

    hash_table_element *current_element;

    hash_result = (hash->using_hash_function)(key);

    current_element = hash->table[hash_result];

    while (current_element && error_code != 0) {
        if (strcmp(current_element->key, key) == 0 && current_element->deleted == 0){
            error_code = 0;    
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

int comparator_for_built_in_qsort(const void *outer_ptr1, const void *outer_ptr2) {

    latin_word_info *p1 = *(latin_word_info**)outer_ptr1;
    latin_word_info *p2 = *(latin_word_info**)outer_ptr2;    

    if (p1 == p2) return 0;

    if (p2 == NULL) return -1;

    if (p1 == NULL) return 1;

    return strcmp(p1->key, p2->key);

}

void print_list_from_tail_to_head(hash_table_element *element, char key[MAX_WORD_LENGTH_WITH_END_SYMBOL], int *is_first) {

    if (element) {
        print_list_from_tail_to_head(element->next, key, is_first);
        if (strcmp(element->key, key) == 0) {
            if (*is_first == 1) {
                printf("%s", element->value);
                *is_first = 0;
            } else {
                printf(", %s", element->value);
            }
        }
    }

}

int main(void) {

    int count_of_latin_entries = 0;
    int count_of_english_words;
    int is_first;
    int i, j;

    char current_meaning[MAX_WORD_LENGTH_WITH_END_SYMBOL], current_key[MAX_WORD_LENGTH_WITH_END_SYMBOL];
    char current_line[2000005];
    char *separated;

    hash_table *hash;

    latin_word_info **latins;

    scanf("%d", &count_of_english_words);
    getchar();

    latins = (latin_word_info**) calloc(100005, sizeof(latin_word_info*));

    hash = (hash_table*) malloc(sizeof(hash_table));
    hash->table = (hash_table_element**) calloc(M, sizeof(hash_table_element*));
    hash->using_hash_function = hash_function;
    hash->size = M;
    
    for (i=0; i<count_of_english_words; i++) {
        fgets(current_line, sizeof(current_line), stdin);

        separated = strtok(current_line, " -,\n");
        strcpy(current_meaning, separated);

        while (separated != NULL) {
            separated = strtok(NULL, " -,\n");
            if (separated != NULL) {
                strcpy(current_key, separated);
                if (find_in_hash_current_key(hash, current_key) != 0) {
                    latins[count_of_latin_entries] = (latin_word_info*) malloc(sizeof(latin_word_info));
                    strcpy(latins[count_of_latin_entries]->key, current_key);
                    latins[count_of_latin_entries]->hash_result = insert_to_hash(hash, current_key, current_meaning);

                    count_of_latin_entries++;
                } else {
                    insert_to_hash(hash, current_key, current_meaning);
                }

            }
        }
    }

    qsort(latins, count_of_latin_entries, sizeof(latin_word_info*), comparator_for_built_in_qsort);

    printf("%d\n", count_of_latin_entries);

    for (i=0; i<count_of_latin_entries; i++) {
        printf("%s - ", latins[i]->key);

        is_first = 1;
        print_list_from_tail_to_head(hash->table[latins[i]->hash_result], latins[i]->key, &is_first);
        printf("\n");
    }

    
    for (i=0; i<count_of_latin_entries; i++) free(latins[i]);
    free(latins);
    clear_the_table(hash);
    free(hash);


    return 0;
}