#include <stdio.h>
#include <stdlib.h>

#define FILENAME "./input.txt"
#define LINECOUNT 1982

struct item {
    int id;
    int count;
};

int main(int argc, char* argv[]) {
    FILE* file = fopen(FILENAME, "r");

    if (file == NULL) {
        printf("Error: Filename %s not found", FILENAME);
    }

    struct item items[LINECOUNT];
    // Initialize struct
    for (int i = 0; i < LINECOUNT; i++) {
        items[i].id = -1;
    }

    char line[256];

    // Count amount of each number
    while (fgets(line, sizeof(line), file)) {
        int number = atoi(line);
        printf("Current ID: %d\n", number);
        for (int i = 0; i < LINECOUNT; i++) {
            if (items[i].id == -1) {
                printf("Item not in array, adding entry\n");
                items[i].id = number;
                items[i].count = 1;
                break;
            } else if (items[i].id == number) {
                items[i].count++;
                printf("Updating item %d. New amount: %d\n", items[i].id, items[i].count);
                break;
            }
        }
    }

    fclose(file);

    struct item most_common[3] = {{0, 0}, {0, 0}, {0, 0}};
    
    // Searches top three most common numbers
    for (int i = 0; i < LINECOUNT; i++) {
        if (items[i].id == -1) {
            printf("End of count list reached\n");
            break;
        } 
        if (items[i].count > most_common[0].count) {
            most_common[2] = most_common[1];
            most_common[1] = most_common[0];
            most_common[0] = items[i];
        } else if (items[i].count > most_common[1].count) {
            most_common[2] = most_common[1];
            most_common[1] = items[i];
        } else if (items[i].count > most_common[2].count) {
            most_common[2] = items[i];
        }
    }

    printf("Top three items: %d, %d, %d\n", most_common[0].id, most_common[1].id, most_common[2].id);
    printf("Result phase one: %d\n", most_common[0].id * most_common[1].id * most_common[2].id);

    // Searches top three least common numbers
    // Same as before but replacing > for <
    for (int i = 0; i < LINECOUNT; i++) {
        if (items[i].id == -1) {
            printf("End of count list reached\n");
            break;
        } 
        if (items[i].count < most_common[0].count) {
            most_common[2] = most_common[1];
            most_common[1] = most_common[0];
            most_common[0] = items[i];
        } else if (items[i].count < most_common[1].count) {
            most_common[2] = most_common[1];
            most_common[1] = items[i];
        } else if (items[i].count < most_common[2].count) {
            most_common[2] = items[i];
        }
    }

    printf("Least three items: %d, %d, %d\n", most_common[0].id, most_common[1].id, most_common[2].id);
    printf("Result phase two: %d\n", most_common[0].id * most_common[1].id * most_common[2].id);

}