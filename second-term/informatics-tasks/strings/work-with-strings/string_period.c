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
    int string_length;

    char string[1000001];

    scanf("%s", string);

    string_length = strlen(string);

    prefix_function_result = (int*) calloc(string_length, sizeof(int));

    prefix_function(prefix_function_result, string, string_length);

    if (string_length % (string_length-prefix_function_result[string_length-1]) == 0) {
        printf("%d", string_length/(string_length-prefix_function_result[string_length-1]));
    } else {
        printf("1");
    }


    free(prefix_function_result);

    return 0;
}