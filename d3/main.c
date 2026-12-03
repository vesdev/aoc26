#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

unsigned int count_squares(
    char* map
) {

    unsigned int result = 0;

    size_t width = strchr(map, '\n') - map;
    size_t height = width;
    
    unsigned int* tree_list;
    tree_list = malloc(sizeof(unsigned int) * width);

    size_t tree_head = 0;

    char tree = '#';

    for (unsigned int i = 0; i < width*height; i++) {
        unsigned int x = i % width;
        unsigned int y = i / width;

        tree_head = x == 0 ? 0 : tree_head;
        
        char cell = map[y*(width + 1) + x];

        if (cell == tree) {
            for (size_t j = 0; j < tree_head; j++) {
                unsigned int other_x = tree_list[j];
                unsigned int other_y = (x - other_x) + y;

                if (
                    other_y < height
                    && map[other_y*(width + 1) + x] == tree
                    && map[other_y*(width + 1) + other_x] == tree
                ) {
                    result++;
                }
            }                

            tree_list[tree_head] = x;
            tree_head++;
        }

    }

    return result;
}

int main(void) {
    FILE* fp = fopen("d3/input.txt", "r");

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

    unsigned int result = count_squares(buf);

    printf("result: %u", result);
    return EXIT_SUCCESS;
}
