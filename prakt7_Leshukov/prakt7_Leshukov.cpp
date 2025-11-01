#include <iostream>
#include <conio.h>     
#include <windows.h>  
#include <cstdlib>     
      
using namespace std;
int width = 20;
int height = 20;

struct SnakeNode {
    int x, y;
    SnakeNode* next;
};
enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };

SnakeNode* head = nullptr;
Direction dir = STOP;
int foodx, foody;
bool game_over = false;

void init() {
    head = new SnakeNode;
    head->x = width / 2;
    head->y = height / 2;
    head->next = nullptr;
}

void spawnFood() {
    
    foodx = rand() % width;
    foody = rand() % height;
}

void addTail() {
    SnakeNode* cur = head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    SnakeNode* tail = new SnakeNode;
    tail->x = cur->x;
    tail->y = cur->y;
    tail->next = nullptr;
    cur->next = tail;
}

void clearSnake() {
    while (head != nullptr) {
        SnakeNode* tmp = head;
        head = head->next;
        delete tmp;
    }
}

bool isSnake(int x, int y) {
    SnakeNode* current = head;
    while (current != nullptr) {
        if (current->x == x && current->y == y) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void draw() {
    system("cls"); 
    // верхняя граница
    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // левая граница
            if (x == 0) cout << "#"; 

            if (head->x == x && head->y == y) {
                cout << "@"; 
            }
            else if (isSnake(x, y)) {
                cout << "o"; 
            }
            else if (x == foodx && y == foody) {
                cout << "*"; 
            }
            else {
                cout << " ";
            }
            // правая границeа
            if (x == width - 1) {
                cout << "#"; 
            } 
        }
        cout << endl;
    }

    // нрижняя граница
    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;
    cout << "Управление wasd." << endl;
}


void input() {
    if (_kbhit()) { 
        switch (_getch()) {
            case 'a': case 'A': if (dir != RIGHT) dir = LEFT; 
                break;
            case 'd': case 'D': if (dir != LEFT) dir = RIGHT;
                break;
            case 'w': case 'W': if (dir != DOWN) dir = UP; 
                break;
            case 's': case 'S': if (dir != UP) dir = DOWN; 
                break;
        
        }
    }
}

void logic() {
    // старые
    int prevX = head->x;
    int prevY = head->y;
    switch (dir) {
        case LEFT:  head->x--; 
            break;
        case RIGHT: head->x++; 
            break;
        case UP:    head->y--; 
            break;
        case DOWN:  head->y++;
            break;
        default:
            break;
    }
    // удар об стенуэ
    if (head->x < 0 || head->x >= width || head->y < 0 || head->y >= height) {
        game_over = true;
        return;
    }
    // удар об ьело
    SnakeNode* cur = head->next; 
    while (cur != nullptr) {
        if (head->x == cur->x && head->y == cur->y) {
            game_over = true;
            return;
        }
        cur = cur->next;
    }
    cur = head->next;
    while (cur != nullptr) {
        int tempX = cur->x;
        int tempY = cur->y;
        cur->x = prevX;
        cur->y = prevY;
        prevX = tempX;
        prevY = tempY;
        cur = cur->next;
    }

    // проверка на еду
    if (head->x == foodx && head->y == foody) {
        addTail();          
        spawnFood();        
    }
}


int main() {
    setlocale(LC_ALL,"ru");
    init();
    spawnFood();
    while (!game_over) {
        draw();
        input();
        logic();
        Sleep(150); 
    }
    cout << "Игра окончена" << endl;
    clearSnake(); 
    return 0;
}