
#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;
    scanf("%d", &n);

    // Dynamically allocate memory
    int *arr = (int *)malloc(n * sizeof(int));

    // Read array elements
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Calculate sum
    long long sum = 0;

    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }

    // Print sum
    printf("%lld\n", sum);

    // Free allocated memory
    free(arr);

    return 0;
}
