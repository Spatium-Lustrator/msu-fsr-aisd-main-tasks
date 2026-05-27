#include <stdio.h>
#include <stdlib.h>


#define P 53
#define R 1000000007

long long hash(char *string, int length) {
    long long result = 0;
    int i;

    for (i=0; i<length; i++) {
        result = (result*P + string[i]) % R;
    }
    
    return result;
}

int rabin_karp_algorithm(char *pattern, char *text, int pattern_length, int text_length) {
    
    long long current_substring_hash, pattern_hash;

    int p_to_power_in_r_bounds = 1;
    int flag = 1;
    int i;

    pattern_hash = hash(pattern, pattern_length);
    current_substring_hash = hash(text, pattern_length);

    for (i=0; i<pattern_length-1; i++) p_to_power_in_r_bounds = (p_to_power_in_r_bounds*P) % R;

    for (i=0; i<=text_length-pattern_length && flag; i++) {
        if (pattern_hash == current_substring_hash) {
            printf("%d", i);
            flag = 0;
        }

        current_substring_hash = (current_substring_hash - text[i]*p_to_power_in_r_bounds) % R;
        current_substring_hash = (current_substring_hash*P + text[i + pattern_length]) % R;

        if (current_substring_hash < 0) current_substring_hash += R;

    }

}

int main(void) {

    int pattern_length, text_length;
    int i;

    char current_char;
    char *pattern, *text;

    scanf("%d %d%c", &pattern_length, &text_length, &current_char);

    pattern = (char*) calloc(pattern_length, sizeof(char));
    text = (char*) calloc(text_length, sizeof(char));

    for (i=0; i<pattern_length; i++) {
        scanf("%c", &current_char);

        pattern[i] = current_char;
    }

    scanf("%c", &current_char);

    for (i=0; i<text_length; i++) {
        scanf("%c", &current_char);
        text[i] = current_char;
    }

    rabin_karp_algorithm(pattern, text, pattern_length, text_length);

    free(pattern);
    free(text);

    return 0;
}