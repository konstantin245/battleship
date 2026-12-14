#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

void init_console(void){
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    if (GetConsoleMode(h, &mode))   {   
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}

char str[80];  
int *forbidden_cells = NULL, index_forbidden_cells = 0, len_max_ship = 0, field_size = 10;


int target_memory(int ***field, int n){          /* выделяет память для двумерного массива*/
    int i = 0;
    *field = (int**)calloc(n, sizeof(int*));
    if (*field == NULL){
        return 0;
    }
    for (i = 0; i < n; i++) {
        (*field)[i] = (int*)calloc(n, sizeof(int));
        if ((*field)[i] == NULL){
            return 0;
        }
    }
    return 1;
}

void free_memory(int ***field, int size){       /* очищает память */
    int i = 0;
    for (i = 0; i < size; i++) {
        free((*field)[i]);
    }
    free(*field);
}



void clear_screen(void){
    printf("\033[H\033[2J\033[3J");
    fflush(stdout);
}

void clear_input(void){
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int allowable_coord(int coord){       /*проверка чтобы координата прямоугольник функции is_posible_place_ship не выходили за поле*/
    if (coord < 0) return 0;
    else if (coord > (field_size - 1)) return (field_size - 1);
    else return coord;
}

void create_forbidden_cells(int x1, int y1, int x2, int y2){         /*создание запретных клеток поля (клетки, куда нельзя ставить корабли)*/
    int x_left = 0, y_left = 0, x_right = 0, y_right = 0;

    if (x2 > x1) {x_left = x1; x_right = x2;}
    else {x_left = x2; x_right = x1;}

    if (y2 > y1) {y_left = y1; y_right = y2;}
    else {y_left = y2; y_right = y1;}

    forbidden_cells[index_forbidden_cells] = allowable_coord(x_left - 1);            /*x_left*/
    forbidden_cells[index_forbidden_cells + 1] = allowable_coord(y_left - 1);        /*y_left*/        /*координаты прямоугльника в который нельзя ставить корабли*/
    forbidden_cells[index_forbidden_cells + 2] = allowable_coord(x_right + 1);        /*x_right*/
    forbidden_cells[index_forbidden_cells + 3] = allowable_coord(y_right + 1);        /*y_right*/
    index_forbidden_cells += 4;
    
}

int is_forbidden_cell(int x_ship, int y_ship){
    int i = 0;

    for (i = 0; i < index_forbidden_cells; i += 4){
        if (x_ship >= forbidden_cells[i] && forbidden_cells[i + 2] >= x_ship &&
            y_ship >= forbidden_cells[i + 1] && forbidden_cells[i + 3] >= y_ship){
            return 1;
        } 
    }
    return 0;
}

void print_header(int n){
    int i = 0;

    printf("    ");
    for (i = 0; i < n; i++){
        printf(" %c", i + 65);
    }
    printf("\n    ");
    for (i = 0; i < n; i++){
        printf("--");
    }
    puts("");
}

void print_field(int **field, int n){           /* выводит поле на экран*/
    int i = 0, j = 0;
    char *output = "·";
    print_header(n);

    for (i = 0; i < n; i++) {
        printf("%2d | ", i + 1);
        for (j = 0; j < n; j++){
            switch (field[i][j]){
                case 0:
                    output = "\033[34m~\033[0m";         /*·*/
                    break;
                case 1:
                    output = "\033[33m□\033[0m";
                    break;
                case 2:
                    output = "\033[31mХ\033[0m";
                    break;
                case 3:
                    output = "·";
                    break;
                case 4:
                    output = "\033[31m■\033[0m";
                    break;
            }
            printf("%s ", output);
        }
        puts("");
    }
}



void show_error_and_redraw(char *text, int **field){       
        printf("%s", text);
        clear_input();
        clear_screen();
        print_field(field, field_size);
        puts("");
}

  int check_field(int **field, int n){  /* проверяет наличие живых кораблей на поле*/
    int i = 0, j = 0;

    for (i = 0; i < n; i++){
        for (j = 0; j < n; j++){
            if (field[i][j] == 1) return 1;
        }
    }
    return 0;
} 
int can_place_ship(int x_ship, int y_ship, int ship_len, int delta_x, int delta_y){
    int i = 0;

    for (i = 0; i < ship_len; i++) {
        if (x_ship < 0 || x_ship >= field_size || y_ship < 0 || y_ship >= field_size || is_forbidden_cell(x_ship, y_ship)){
            return 0;
        }
        x_ship += delta_x;
        y_ship += delta_y;
    }
    return 1;
}

void place_ships_on_field(int **field, int player){    /* записывает из файла на поле корабли */
    int x_ship = 0, y_ship = 0, ship_len = 0, arrow = 0, j = 0;   /* направлние вверх - 1, вправо - 2, вниз - 3, влево - 4*/
    int delta_x = 0, delta_y = 0;
    char filename[32], y_simbol;
    FILE *file;
    sprintf(filename, "%d_player_coords.txt", player);

    if ((file = fopen(filename, "r")) == NULL){
        perror("Output opening error");
    }
    while (fscanf(file, "%d %c%d %d", &ship_len, &y_simbol, &x_ship, &arrow) == 4){
        y_ship = y_simbol - 'A';
        x_ship = x_ship - 1;
        delta_x = 0; 
        delta_y = 0;

        if (ship_len != 1)  {
            if (arrow == 1) delta_x = -1;
            else if (arrow == 2) delta_y = 1;
            else if (arrow == 3) delta_x = 1;
            else delta_y = -1;
        }

        for (j = 0; j < ship_len; j++){
            field[x_ship][y_ship] = 1;
            x_ship += delta_x;
            y_ship += delta_y;
        }   
    }
    fclose(file);
}

int is_ship_sunk(int x_ship, int y_ship, int **field){
    int x = 0, y = 0;

    x = allowable_coord(x_ship - 1);

    for (; x <= allowable_coord(x_ship + 1); x++){
        y = allowable_coord(y_ship - 1);
        for (; y <= allowable_coord(y_ship + 1); y++){
            if (field[x][y] == 1){
                return 0;
            }
        }
    }
    return 1;
}


void mark_ship_as_sunk(int x_ship, int y_ship, int **enemy_field, int **shot_field){
    int x = 0, y = 0;

    x = allowable_coord(x_ship - 1);

    for (; x <= allowable_coord(x_ship + 1); x++){
        y = allowable_coord(y_ship - 1);
        for (; y <= allowable_coord(y_ship + 1); y++){
            if (enemy_field[x][y] == 2){
                enemy_field[x][y] = 4;
                shot_field[x][y] = 4;
                mark_ship_as_sunk(x, y, enemy_field, shot_field);
            }
            if (enemy_field[x][y] == 0){
                enemy_field[x][y] = 3;
                shot_field[x][y] = 3;
            }
        }
    }
}

int shot(int **enemy_field, int **shot_field , int turn){    /* поля выстрелов и где стоят корабли должны быть от разных игроков*/
    int x_ship = 0, y_ship = 0;
    char simbol;

    printf("Очередь %d игрока выбирать место: ", turn);
    while (1) {
        if (scanf(" %c%d", &simbol, &x_ship) != 2){
            puts("Неправильно набран текст! Введите заново!");
            clear_input();
            continue;
        }
        clear_input();
        y_ship = toupper(simbol) - 'A';
        x_ship -= 1;

        if (y_ship < 0 || y_ship >= field_size || x_ship < 0 || x_ship >= field_size){
            puts("Координаты вышли за границу поля! Введите заново!");
            continue;
        }
        break;
    }

    switch (enemy_field[x_ship][y_ship]){    /*состояние клеток 0 - значит в нее еще не стреляли, 1 - стоит корабль, 2 - попали в корабль, 3 - промах, 4 - клетка потонувшего корабля*/
        case 0:
            enemy_field[x_ship][y_ship] = 3;
            shot_field[x_ship][y_ship] = 3;
            return 0;
        case 1:
            enemy_field[x_ship][y_ship] = 2;
            shot_field[x_ship][y_ship] = 2;
            if (is_ship_sunk(x_ship, y_ship, enemy_field)){
                mark_ship_as_sunk(x_ship, y_ship, enemy_field, shot_field);
            }
            return 1;
        default:
            puts("В это место уже стреляли!");
            clear_input();
            return 1;
    }
}


void shot_visualization(int **your_field, int **shot_field, int **enemy_field, int *turn){       /*вывод выстрела пользователю */
    int hit_ship = 0;

    puts("Твое поле: \n");
    print_field(your_field, field_size);
    puts("");
    puts("Поле противника: \n");
    print_field(shot_field, field_size);
    hit_ship = shot(enemy_field, shot_field, *turn); 
    clear_screen();
    print_field(your_field, field_size);
    print_field(shot_field, field_size);

    if (hit_ship == 0) {
        if (*turn == 1) *turn = 2;
        else *turn = 1;
    }
}


void win(int ships_1_player, int **field1, int **field2){
    if (ships_1_player == 1)
        puts("Поздравляю 1 пользователь выиграл! ;)");
    else
        puts("Поздравляю 2 пользователь выиграл! ;)");

    print_field(field1, field_size);
    puts("");
    print_field(field2, field_size);
}

int calculate_max_ship_len(void){
    int length = 0;
    while (length < field_size && (length + 1) * (length + 2) * (length + 3) / 6 <= field_size * field_size / 4) {
        length++;
    }

    return length;
}

void read_and_validate(int **show_field, char *y_simbol, int *x_ship, int *arrow, int i){     /* читает координаты расположеня кораблей и обрабатывает их на наличие ошибок*/
    int delta_x = 0, delta_y = 0, y_ship = 0, ship_len = 0, j = 0;

    ship_len = i + 1;
    while (1){
        printf("Укажите начальную координату %d-палубного корабля, и его направление, через пробел: ", ship_len);
        if (scanf(" %c%d %d", &(*y_simbol), &(*x_ship), &(*arrow)) != 3){
            show_error_and_redraw("Неправильно набран текст!\nНажмите Enter, чтобы продожить", show_field);
            continue;
        }
        clear_input();
        
        if ((*arrow) < 1 || (*arrow) > 4){
            show_error_and_redraw("Выберите направление от 1 до 4!", show_field);
            continue;
        }

        (*y_simbol) = toupper(*y_simbol);
        y_ship = (*y_simbol) - 'A';
        (*x_ship) -= 1;

        delta_x = 0;
        delta_y = 0;

        if (ship_len != 1)  {
            if ((*arrow) == 1) delta_x = -1;
            else if ((*arrow) == 2) delta_y = 1;
            else if ((*arrow) == 3) delta_x = 1;
            else delta_y = -1;
        }

        if (can_place_ship((*x_ship), y_ship, ship_len, delta_x, delta_y) == 0){
            show_error_and_redraw("Недопустимое место для строительства корабля!\nНажмите Enter, чтобы продожить", show_field);
            continue;
        }
        break;
    }
    
    for (j = 0; j < ship_len; j++){
        show_field[(*x_ship)][y_ship] = 1;
        (*x_ship) += delta_x;
        y_ship += delta_y;
    }   
    create_forbidden_cells((*x_ship) - ship_len * delta_x, y_ship - ship_len * delta_y, (*x_ship) - delta_x, y_ship - delta_y);
    (*x_ship) = (*x_ship) - ship_len * delta_x + 1;
}

void write_ship_in_file(int num){       /*записывает обратботанные координаты в файл*/
    int x_ship = 0, arrow = 0, i = 0, j = 0;
    int **show_field = NULL;
    char y_simbol, filename[32];
    FILE *file;

    sprintf(filename, "%d_player_coords.txt", num);
    target_memory(&show_field, field_size);
    forbidden_cells = (int*)calloc(2 * len_max_ship * (len_max_ship + 1), sizeof(int));
    index_forbidden_cells = 0;

    if ((file = fopen(filename, "w")) != NULL){
        for (i = len_max_ship - 1; i >= 0; i--){
            for (j = 0; j < len_max_ship - i; j++){
                clear_screen();
                print_field(show_field, field_size);
                puts("");
                read_and_validate(show_field, &y_simbol, &x_ship, &arrow, i);
                fprintf(file, "%d %c%d %d\n", i + 1, y_simbol, x_ship, arrow);
            }
        }
        clear_screen();
        print_field(show_field, field_size);
        fclose(file);
    }
    else perror("Output opening error");
    free_memory(&show_field, field_size);
    free(forbidden_cells);
    printf("Расстановка сохренена! Нажмите Enter, чтобы продолжить.");
}

void auto_place_ships(){
    
}

void game(int is_player)  {
    int **field1 = NULL, **field2 = NULL, turn = 1;    
    int **shot_field1 = NULL, **shot_field2 = NULL;

    target_memory(&field1, field_size);
    target_memory(&field2, field_size);
    target_memory(&shot_field1, field_size);

    if (is_player == 1) {
        target_memory(&shot_field2, field_size);
        place_ships_on_field(field2, 2);
    }
    else{

    }
    place_ships_on_field(field1, 1);
    clear_screen();

    while (check_field(field1, field_size) == 1 && check_field(field2, field_size) == 1 ){
        if (turn == 1){
            shot_visualization(field1, shot_field1, field2, &turn);
        }
        else{
            shot_visualization(field2, shot_field2, field1, &turn);
        }
        puts("Нажмите Enter чтобы продожить");
        clear_input();
        clear_screen();
    }

    win(check_field(field1, field_size), field1, field2);

    free_memory(&field1, field_size);
    free_memory(&field2, field_size);
    free_memory(&shot_field1, field_size);
    if (is_player == 1) {free_memory(&shot_field2, field_size);}
}

void settings(void){
    FILE *file;
    clear_screen();

    if ((file = fopen("settings.txt", "r")) != NULL){
        while (fgets(str, sizeof(str), file) != NULL){
            fputs(str, stdout);
        }
        fclose(file);
    }
    else perror("Output opening error");
}

void title(void){
    clear_screen();
    printf("\033[36m");
    puts(" ____      _     _____  _____  _      _____  ____   _   _  ___  ____");
    puts("| __ )    / \\   |_   _||_   _|| |    | ____|/ ___| | | | ||_ _||  _ \\");
    puts("|  _ \\   / _ \\    | |    | |  | |    |  _|  \\___ \\ | |_| | | | | |_) |");
    puts("| |_) | / ___ \\   | |    | |  | |___ | |___  ___) ||  _  | | | |  __/");
    puts("|____/ /_/   \\_\\  |_|    |_|  |_____||_____||____/ |_| |_||___||_|");
    printf("\033[31m\n                                                           by whiskr");
    printf("\033[36m");
    puts("\n1 - PLAY\n2 - ENTER THE FIELD SIZE\n3 - PLACE PLAYER 1'S SHIPS\n4 - PLACE PLAYER 2'S SHIPS\n5 - INFORMATION\n6 - EXIT\n");
}

void enter_field_size(void){
    while (1){
        clear_screen();
        puts("Введите размер игрового поля (целое число >= 5)");
        if (scanf("%d", &field_size) != 1 || field_size <= 5){
            puts("Введите целое число! Нажмите Enter, чтобы продолжить!");
            clear_input();
            clear_input();
            continue;
        }
        len_max_ship = calculate_max_ship_len();
        break;
    }
}

void boot_menu(void){   
    int num = 0, key = 1;

    while (key){
        title();
        scanf("%d", &num);
        clear_input();
        printf("\033[0m");

        switch (num){
            case 1:
                game(1);
                key = 0;
                break;
            case 2:
                printf("\033[36m");
                enter_field_size();
                break;
            case 3:
                write_ship_in_file(num - 2);
                clear_input();
                continue;
            case 4:
                write_ship_in_file(num - 2);
                clear_input();
                continue;
            case 5:
                printf("\033[36m");
                settings();
                clear_input();
                continue;
            case 6:
                key = 0;
                break;
            default:
                puts("Введите цифру от 1 до 6!");
                clear_input();
        }
    }
}

int main(void){
    srand((unsigned)time(NULL));
    init_console();
    len_max_ship = calculate_max_ship_len();
    boot_menu();
    return 0;
}