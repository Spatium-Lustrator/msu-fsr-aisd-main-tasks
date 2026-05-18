#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void prefix_function(int *result, char *string) {

    int i, k;

    for (i=1; i<strlen(string); i++) {
        
        k = result[i-1];

        while (k>0 && string[i] != string[k]) k = result[k-1];
        
        if (string[i] == string[k]) k++;

        result[i] = k;
    }


}

int main(void) {

    int *prefix_function_result;

    char string[1000001];

    scanf("%s", string);

    prefix_function_result = (int*) calloc(strlen(string), sizeof(int));

    prefix_function(prefix_function_result, string);

    printf("%d", strlen(string)/(strlen(string)-prefix_function_result[strlen(string)-1]));


    return 0;
}