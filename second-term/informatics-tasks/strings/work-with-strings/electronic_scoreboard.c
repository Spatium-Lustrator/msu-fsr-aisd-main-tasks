#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void prefix_function(int *result, char *string, int string_length) {

    int i, k;

    for (i=1; i<string_length; i++) {
        
        k = result[i-1];

        while (k>0 && string[i] != string[k]) k = result[k-1];
        
        if (string[i] == string[k]) k++;

        result[i] = k;
    }


}

int main(void) {

    int *prefix_function_result;
    int combination_length, concatenated_length;

    char target_combination[100001], current_combination[100001];
    char concatenated_combinations[200002];


    scanf("%s", current_combination);
    scanf("%s", target_combination);

    combination_length = strlen(target_combination);
    concatenated_length = combination_length*2 + 1;

    strcpy(concatenated_combinations, current_combination);
    strcat(concatenated_combinations, "#");
    strcat(concatenated_combinations, target_combination);


    prefix_function_result = (int*) calloc(concatenated_length, sizeof(int));

    prefix_function(prefix_function_result, concatenated_combinations, concatenated_length);

    printf("%d", combination_length-prefix_function_result[concatenated_length-1]);

    free(prefix_function_result);

    return 0;
}