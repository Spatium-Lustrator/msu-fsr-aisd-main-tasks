#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COUNT_OF_SYMBOLS 63
#define FINAL 1
#define NOT_FINAL 0

typedef enum commands {
    ADD=1, SEARCH=2, DELETE=3, SHOW_ALL=4
} commands;

typedef struct result_per_word {

    int *start_indexes;
    int count_of_occurences;

} result_per_word;

typedef struct bor_vertex {

    struct bor_vertex **next_vertexes;
    struct bor_vertex *suffix_link;
    struct bor_vertex *terminal_link;

    int word_index_in_dictionary;
    int word_length;
    int is_final_to_smth;

} bor_vertex;

typedef struct queue_element {
    bor_vertex *cell_and_direction;
    struct queue_element *next;

} queue_element;

typedef struct queue {
    queue_element *head;
    queue_element *tail;
    int size;

} queue;

void push(queue *bor_queue, bor_vertex *cell) {
    queue_element *new_element = (queue_element*) malloc(sizeof(queue_element));

    new_element->next = NULL;
    new_element->cell_and_direction = cell;

    if (bor_queue->size > 0) {
        bor_queue->tail->next = new_element;
        bor_queue->tail = new_element;
    } else {
        bor_queue->head = bor_queue->tail = new_element;
    }

    bor_queue->size += 1;
}

bor_vertex* pop(queue *bor_queue) {
    bor_vertex *result = NULL;
    queue_element *head;

    if (bor_queue->size > 0) {
        head = bor_queue->head;

        result = head->cell_and_direction;
        if (bor_queue->size == 1) bor_queue->tail = NULL;
        bor_queue->head = head->next;
        bor_queue->size -= 1;
        
        free(head);

    }

    return result;
}

int is_not_empty(queue *bor_queue) {
    return (bor_queue->size > 0);
}

int index_in_alphabet(char c) {

    if ('0' <= c && c <= '9') {
        return ((int)c - (int)'0');
    } else if ('A' <= c && c <= 'Z') {
        return 10+((int)c - (int)'A');
    } else if ('a' <= c && c <= 'z') {
        return 36+((int)c - (int)'a');
    } else {
        return 62;
    }

}

char char_by_index(int index) {
    if (0 <= index && index <= 9) {
        return (char)(index + '0');
    } else if (10 <= index && index <= 35) {
        return (char)(index - 10 + 'A');
    } else if (36 <= index && index <= 61) {
        return (char)(index - 36 + 'a');
    } else {
        return '_';
    }
}

bor_vertex* create_vertex(int is_final) {
    bor_vertex *new;

    new = (bor_vertex*) malloc(sizeof(bor_vertex));
    new->next_vertexes = (bor_vertex**) calloc(COUNT_OF_SYMBOLS, sizeof(bor_vertex*));
    new->suffix_link = NULL;
    new->terminal_link = NULL;
    new->is_final_to_smth = is_final;
    new->word_index_in_dictionary = -1;
    new->word_length = 0;


    return new;

}


int search_in_bor(bor_vertex *root, char *string) {
    
    bor_vertex *current_vertex = root;
    
    int i=0;

    while (i<strlen(string) && current_vertex != NULL) {
        current_vertex = current_vertex->next_vertexes[index_in_alphabet(string[i])];
        i++;
    }

    if (current_vertex != NULL && current_vertex->is_final_to_smth == FINAL) {
        return 1;
    } else {
        return 0;
    }

}


int add_to_bor(bor_vertex *root, char *string, int index_in_dictionary) {
    
    bor_vertex *current_vertex = root;
    
    int i; 
    
    if (search_in_bor(root, string) == 1) return 0;

    for (i=0; i<strlen(string)-1; i++) {

        if (current_vertex->next_vertexes[index_in_alphabet(string[i])] == NULL) {
            current_vertex->next_vertexes[index_in_alphabet(string[i])] = create_vertex(NOT_FINAL);
        }

        current_vertex = current_vertex->next_vertexes[index_in_alphabet(string[i])];

    }

    if (current_vertex->next_vertexes[index_in_alphabet(string[i])] == NULL) {
        current_vertex->next_vertexes[index_in_alphabet(string[i])] = create_vertex(FINAL);
    } else {
        current_vertex->next_vertexes[index_in_alphabet(string[i])]->is_final_to_smth = FINAL;
    }

    current_vertex->next_vertexes[index_in_alphabet(string[i])]->word_index_in_dictionary = index_in_dictionary;
    current_vertex->next_vertexes[index_in_alphabet(string[i])]->word_length = strlen(string);

    return 1;

}

int has_next_vertices(bor_vertex *tmp) {
    int result = 0;
    int i;

    for (i=0; i<COUNT_OF_SYMBOLS; i++) result = result || (tmp->next_vertexes[i] != NULL);

    return result;
}

int delete_from_bor(bor_vertex *vertex, char *string, int index) {
    if (vertex == NULL) return 0;

    if (index == strlen(string)) {
        if (vertex->is_final_to_smth == FINAL) {
            vertex->is_final_to_smth = NOT_FINAL;
            return !has_next_vertices(vertex);
        } else {
            return 0;
        }
    }

    if (delete_from_bor(vertex->next_vertexes[index_in_alphabet(string[index])], string, index+1)) {
        free(vertex->next_vertexes[index_in_alphabet(string[index])]->next_vertexes);
        free(vertex->next_vertexes[index_in_alphabet(string[index])]);
        vertex->next_vertexes[index_in_alphabet(string[index])] = NULL;

        return (vertex->is_final_to_smth == NOT_FINAL && !has_next_vertices(vertex));
    }

    return 0;
}

int delete_from_bor_outer(bor_vertex *root, char *string) {

    if (search_in_bor(root, string) == 0) return 0;

    delete_from_bor(root, string, 0);

    return 1;
}

void fill_suffix_links_in_bor(bor_vertex *root, queue *bor_queue) {

    bor_vertex *current_vertex, *current_suffix_link;

    int flag;
    int i;

    root->suffix_link = root;
        
    for (i=0; i<COUNT_OF_SYMBOLS; i++) {
        if (root->next_vertexes[i] != NULL) {
            root->next_vertexes[i]->suffix_link = root;
            push(bor_queue, root->next_vertexes[i]);
        }
    }

    while (is_not_empty(bor_queue)) {

        current_vertex = pop(bor_queue);

        for (i=0; i<COUNT_OF_SYMBOLS; i++) {
            if (current_vertex->next_vertexes[i] != NULL) {
                
                current_suffix_link = current_vertex->suffix_link;

                while (current_suffix_link != root && current_suffix_link->next_vertexes[i] == NULL) current_suffix_link = current_suffix_link->suffix_link;

                if (current_suffix_link->next_vertexes[i] != NULL) {
                    current_vertex->next_vertexes[i]->suffix_link = current_suffix_link->next_vertexes[i];
                } else {
                    current_vertex->next_vertexes[i]->suffix_link = root;
                }

                if (current_vertex->next_vertexes[i]->suffix_link->is_final_to_smth == FINAL) {
                    current_vertex->next_vertexes[i]->terminal_link = current_vertex->next_vertexes[i]->suffix_link;
                } else {
                    current_vertex->next_vertexes[i]->terminal_link = current_vertex->next_vertexes[i]->suffix_link->terminal_link;
                }

                push(bor_queue, current_vertex->next_vertexes[i]);
            }
            
        }


    }


}

void find_occurrences(char *text, bor_vertex *root, result_per_word **results) {

    bor_vertex *current = root;
    bor_vertex *tmp;

    int current_char_index;
    int i;

    for (i=0; i<strlen(text); i++) {

        current_char_index = index_in_alphabet(text[i]);

        while (current != root && current->next_vertexes[current_char_index] == NULL) current = current->suffix_link;

        if (current->next_vertexes[current_char_index] != NULL) current = current->next_vertexes[current_char_index];

        if (current->is_final_to_smth == FINAL) {
            results[current->word_index_in_dictionary]->start_indexes[results[current->word_index_in_dictionary]->count_of_occurences] = i - current->word_length + 1;
            results[current->word_index_in_dictionary]->count_of_occurences += 1;
        }

        tmp = current->terminal_link;
        while (tmp != NULL) {
            results[tmp->word_index_in_dictionary]->start_indexes[results[tmp->word_index_in_dictionary]->count_of_occurences] = i - tmp->word_length + 1;
            results[tmp->word_index_in_dictionary]->count_of_occurences += 1;
            tmp = tmp->terminal_link;
        }

    }



}

int free_bor(bor_vertex *vertex) {
    int i;

    if (vertex == NULL) return 0;

    for (i=0; i<COUNT_OF_SYMBOLS; i++) {
        free_bor(vertex->next_vertexes[i]);
        vertex->next_vertexes[i] = NULL;
    }


    free(vertex->next_vertexes);
    free(vertex);
}

int main(void) {
    

    int count_of_words_dictionary;
    int i, j;

    char current_string[500];
    char current_text[1000];

    bor_vertex *root;

    queue *bor_queue;

    result_per_word **results;

    scanf("%d", &count_of_words_dictionary);

    root = create_vertex(NOT_FINAL);

    bor_queue = (queue*) malloc(sizeof(queue));
    bor_queue->head = NULL;
    bor_queue->tail = NULL;
    bor_queue->size = 0;

    results = (result_per_word**) calloc(count_of_words_dictionary, sizeof(result_per_word*));
    
    for (i=0; i<count_of_words_dictionary; i++) {
        
        scanf("%s", current_string);
        add_to_bor(root, current_string, i);

        results[i] = (result_per_word*) malloc(sizeof(result_per_word));
        results[i]->count_of_occurences = 0;
        results[i]->start_indexes = calloc(50, sizeof(int));
        
    }

    fill_suffix_links_in_bor(root, bor_queue);

    scanf(" %[^\n]", current_text);
    
    find_occurrences(current_text, root, results);

    for (i=0; i<count_of_words_dictionary; i++) {
        for (j=0; j<results[i]->count_of_occurences; j++) {
            printf("%d ", results[i]->start_indexes[j]);
        }
        printf("\n");
    }

    for (i=0; i<count_of_words_dictionary; i++) {
        free(results[i]->start_indexes);
        free(results[i]);
    }

    free(results);
    free_bor(root);
    free(bor_queue);

    return 0;
}