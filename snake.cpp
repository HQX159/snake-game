#include <iostream>
#include <windows.h>
#include <conio.h>
#include <time.h>
#include <fstream>

#define SIZE 25

// ====================== 蛇类 ======================
class Snake {
public:
    int x[200], y[200];//蛇身体坐标 
    int length;//长度 
    char dir;//方向 

    Snake() {
        length = 3;
        dir = 'd';
        x[0] = SIZE / 2;
        y[0] = SIZE / 2;
    }

    void move() { 
        for (int i = length - 1; i > 0; i--) {
            x[i] = x[i - 1];
            y[i] = y[i - 1];
        }
        switch (dir) {
            case 'w': y[0]--; break;
            case 's': y[0]++; break;
            case 'a': x[0]--; break;
            case 'd': x[0]++; break;
        }
    }//移动 

    void grow() {
        length++;
    }
};

// ====================== 食物类 ======================
class Food {
public:
    int x, y;

    void spawn(){
        x = rand() % (SIZE - 2) + 1;
        y = rand() % (SIZE - 2) + 1;
    }
};//随机刷新 

// ====================== 游戏类 ======================
class Game {
private:
    Snake snake;//游戏里面有一条蛇 
    Food food;//游戏里面有一个食物 
    bool gameOver;//游戏是否结束 
    HANDLE hConsole; 
    int highScore;//最高分 

    // 私有辅助函数：先定义，后面的函数才能调用
    void hideCursor() {
        CONSOLE_CURSOR_INFO cursorInfo;
        cursorInfo.dwSize = 1;
        cursorInfo.bVisible = FALSE;
        SetConsoleCursorInfo(hConsole, &cursorInfo);
    }

    void setCursor(int x, int y) {
        COORD coord = { (SHORT)x, (SHORT)y };
        SetConsoleCursorPosition(hConsole, coord);
    }

    void checkCollision() {
        if (snake.x[0] <= 0 || snake.x[0] >= SIZE - 1 ||
            snake.y[0] <= 0 || snake.y[0] >= SIZE - 1)
            gameOver = true;

        for (int i = 1; i < snake.length; i++) {
            if (snake.x[0] == snake.x[i] && snake.y[0] == snake.y[i])
                gameOver = true;
        }
    }

    void checkEatFood() {
        if (snake.x[0] == food.x && snake.y[0] == food.y) {
            snake.grow();
            food.spawn();
        }
    }

    void draw() {
        setCursor(0, 0);
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (i == 0 || i == SIZE - 1 || j == 0 || j == SIZE - 1)
                    std::cout << "#";
                else if (i == snake.y[0] && j == snake.x[0])
                    std::cout << "O";
                else if (i == food.y && j == food.x)
                    std::cout << "*";
                else {
                    bool isBody = false;
                    for (int k = 1; k < snake.length; k++) {
                        if (snake.x[k] == j && snake.y[k] == i) {
                            std::cout << "o";
                            isBody = true; break;
                        }
                    }
                    if (!isBody) std::cout << " ";
                }
            }
            std::cout << "\n";
        }
        std::cout << "\nScore: " << snake.length - 3 << "\n";
        std::cout<<"High Score:"<<highScore<<"\n";
        std::cout << "Controls: W/A/S/D Move | X Exit";
    }

    void input() {
        if (_kbhit()) {
            char c = _getch();
            if (c == 'w' || c == 'W') { if (snake.dir != 's') snake.dir = 'w'; }
            if (c == 's' || c == 'S') { if (snake.dir != 'w') snake.dir = 's'; }
            if (c == 'a' || c == 'A') { if (snake.dir != 'd') snake.dir = 'a'; }
            if (c == 'd' || c == 'D') { if (snake.dir != 'a') snake.dir = 'd'; }
            if (c == 'x' || c == 'X') gameOver = true;
        }
    }
    void loadHighScore() {
        std::ifstream file("highscore.txt");
        if (file.is_open()) {
            file >> highScore;
            file.close();
        } else {
            highScore = 0;
        }
    }
    void saveHighScore(int score) {
        if (score > highScore) {
            highScore = score;
            std::ofstream file("highscore.txt");
            if (file.is_open()) {
                file << highScore;
                file.close();
            }
        }
    }
public:
    // 构造函数
    Game() {
        gameOver = false;
        hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        hideCursor();
        srand(time(0));
        food.spawn();
        loadHighScore();
    }

    // 公共函数：可以被外部调用，且定义在run()之前
    void startScreen() {
        system("cls");
        std::cout << "******************************************\n";
        std::cout << "*           SNAKE GAME                   *\n";
        std::cout << "******************************************\n";
        std::cout << "*  Instructions:                         *\n";
        std::cout << "*  - Use W/A/S/D keys to control direction*\n";
        std::cout << "*  - Eat food(*) to gain points          *\n";
        std::cout << "*  - Avoid walls and yourself            *\n";
        std::cout << "*  - Press X to quit game                *\n";
        std::cout << "******************************************\n";
        std::cout << "*      Press any key to start            *\n";
        std::cout << "******************************************\n";
        _getch();
    }//开始界面 

    bool gameOverScreen(int score) {
        saveHighScore(score);
		system("cls");
        std::cout << "******************************************\n";
        std::cout << "*            GAME OVER                   *\n";
        std::cout << "******************************************\n";
        std::cout << "*          Final Score: " << score << "              *\n";
        std::cout << "******************************************\n";
        std::cout << "*          Play again?                   *\n";
        std::cout << "*          Y - Yes                       *\n";
        std::cout << "*          N - No                        *\n";
        std::cout << "******************************************\n";
     //结束界面 
        while (true) {
            if (_kbhit()) {
                char c = _getch();
                if (c == 'y' || c == 'Y') return true;
                if (c == 'n' || c == 'N') return false;
            }
        }
    }

    void run() {
        startScreen(); // 现在startScreen()已经在前面定义好了，不会报错
        while (!gameOver) {
            draw();
            input();
            snake.move();
            checkCollision();
            checkEatFood();
            int speed =120-(snake.length - 3)*5;
            if(speed<40)speed=40;
            Sleep(120);
        }
    }
    //运行游戏 
    int getScore() { return snake.length - 3; }
};

// ====================== 主函数 ======================
int main() {
    bool playAgain = true;
    while (playAgain) {
        Game game;
        game.run();
        playAgain = game.gameOverScreen(game.getScore());
    }

    system("cls");
    std::cout << "******************************************\n";
    std::cout << "*       Thank you for playing!           *\n";
    std::cout << "******************************************\n";
    return 0;
}
