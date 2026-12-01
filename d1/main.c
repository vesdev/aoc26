#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// blind attempt
int multiply_common_ids(int arr[], size_t len) {
    // input numbers are 3 digits
    int largest = 999;

    // hashmap at home
    int* seen = calloc((size_t)largest + 1, sizeof(int));
    for (size_t i = 0; i < len; i++) {
        int id = arr[i];

        seen[id]++;
    }

    // keking
    int common[3][2] = {{0, 0}, {0, 0}, {0, 0}};

    for (int id = 0; id <= largest; id++) {
        int count = seen[id];

        if (count > common[0][1]) {
            memmove(&common[1], &common[0], 2 * sizeof(int));

            common[0][0] = id;
            common[0][1] = count;

        } else if (count > common[1][1]) {
            memmove(&common[2], &common[1], sizeof(int));

            common[1][0] = id;
            common[1][1] = count;

        } else if (count > common[2][1]) {
            common[2][0] = id;
            common[2][1] = count;
        }
    }

    free(seen);

    return common[0][0] * common[1][0] * common[2][0];
}

int main(void) {
    FILE* fp = fopen("d1/input.txt", "r");

    if (fp == NULL) {
        perror("missing file");
        return EXIT_FAILURE;
    };

    int input[3000];
    size_t count = 0;

    while (
        count < sizeof(input) / sizeof(int)
        && fscanf(fp, "%d", &input[count]) == 1
    ) {
        count++;
    }

    fclose(fp);

    int result = multiply_common_ids(input, count);

    printf("result: %d", result);
    return EXIT_SUCCESS;
}
