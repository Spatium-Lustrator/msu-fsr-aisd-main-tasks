#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COUNT_OF_SYMBOLS 26
#define FINAL 1
#define NOT_FINAL 0

typedef struct bor_vertex {

    struct bor_vertex *next_vertexes[COUNT_OF_SYMBOLS];

    int is_final_to_smth;

} bor_vertex;

typedef struct list_node {

    char *string;

    struct list_node *next;

} list_node;

void add_to_list(list_node **head, char *string) {
    list_node *new;

    new = (list_node*) malloc(sizeof(list_node));
    new->string = strdup(string);
    new->next = *head;

    (*head) = new;
}

int index_in_alphabet(char c) {
    return (int)(c - 'a');

}

char char_by_index(int index) {
    return (char)('a' + index);
}

bor_vertex* create_vertex(int is_final) {
    bor_vertex *new;

    new = (bor_vertex*) calloc(1, sizeof(bor_vertex));
    new->is_final_to_smth = is_final;

    return new;

}


int add_to_bor(bor_vertex *root, char *string) {

    
    bor_vertex *current_vertex = root;
    
    int i; 
    
    for (i=0; i<strlen(string); i++) {

        if (current_vertex->next_vertexes[index_in_alphabet(string[i])] == NULL) {
            current_vertex->next_vertexes[index_in_alphabet(string[i])] = create_vertex(NOT_FINAL);
        }

        current_vertex = current_vertex->next_vertexes[index_in_alphabet(string[i])];

    }

    current_vertex->is_final_to_smth = FINAL;

    return 1;

}

int has_next_vertices(bor_vertex *tmp) {
    int result = 0;
    int i;

    for (i=0; i<COUNT_OF_SYMBOLS; i++) result = result || (tmp->next_vertexes[i] != NULL);

    return result;
}

void find_good_set_of_almost_freeprefix_words(bor_vertex *vertex, char *current_string, list_node **head, int *count_of_words_in_set, int almost_freeprefix_code_level, int current_depth) {


    int count_of_next_processed = 0;
    int i;

    if (vertex->is_final_to_smth == FINAL) {
        (*count_of_words_in_set) = (*count_of_words_in_set) + 1;
        current_string[current_depth] = '\0';
        add_to_list(head, current_string);
        if (current_depth>almost_freeprefix_code_level) return;
    }

    for (i=0; i<COUNT_OF_SYMBOLS; i++) {
        if (vertex->next_vertexes[i] != NULL) {
            current_string[current_depth] = char_by_index(i);

            if (count_of_next_processed == 0 || (count_of_next_processed>0 && current_depth<=almost_freeprefix_code_level)) {
                find_good_set_of_almost_freeprefix_words(vertex->next_vertexes[i], current_string, head, count_of_words_in_set, almost_freeprefix_code_level, current_depth+1);
                count_of_next_processed++;
            }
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


    free(vertex);
}

void print_list(list_node *element) {
    if (element) {
        print_list(element->next);
        printf("%s\n", element->string);
        free(element);
    }
}

int main(void) {
    
    int count_of_words, almost_freeprefix_code_level;
    int count_of_words_in_set=0;
    int i;

    char current_string[201];
    char buffer[201];

    bor_vertex *root;

    list_node *head;

    root = create_vertex(NOT_FINAL);
    head = NULL;

    scanf("%d %d", &count_of_words, &almost_freeprefix_code_level);

    for (i=0; i<count_of_words; i++) {
        scanf("%s", current_string);

        add_to_bor(root, current_string);
    }

    find_good_set_of_almost_freeprefix_words(root, buffer, &head, &count_of_words_in_set, almost_freeprefix_code_level, 0);

    printf("%d\n", count_of_words_in_set);
    print_list(head);

    free_bor(root);

    return 0;
}