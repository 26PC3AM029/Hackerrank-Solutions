
#include <stdio.h>
#include <string.h>

int main() {
    char str[1000];
    int freq[10] = {0};

    // Read the string
    scanf("%s", str);

    // Calculate digit frequencies
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            freq[str[i] - '0']++;
        }
    }

    // Print frequencies
    for (int i = 0; i < 10; i++) {
        printf("%d ", freq[i]);
    }

    return 0;
}
