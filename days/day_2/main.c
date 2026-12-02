#include <stdio.h>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Wrong arguments. Use main <file.txt>");
        return 1;
    }

    int distance = 0;
    int last_index = 0;
    int index = 0;
    int loops = 0;
    char color;
    int frequencies[6] = {0, 0, 0, 0, 0, 0};

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not read file %s\n", argv[1]);
        return 1;
    }

    while (!feof(file)) {
        color = fgetc(file);
        switch (color)
        {
        case 'r':
            index = 0;
            break;
        case 'o':
            index = 1;
            break;
        case 'y':
            index = 2;
            break;
        case 'g':
            index = 3;
            break;
        case 'b':
            index = 4;
            break;
        case 'v':
            index = 5;
            break;
        default:
            continue;
        }

        frequencies[index]++;
        
        if (index <= (last_index % 6)) {
            loops++;
        }
        
        index += (loops * 6);
        //printf("%c index: %d Last index: %d Loops: %d\n", color, index, last_index, loops);
        distance += index - last_index;
        last_index = index;
        //printf("Current distance: %d\n", distance);
    }
    fclose(file);

    
    printf("Total distance in phase one: %d\n", distance);
    

    index = 6;
    int old_index = 6;
    int distance2 = 0;

    while (index > 0) {
        if (frequencies[index % 6] == 0) {
            index--;
            continue;
        }
        //printf("Index: %d\n", index);
        int travel = 6 - (old_index - index);
        //printf("Travel: %d\n", travel);

        distance2 += travel;

        // Distance between same letters less travel distance
        distance2 += (frequencies[index % 6] - 1) * 6;

        old_index = index;
        index--;
    }

    printf("Total distance in phase two: %d\n", distance2);

    return 0;
}