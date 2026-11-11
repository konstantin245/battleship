#include <stdio.h>
#include <stdlib.h>
#define SIZE_FIELD 10

int target_memory(int ***field, int n, int m){
    int i = 0;
    *field = (int**)calloc(n, sizeof(int*));
    if (*field == NULL){
        return 0;
    }
    for (i = 0; i < n; i++) {
        (*field)[i] = (int*)calloc(m, sizeof(int));
        if ((*field)[i] == NULL){
            return 0;
        }
    }
    return 1;
}

void print_field(int **field, int n, int m){
    int i = 0, j = 0;
    char *output;

    printf("\033[H\033[J");   /*puts("") было раньше*/
    puts("     A B C D E F G H I J");
    puts("   ---------------------");

    for (i = 0; i < n; i++) {
        printf("%2d | ", i + 1);
        for (j = 0; j < m; j++){
            switch (field[i][j]){
                case 0:
                    output = "·";
                    break;
                case 1:
                    output = "□";
                    break;
            }
            printf("%s ", output);
        }
        puts("");
    }
}

void free_memory(int ***field, int size){
    int i = 0;
    for (i = 0; i < size; i++) {
        free((*field)[i]);
    }
    free(*field);
}

void single_deck(int **field){
    int index1 = 0, index2 = 0;
    char simbol;

    printf("Укажите координату 1 палубного корабля: ");
    scanf("%c%d", &simbol, &index1);
    getchar();
    index2 = simbol - 65;
    field[index1-1][index2] = 1;
}
    
void multi_deck(int **field, int i){
    int index1 = 0, index2 = 0, arrow = 0, j = 0;   /* направлние вверх - 1, вправо - 2, вниз - 3, влево - 4*/
    char simbol;

    printf("Укажите начальную координату %d палубного корабля, и его направление: ", i + 1);
    scanf("%c%d %d", &simbol, &index1, &arrow);
    getchar();
    index2 = simbol - 65;

    for (j = 0; j < i + 1; j++){
        field[index1-1][index2] = 1;
        switch (arrow){
            case 1:
                index1 -= 1;
                break;
            case 2:
                index2 += 1;
                break;
            case 3:
                index1 += 1;
                break;
            case 4:
                index2 -= 1;
                break;
        }
    }
    
}

int check_field(int **field, int n, int m){
    int i = 0, j = 0;
    for (i = 0; i < n; i++){
        for (j = 0; j < m; j++){
            if (field[i][j] == 1) return 1;
        }
    }
    return 0;
}

void ship_construction(int **field, int n){
    int i = 0, j = 0;

    for (i = 0; i < n; i++){
        for (j = 0; j < n - i; j++){
            if (i == 0) single_deck(field);
            else multi_deck(field,i);
            }
    }
}

int main(void)  {
    int **field1 = NULL, **field2 = NULL;

    target_memory(&field1, SIZE_FIELD, SIZE_FIELD);
    target_memory(&field2, SIZE_FIELD, SIZE_FIELD);

    /*print_field(field1, SIZE_FIELD, SIZE_FIELD);
    print_field(field2, SIZE_FIELD, SIZE_FIELD);*/

    ship_construction(field1, 4);

    while (check_field(field1, SIZE_FIELD, SIZE_FIELD) == 1){
        print_field(field1, SIZE_FIELD, SIZE_FIELD);
        
    }
    return 0;
}