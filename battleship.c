#include <stdio.h>
#include <stdlib.h>
#define SIZE_FIELD 10

int target_memory(int ***field, int n, int m){          /* выделяет память для двумерного массива*/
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

void clear_screen(void){            /* очистак экрана */
    printf("\033[H\033[J"); 
}

void print_field(int **field, int n, int m){           /* выводит поле на экран*/
    int i = 0, j = 0;
    char *output;

    /*clear_screen(); */  /*puts("") было раньше*/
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
                case 2:
                    output = "Х";
                    break;
                case 3:
                    output = "o";
                    break;
            }
            printf("%s ", output);
        }
        puts("");
    }
}

void free_memory(int ***field, int size){       /* очищает память */
    int i = 0;
    for (i = 0; i < size; i++) {
        free((*field)[i]);
    }
    free(*field);
}

void single_deck(int **field){      /* создает однопалубный корабль */
    int index1 = 0, index2 = 0;
    char simbol;

    printf("Укажите координату 1 палубного корабля: ");
    scanf("%c%d", &simbol, &index1);
    getchar();
    index2 = simbol - 65;
    field[index1-1][index2] = 1;
}
    
void multi_deck(int **field, int i){    /* создает многопалубный корабль */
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

int check_field(int **field, int n, int m){  /* проверяет наличие живых кораблей на поле*/
    int i = 0, j = 0;

    for (i = 0; i < n; i++){
        for (j = 0; j < m; j++){
            if (field[i][j] == 1) return 1;
        }
    }
    return 0;
}

void ship_construction(int **field, int n){    /* создает корабли на поле*/
    int i = 0, j = 0;

    for (i = 0; i < n; i++){
        for (j = 0; j < n - i; j++){
            clear_screen();
            print_field(field, SIZE_FIELD, SIZE_FIELD);
            puts("");
            if (i == 0) single_deck(field);
            else multi_deck(field,i);
            }
    }
}

int shot(int **enemy_field, int **shot_field , int turn){    /* поля выстрелов и где стоят корабли должны быть от разных игроков*/
    int index1 = 0, index2 = 0;
    char simbol;

    printf("Очередь %d игрока выбирать место: ", turn);
    scanf("%c%d", &simbol, &index1);
    getchar();
    index2 = simbol - 65;

    switch (enemy_field[index1-1][index2]){    /*состояние клеток 0 - значит в нее еще не стреляли, 1 - стоит корабль, 2 - попали в корабль, 3 - промах*/
        case 0:
            enemy_field[index1-1][index2] = 3;
            shot_field[index1-1][index2] = 3;
            return 0;

        case 1:
            enemy_field[index1-1][index2] = 2;
            shot_field[index1-1][index2] = 2;
            return 1;
    }
    return 0;
}

void shot_visualization(int **your_field, int **shot_field, int **enemy_field, int *turn){       /*вывод выстрела пользователю */
    int hit_ship = 0;

    puts("Твое поле: ");
    puts("");
    print_field(your_field, SIZE_FIELD, SIZE_FIELD);
    puts("");
    puts("Поле противника: ");
    puts("");
    print_field(shot_field, SIZE_FIELD, SIZE_FIELD);
    hit_ship = shot(enemy_field, shot_field, *turn); 
    clear_screen();
    print_field(your_field, SIZE_FIELD, SIZE_FIELD);
    print_field(shot_field, SIZE_FIELD, SIZE_FIELD);

    if (hit_ship == 0) {
        if (*turn == 1) *turn = 2;
        else *turn = 1;
    }
}

int main(void)  {
    int **field1 = NULL, **field2 = NULL, turn = 1;    
    int **shot_field1 = NULL, **shot_field2 = NULL;

    target_memory(&field1, SIZE_FIELD, SIZE_FIELD);
    target_memory(&field2, SIZE_FIELD, SIZE_FIELD);
    target_memory(&shot_field1, SIZE_FIELD, SIZE_FIELD);
    target_memory(&shot_field2, SIZE_FIELD, SIZE_FIELD);

    puts("1 игрок заполняет поле");
    ship_construction(field1, 4);
    clear_screen();

    puts("2 игрок заполняет поле");
    ship_construction(field2, 4);
    clear_screen();

    while (check_field(field1, SIZE_FIELD, SIZE_FIELD) == 1 && check_field(field2, SIZE_FIELD, SIZE_FIELD) == 1 ){

        if (turn == 1){
            shot_visualization(field1, shot_field1, field2, &turn);
        }
        else{
            shot_visualization(field2, shot_field2, field1, &turn);
        }
        puts("Нажмите Enter чтобы продожить");
        getchar();
        clear_screen();
    }

    free_memory(&field1, SIZE_FIELD);
    free_memory(&field2, SIZE_FIELD);
    free_memory(&shot_field1, SIZE_FIELD);
    free_memory(&shot_field2, SIZE_FIELD);
    
    return 0;
}