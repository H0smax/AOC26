#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int id;
    int count;
} item;

bool greater_than(int a, int b) {return a > b;};
bool less_than(int a, int b) {return a < b;};

void get_top_three(int line_count, item* items, item* top, bool (function)(int, int)) {
    for (int i = 0; i < line_count; i++) {
        if (items[i].id == -1) {
            //printf("End of count list reached\n");
            break;
        } 
        if (function(items[i].count, top[0].count)) {
            top[2] = top[1];
            top[1] = top[0];
            top[0] = items[i];
        } else if (function(items[i].count, top[1].count)) {
            top[2] = top[1];
            top[1] = items[i];
        } else if (function(items[i].count,top[2].count)) {
            top[2] = items[i];
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Wrong arguments. Use main <file.txt>");
        return 1;
    }

    char* filename = argv[1];
    int line_count = 0;

    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Filename %s not found", filename);
        return 1;
    }

    int ch;
    while (!feof(file)) {
        ch = fgetc(file);
        if(ch == '\n')
        {
            line_count++;
        }
    }

    rewind(file);

    item* items = malloc(line_count * sizeof(item));
    
    // Initialize struct
    for (int i = 0; i < line_count; i++) {
        items[i].id = -1;
    }

    char line[8];

    // Count amount of each number
    while (fgets(line, sizeof(line), file)) {
        int number = atoi(line);
        //printf("Current ID: %d\n", number);
        for (int i = 0; i < line_count; i++) {
            if (items[i].id == -1) {
                //printf("Item not in array, adding entry\n");
                items[i].id = number;
                items[i].count = 1;
                break;
            } else if (items[i].id == number) {
                items[i].count++;
                //printf("Updating item %d. New amount: %d\n", items[i].id, items[i].count);
                break;
            }
        }
    }

    fclose(file);

    item top[3] = {{0, 0}, {0, 0}, {0, 0}};

    get_top_three(line_count, items, top, greater_than);

    printf("Top three items: %d, %d, %d\n", top[0].id, top[1].id, top[2].id);
    printf("Result phase one: %d\n", top[0].id * top[1].id * top[2].id);
   
    get_top_three(line_count, items, top, less_than);

    printf("Least three items: %d, %d, %d\n", top[0].id, top[1].id, top[2].id);
    printf("Result phase two: %d\n", top[0].id * top[1].id * top[2].id);

    free(items);
    return 0;
}