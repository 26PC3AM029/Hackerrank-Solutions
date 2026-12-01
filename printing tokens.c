
#include <stdio.h>
#include <string.h>

int main() {
    char str[1000];

    // Read the complete sentence
    fgets(str, sizeof(str), stdin);

    // Split sentence into words
    char *word = strtok(str, " \n");

    while (word != NULL) {
        printf("%s\n", word);
        word = strtok(NULL, " \n");
    }

    return 0;
}
