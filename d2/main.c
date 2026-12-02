#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int robot_dist(char program[], int len) {
    int rp = 0;
    int pp = 0;

    // LOL NULL TERMINATOR
    while (pp < len-1) {
        int rp_rel = rp % 6;

        int pp_rel;
        switch (program[pp]) {
            case 'r': pp_rel = 0; break;
            case 'o': pp_rel = 1; break;
            case 'y': pp_rel = 2; break;
            case 'g': pp_rel = 3; break;
            case 'b': pp_rel = 4; break;
            case 'v': pp_rel = 5; break;
            default: printf("weird input");
        }

        int d = pp_rel - rp_rel;
        if (d < 1) d = 6 + d;

        printf("dist %d\n", d);

        pp++;
        rp += d;
    }

    return rp;
}

int main(void) {
    FILE* fp = fopen("d2/input.txt", "r");

    if (fp == NULL) {
        perror("missing file");
        return EXIT_FAILURE;
    };

    fseek(fp, 0, SEEK_END);
    size_t size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    char* buf = malloc(size);

    if (buf == NULL) {
        perror("failed reading input");
        return EXIT_FAILURE;
    };

    fread(buf, 1, size, fp);
    
    fclose(fp);

    int result = robot_dist(buf, size);

    printf("result: %d", result);
    return EXIT_SUCCESS;
}
