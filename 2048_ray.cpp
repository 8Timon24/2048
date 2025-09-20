#include <raylib.h>
#include <vector>
#include <iostream>
#include <random>
#include <iomanip>


typedef std::vector<std::vector<int>> VVI;

std::random_device rd;
std::mt19937 gen(rd());

Color transparentRed = {255, 0, 0, 180};
Color transparentWhite = {255, 255, 255, 200};
std::pair<int, int> selectRandom() {
    std::uniform_int_distribution<> distrib(0, 3);
    int x = distrib(gen); int y = distrib(gen);
    return std::make_pair(x, y);
}

void spawnTiles(VVI &game_board) {
    //velikost je 4x4
    //Na random prazno polje rabimo spawnat 2 ali 4
    std::pair<int, int> kandidat = selectRandom();
    
    //izberemo mesto kamor bomo postavili stevilko
    while(game_board[kandidat.first][kandidat.second]) {kandidat = selectRandom();}
    
    //izberemo ali 2 ali 4
    std::uniform_int_distribution<> distrib(0, 1);
    game_board[kandidat.first][kandidat.second] = (distrib(gen) == 0) ? 2 : 4;
}

bool isOver(VVI &g) {
    bool jeProstor = false;
    //prevermo ce je se kaksna prazna celica v katero se lahko spawna stevilka
    for (const auto& vrstica : g) {
        for (int el : vrstica) {
            if (el == 0) {
                jeProstor = true;
                break;
            }
            if (el == 2048) {
                std::cout << "ZMAGA!!!" << std::endl;
                return true;
            }
        }
    }
    if (jeProstor) return false;
    bool mozenPremik = false;


    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            if (g[i][j] == g[i][j+1]) mozenPremik = true;
        }
    }


    for (int j = 0; j < 4; j++) {
        for (int i = 0; i < 3; i++) {
            if (g[i][j] == g[i+1][j]) mozenPremik = true;
        }
    }

    if (mozenPremik) return false;
    else return true;
}

void transpose(VVI& g) {
    for (int i = 0; i < 4; i++) {
        for (int j = i + 1; j < 4; j++) {
            std::swap(g[i][j], g[j][i]);
        }
    }
}

void reverse(VVI &g) {
    for (int i = 0; i < g.size(); i++) {
        int n = g[i].size();
        for (int j = 0; j < n / 2; j++) {
            int tmp = g[i][j];
            g[i][j] = g[i][n - 1 - j];
            g[i][n - 1 - j] = tmp;
        }
    }
}

std::pair<bool,bool> moveLeft(VVI &g) {
    bool premik1 = false, premik2 = false;
    //Kompresija
    for (int i = 0; i < 4; i++) {
        int poz = 0;
        for (int j = 0; j < 4; j++) {
            if (g[i][j] != 0) {
                if (j != poz) {
                    g[i][poz] = g[i][j];
                    g[i][j] = 0;
                    premik1 = true;
                }
                poz++;
            }
        }
    }

    //Združevanje
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            if (g[i][j] == g[i][j+1] && g[i][j] != 0) {
                g[i][j] *= 2;
                g[i][j+1] = 0;
                premik2 = true;
            }
        }
    }

    //Druga kompresija
    for (int i = 0; i < 4; i++) {
        int poz = 0;
        for (int j = 0; j < 4; j++) {
            if (g[i][j] != 0) {
                if (j != poz) {
                    g[i][poz] = g[i][j];
                    g[i][j] = 0;
                }
                poz++;
            }
        }
    }

    return std::make_pair(premik1, premik2);
}

std::pair<bool, bool> moveRight(VVI &g) {
    reverse(g);
    std::pair<bool, bool> spr = moveLeft(g);
    reverse(g);
    return spr;
}

std::pair<bool, bool> moveUp(VVI &g) {
    transpose(g);
    std::pair<bool, bool> spr = moveLeft(g);
    transpose(g);
    return spr;
}

std::pair<bool, bool> moveDown(VVI &g) {
    transpose(g);
    std::pair<bool, bool> spr = moveRight(g);
    transpose(g);
    return spr;
}

void reset(VVI &g) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            g[i][j] = 0;
        }
    }
    spawnTiles(g);
    spawnTiles(g);
}

Color GetTileColor(int value) {
    if (value == 0) return (Color){ 200, 200, 200, 255 }; // prazno polje = svetlo sivo

    int zacR = 13;
    int zacG = 183;
    int zacB = 210;

    int level = 0;
    float faktor = 1.0f - 0.04f * (float)log2((float)value); 
    
    if (faktor < 0.3f) faktor = 0.3f; 

    return (Color){(unsigned char)(zacR * faktor),(unsigned char) (zacG * faktor),(unsigned char) (zacB * faktor), 255};
}

int getScore (VVI&g) {
    int sum = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            sum += g[i][j];
        }
    }
    return sum;
}




int main() {
    InitWindow(800, 800, "2048");
    SetTargetFPS(144);
    int startLineX = 200, startLineY = 200;
    int incrX = 200, incrY = 200;
    int startGameX = 80; int dimNumber = 75;
    int startGameY = 70;
    int numOfMoves = 0;
    int score = 0;
    Rectangle kvadratki[16] = {0};
    for (int i = 0; i < 16; i++) {
        kvadratki[i].x = 200*(i%4); kvadratki[i].width = 199;
        kvadratki[i].y = 200*(i/4); kvadratki[i].height = 199;
    }
    
    VVI game_board(4, std::vector<int>(4, 0));
    spawnTiles(game_board);
    spawnTiles(game_board);

    bool wrongKey = false, gameOver = false;

    while (!WindowShouldClose()) {
        int premik = GetKeyPressed();
        std::pair<bool, bool> rez = {false, false};
        
        if (!gameOver) {
            if (premik != 0) {  // nekaj je bilo pritisnjeno
                switch (premik) {
                    case KEY_W:
                        wrongKey = false; // resetiramo opozorilo
                        rez = moveUp(game_board);
                        numOfMoves++;
                        break;
                    case KEY_S:
                        wrongKey = false;
                        rez = moveDown(game_board);
                        numOfMoves++;
                        break;
                    case KEY_A:
                        wrongKey = false;
                        rez = moveLeft(game_board);
                        numOfMoves++;
                        break;
                    case KEY_D:
                        wrongKey = false;
                        rez = moveRight(game_board);
                        numOfMoves++;
                        break;
                    default:
                        wrongKey = true; 
                        break;
                }
            }

            if (rez.first || rez.second) {
                spawnTiles(game_board);
            } 

            gameOver = isOver(game_board);
            if (gameOver) score = getScore(game_board);
        } else {
            if (premik == KEY_ESCAPE) break;
            if (premik == KEY_R) {
                reset(game_board);
                gameOver = false;
                wrongKey = false;
            }
        }
        
        BeginDrawing();
        ClearBackground(WHITE);

        //NAVPICNE CRTE
        for (int i = 0; i < 3; i++) {
            int x = startLineX + i * incrX;
            DrawLine(x, 0, x, 800, BLACK);
        }
        //VODORAVNE CRTE
        for (int i = 0; i < 3; i++) {
            int y = startLineY + i * incrY;
            DrawLine(0, y, 800, y, BLACK);
        }
        for (int i = 0; i < 16; i++) {
            int st = game_board[i / 4][i % 4];
            Color barva = GetTileColor(st);
            DrawRectangleRec(kvadratki[i], barva);
            DrawText(TextFormat("%d", st), kvadratki[i].x + kvadratki[i].width/2 - 15,kvadratki[i].y + kvadratki[i].height/2 - 15, 30, WHITE);
        }

        // opozorilo za napačno tipko (ostane dokler ni pritisnjena prava tipka)
        if (wrongKey) {
            DrawRectangle(0, 0, 800, 800, (Color){0, 0, 0, 100});
            DrawRectangle(245, 375, 310, 60, transparentRed);
            DrawText("You pressed the wrong key:\nw-up, a-left, s-down, d-right!", 255, 385, 20, transparentWhite);
        }

        if (gameOver) {
            DrawRectangle(0, 0, 800, 800, (Color){0, 0, 0, 100});
            DrawRectangle(245, 375, 310, 155, transparentRed);
            DrawText("GAME OVER!!", 270, 385, 40, transparentWhite);
            DrawText("Press ESC to quit", 285, 430, 20, transparentWhite);
            DrawText("Press R to start again", 285, 450, 20, transparentWhite);
            DrawText(TextFormat("SCORE: %d", score), 285, 470, 20, transparentWhite);
            DrawText(TextFormat("Number of moves: %d", numOfMoves), 285, 490, 20, transparentWhite);
        }

        EndDrawing();
}


    CloseWindow();
    return 0;
}
