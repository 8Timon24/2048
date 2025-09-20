#include <vector>
#include <iostream>
#include <random>
#include <iomanip>

using namespace std;
typedef vector<vector<int>> VVI;

pair<int, int> selectRandom();

random_device rd;
mt19937 gen(rd());

void spawnTiles(VVI &game_board) {
    //velikost je 4x4
    //Na random prazno polje rabimo spawnat 2 ali 4
    pair<int, int> kandidat = selectRandom();
    //izberemo mesto kamor bomo postavili stevilko
    while(game_board[kandidat.first][kandidat.second]) {kandidat = selectRandom();}
    //izberemo ali 2 ali 4
    uniform_int_distribution<> distrib(0, 1);
    game_board[kandidat.first][kandidat.second] = (distrib(gen) == 0) ? 2 : 4;
}

pair<int, int> selectRandom() {
    uniform_int_distribution<> distrib(0, 3);
    int x = distrib(gen); int y = distrib(gen);
    return make_pair(x, y);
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
                cout << "ZMAGA!!!" << endl;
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
            swap(g[i][j], g[j][i]);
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

pair<bool,bool> moveLeft(VVI &g) {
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

    return make_pair(premik1, premik2);
}


pair<bool, bool> moveRight(VVI &g) {
    reverse(g);
    pair<bool, bool> spr = moveLeft(g);
    reverse(g);
    return spr;
}

pair<bool, bool> moveUp(VVI &g) {
    transpose(g);
    pair<bool, bool> spr = moveLeft(g);
    transpose(g);
    return spr;
}

pair<bool, bool> moveDown(VVI &g) {
    transpose(g);
    pair<bool, bool> spr = moveRight(g);
    transpose(g);
    return spr;
}

void printBoard(const VVI &g) {
    cout << "-----------------\n";
    for (const auto& vrstica : g) {
        cout << "|";
        for (int el : vrstica) {
            if (el == 0) cout << "   |";
            else cout << setw(3) << el << "|";
        }
        cout << "\n";
    }
    cout << "-----------------\n";
}


int main() {
    VVI game_board(4, vector<int>(4, 0));
    spawnTiles(game_board);
    spawnTiles(game_board);
    printBoard(game_board);
    cout << "Dovoljeni premiki so: \n" << "w -> gor\n" << "s -> dol\n" << "a -> levo\n" << "d -> desno\n"; 
    while(true) {
        char premik;
        cin >> premik;
        pair<bool, bool> rez = {false, false};
        
        switch (premik){
            case 'w':
                rez = moveUp(game_board);
                break;
            case 's':
                rez = moveDown(game_board);
                break;
            case 'a':
                rez = moveLeft(game_board);
                break;
            case 'd':
                rez = moveRight(game_board);
                break;
            default:
                cout << "Pritisnili ste napacno crko, poskusite znova\n";
                break;
        }

        if (rez.first || rez.second) {
            spawnTiles(game_board);
        }
        bool jeKonec = isOver(game_board);
        
        printBoard(game_board);
        
        if(jeKonec) break;

    }

    return 0;
}
