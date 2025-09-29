#include <iostream>
#include <windows.h>
#include <fstream>
#include <conio.h>
#include <string>
using namespace std;

const int sizeField = 10;

const int KILL = 5;
const int MISS = 6;
const int HIT = 7;


//{======================================================

bool checkWin(int field[sizeField][sizeField]) {
    for (int i = 0; i < sizeField; i++) {
        for (int j = 0; j < sizeField; j++) {
            if (field[i][j] == 1 || field[i][j] == 2 || field[i][j] == 3 || field[i][j] == 4) {
                return false;
            }
        }
    }
    return true;
}

//======================================================}

//{======================================================

void show(int field[sizeField][sizeField]) {
    cout << "  ";
    for (int j = 0; j < sizeField; j++) {
        cout << j << " ";
    }
    cout << endl;

    for (int i = 0; i < sizeField; i++) {
        cout << i << " ";
        for (int j = 0; j < sizeField; j++) {
            if (field[i][j] == KILL) {
                cout << "X ";
            }
            else if (field[i][j] == MISS) {
                cout << "O ";
            }
            else if (field[i][j] == HIT) {
                cout << "/ ";
            }
            else {
                cout << "* ";
            }
        }cout << endl;
    }
}

//======================================================}

//{======================================================

bool outField(int field[sizeField][sizeField], int x, int y, int size, int direction) {
    if (direction == 1) { //Горизонтально
        if (x + size > sizeField) { //Проверка выхода за границы
            return false;
        }
        for (int i = 0; i < size; i++) {
            if (field[y][x + i] != 0) {
                return false;
            }
        }
    }
    else if (direction == 2) { //Вертикально
        if (y + size > sizeField) {
            return false;
        }
        for (int i = 0; i < size; i++) {
            if (field[y + i][x] != 0) {
                return false;
            }
        }
    }
    return true;
}

//======================================================}

//{======================================================

void input(int field[sizeField][sizeField], int player) {
    while (true) {
        show(field);
        if (checkWin(field) == true) {
            break;
        }
        cout << "Игрок: " << player << endl;
        int x, y;
        cout << "x(зліва направо): ";
        cin >> x;
        cout << "y(зверху вниз): ";
        cin >> y;

        if (field[y][x] == 1) {
            cout << "Вбив\n";
            field[y][x] = KILL;
        }
        else if (field[y][x] == 2 || field[y][x] == 3 || field[y][x] == 4) {
            cout << "Підбитий\n";
            field[y][x] = HIT;
        }
        else if (field[y][x] == 0) {
            field[y][x] = MISS;
            break;
        }
        else {
            cout << "Уже был такой ход\n";
        }
        system("cls");// system("clear");
    }
}

//======================================================}

//{======================================================

void showShip(int field[sizeField][sizeField]) {
    cout << "  ";
    for (int j = 0; j < sizeField; j++) { cout << j << " "; }
    cout << endl;

    for (int i = 0; i < sizeField; i++) {
        cout << i << " ";
        for (int j = 0; j < sizeField; j++) {
            if (field[i][j] == 1 || field[i][j] == 2 || field[i][j] == 3 || field[i][j] == 4) {
                cout << "@ ";
            }
            else {
                cout << "* ";
            }
        }cout << endl;
    }
}

//======================================================}

//{======================================================

void placeShip(int field[sizeField][sizeField], int x, int y, int size, int direction, int ship) {
    if (direction == 1) {
        for (int i = 0; i < size; i++) {
            field[y][x + i] = ship;
        }
    }
    else if (direction == 2) {
        for (int i = 0; i < size; i++) {
            field[y + i][x] = ship;
        }
    }
}

//======================================================}

//{======================================================

void Ships(int field[sizeField][sizeField], int player) {
    int sizes[] = { 4, 3, 2, 1 };
    for (int i = 0; i < 4; i++) {
        int size = sizes[i];
        while (true) {
            showShip(field);
            cout << "Игрок " << player << " расставляем корабль размером " << size << endl;
            int x, y, direction;
            cout << "Введите x(зліва направо): ";
            cin >> x;
            cout << "Введите y(зверху вниз): ";
            cin >> y;
            cout << "Введите направление (1 - горизонтально, 2 - вертикально): ";
            cin >> direction;
            if (outField(field, x, y, size, direction) == true) {
                placeShip(field, x, y, size, direction, size);
                break;
            }
        }
        system("cls"); // system("clear");
    }
}

//======================================================}

const int appleElm = 2, snakeElm = 1;

struct position {
    int x, y;
};

void screen(int mas[15][15], int sizeI, int sizeJ) {
    system("cls"); // очистка экрана
    for (int i = 0; i < sizeI; i++) {
        for (int j = 0; j < sizeJ; j++) {
            if (i == 0 || i == sizeI - 1 || j == 0 || j == sizeI - 1) {
                cout << "#  ";
            }
            else if (mas[i][j] == snakeElm) {
                cout << "@  ";
            }
            else if (mas[i][j] == appleElm) {
                cout << "0  ";
            }
            else {
                cout << "   ";
            }
        }
        cout << "\n";
    }
}


//{======================================================

struct Player {
    string nickname;
    int score;
};

void showTop(string file, Player stats) {
    int choice;
    string str;
    ifstream ifile(file);
    cout << "1 - Вивести інформацію про всіх гравців | 2 - Вивести набрание PTS\n";
    cin >> choice;
    if (choice == 1) {
        cout << "Все игроки: ";
        while (getline(ifile, str)) {
            cout << str << "\n";
        }
    }
    else if (choice == 2) {
        cout << stats.nickname << " " << stats.score;
    }
}

//======================================================}



int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand(static_cast<int>(time(0)));

    string file = "file.txt";
    string str;
    ifstream fin(file);

    int choice, score = 0, index = 0, size;

    Player statsP;

    cout << "Введите ник: ";
    cin >> statsP.nickname;


    cout << "1 - змейка | 2 - Морський бій\n";
    cin >> choice;

    if (choice == 1) {

        const int sizeI = 15;
        const int sizeJ = 15;
        int direction = 4;
        int snakeLength = 3;
        int NumOfApple = 0;

        int mas[15][15] = { 0 };
        position snake[100] = { {5, 6}, {5, 7}, {5, 8} };
        position apple[3];

        cout << "Управление (WASD), q - выход\n";

        while (true) {
            while (NumOfApple < 3) {
                int a = rand() % (sizeI - 2) + 1;
                int b = rand() % (sizeJ - 2) + 1;
                bool conflict = false;

                // Проверка пересечения с телом змейки
                for (int i = 0; i < snakeLength; i++) {
                    if (snake[i].x == b && snake[i].y == a) {
                        conflict = true;
                        break;
                    }
                }

                // Проверка пересечения с уже существующими яблоками
                if (conflict == false) {
                    for (int i = 0; i < NumOfApple; i++) {
                        if (apple[i].x == b && apple[i].y == a) {
                            conflict = true;
                            break;
                        }
                    }
                }

                if (conflict == false) {
                    apple[NumOfApple].x = b;
                    apple[NumOfApple].y = a;
                    NumOfApple++;
                }
            }

            // Чтение нажатия клавиш
            if (_kbhit() == true) {
                char ch = _getch();
                if ((ch == 'w') || (ch == 'W')) {
                    if (direction != 2) {
                        direction = 1;
                    }
                }
                else if ((ch == 's') || (ch == 'S')) {
                    if (direction != 1) {
                        direction = 2;
                    }
                }
                else if ((ch == 'a') || (ch == 'A')) {
                    if (direction != 4) {
                        direction = 3;
                    }
                }
                else if ((ch == 'd') || (ch == 'D')) {
                    if (direction != 3) {
                        direction = 4;
                    }
                }
                else if ((ch == 'q') || (ch == 'Q')) {
                    break;
                }
            }

            // Движение змейки
            for (int i = snakeLength - 1; i > 0; i--) {
                snake[i] = snake[i - 1];
            }

            if (direction == 1) {
                snake[0].y = snake[0].y - 1;
            }
            else if (direction == 2) {
                snake[0].y = snake[0].y + 1;
            }
            else if (direction == 3) {
                snake[0].x = snake[0].x - 1;
            }
            else if (direction == 4) {
                snake[0].x = snake[0].x + 1;
            }

            // Очистка игрового поля
            for (int i = 0; i < sizeI; i++) {
                for (int j = 0; j < sizeJ; j++) {
                    mas[i][j] = 0;
                }
            }

            // Размещение змейки на поле
            for (int i = 0; i < snakeLength; i++) {
                mas[snake[i].y][snake[i].x] = 1;
            }

            // Размещение яблок
            for (int i = 0; i < NumOfApple; i++) {
                mas[apple[i].y][apple[i].x] = 2;
            }

            // Проверка съедения яблока
            for (int i = 0; i < NumOfApple; i++) {
                if (snake[0].x == apple[i].x && snake[0].y == apple[i].y) {
                    snake[snakeLength] = snake[snakeLength - 1];// новый сегмент
                    snakeLength++;
                    for (int j = i; j < NumOfApple - 1; j++) {
                        apple[j] = apple[j + 1];
                    }
                    NumOfApple--;
                    score += 10;
                    break;
                }
            }

            screen(mas, sizeI, sizeJ);
            Sleep(100);

            for (int i = 1; i < snakeLength; i++) {
                if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
                    fin.close();
                    statsP.score = score;
                    ofstream fout(file, ios::app);
                    fout << statsP.nickname << " ";
                    fout << statsP.score << "\n";
                    cout << "Game Over!\n";
                    showTop(file, statsP);
                    return 0;
                }
            }

            // Проверка выхода за границы
            if (snake[0].x < 1 || snake[0].x >= sizeJ - 1 || snake[0].y < 1 || snake[0].y >= sizeI - 1) {
                fin.close();
                statsP.score = score;
                ofstream fout(file, ios::app);
                fout << statsP.nickname << " ";
                fout << statsP.score << "\n";
                cout << "Game Over!\n";
                showTop(file, statsP);
                return 0;
            }

            // Победа, если длина змейки достигла 50
            if (snakeLength >= 50) {
                cout << "You Win!\n";
                showTop(file, statsP);
                return 0;
            }
        }
        showTop(file, statsP);
    }






    else if (choice == 2) {
        int field[sizeField][sizeField] = { 0 };
        int fieldSecond[sizeField][sizeField] = { 0 };

        Ships(field, 1);
        for (int i = 1; i < 4; i++) {
            cout << i << " ";
            Sleep(1000);
        }
        system("cls");
        Ships(fieldSecond, 2);

        while (true) {
            input(fieldSecond, 1);
            if (checkWin(fieldSecond) == true) {
                cout << "Игрок 1 победил!\n";
                break;
            }
            system("cls"); //system("clear");
            


            input(field, 2);
            if (checkWin(field) == true) {
                cout << "Игрок 2 победил!\n";
                break;
            }
            system("cls");// system("clear");
        }
    }
    
    statsP.score = score;
    fin.close();
    ofstream fout(file, ios::app);
    fout << statsP.nickname << " ";
    fout << statsP.score << "\n";

    return 0;
}