#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COUNT_OF_SYMBOLS 63
#define FINAL 1
#define NOT_FINAL 0

typedef enum commands {
    ADD=1, SEARCH=2, DELETE=3, SHOW_ALL=4
} commands;

typedef struct bor_vertex {

    struct bor_vertex **next_vertexes;

    int is_final_to_smth;

} bor_vertex;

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
    new->is_final_to_smth = is_final;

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


int add_to_bor(bor_vertex *root, char *string) {

    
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

int show_all_prefixes(bor_vertex *vertex, char *current_string) {
    
    char *tmp;

    int error_code = 1;
    int i=0;

    tmp = (char*) calloc(strlen(current_string)+2, sizeof(char));

    for (i=0; i<COUNT_OF_SYMBOLS; i++) {
        if (vertex->next_vertexes[i] != NULL) {

            strcpy(tmp, current_string);
            tmp[strlen(current_string)] = char_by_index(i);
            tmp[strlen(current_string)+1] = '\0';
            printf("%s ", tmp);

            show_all_prefixes(vertex->next_vertexes[i], tmp);
        }
    }

    free(tmp);

    return error_code;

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
    
    int command = 1;

    char current_string[500];

    bor_vertex *root;

    root = create_vertex(NOT_FINAL);

    while (command) {

        scanf("%d", &command);

        switch (command) {
            case ADD:
                scanf("%s", current_string);
                printf("%d\n", add_to_bor(root, current_string));
                break;

            case SEARCH:
                scanf("%s", current_string);
                printf("%d\n", search_in_bor(root, current_string));
                break;

            case DELETE:
                scanf("%s", current_string);
                printf("%d\n", delete_from_bor_outer(root, current_string));
                break;

            case SHOW_ALL:
                show_all_prefixes(root, "");
                printf("\n");
                break;
            
            default:
                break;
        }
    }

    free_bor(root);

    return 0;
}