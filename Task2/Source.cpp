#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include "dijkstra.h"
using namespace std;

// zadatak 2 sa crtanjem zidova
// program se nekad raspadne ako je broj zidova prevelik :P



void generate_walls(int grid[20][40], int num_walls, pair<int, int> src, pair<int, int> dest) {

    for (int i = 0; i < num_walls; i++) {
        // Random start position
        int start_row = rand() % 20;
        int start_collum = rand() % 40;

        // 0 = horizontal, 1 = vertical
        int direction = rand() % 2;

        // Random length between 2 and 10
        int length = 2 + rand() % 9;

        for (int j = 0; j < length; j++) {
            int r = start_row;
            int c = start_collum;

            if (direction == 1)
                r = start_row + j;
            else
                c = start_collum + j;

            if (r < 0 || r >= 20 || c < 0 || c >= 40) continue;

            if (make_pair(r, c) == src)  continue;
            if (make_pair(r, c) == dest) continue;

            grid[r][c] = 1;
        }

    }
}
void drawGrid(int grid[20][40], pair<int, int> current, pair<int, int> dest) {
    cout << "\033[H";

    for (int r = 0; r < 20; r++) {
        for (int c = 0; c < 40; c++) {
            if (r == current.first && c == current.second)
                cout << "X ";
            else if (r == dest.first && c == dest.second)
                cout << "Y ";
            else if (grid[r][c] == 1)
                cout << "# ";
            else
                cout << ". ";
        }
        cout << "\n";
    }
    cout.flush();
}
bool input_check(int rp, int cp, int re, int ce) {
    bool ispravno = false;

    if (rp <= 20 and re <= 20)
    {
        if (cp <= 40 and ce <= 40)
        {
            if (rp > 0 and re > 0 and ce > 0 and cp > 0)
            {
                ispravno = true;
            }
            else
            {
                cout << "Unesite pozitivne vrijdnost" << endl;
            }

        }
        else
        {
            cout << "Problem u unosu stupaca, pokusajte ponovo" << endl;
        }

    }

    else
    {
        cout << "Problem u unosu redaka, pokusajte ponovo" << endl;
    }


    return ispravno;

}




int main() {

    srand(time(nullptr));

    int row_player, collum_player, row_ending, collum_ending;
    int num_walls;
    



    do
    {
        cout << "Unesite redak za igraca: ";
        cin >> row_player;
        cout << "Unesite stupac za igraca: ";
        cin >> collum_player;
        cout << "Unesite redak za cilj: ";
        cin >> row_ending;
        cout << "Unesite stupac za cilj: ";
        cin >> collum_ending;
    } while (!input_check(row_player, collum_player, row_ending, collum_ending));

    cout << "Unesite broj zidova: ";
    cin >> num_walls;

    row_player--;
    collum_player--;
    row_ending--;
    collum_ending--;


    int grid[20][40] = {};

    pair<int, int> src = { row_player, collum_player };
    pair<int, int> dest = { row_ending, collum_ending };
    generate_walls(grid, num_walls, src, dest);


    vector<pair<int, int>> path = dijkstra(grid, src, dest);



    for (int i = 0; i < path.size(); i++) {     //for each thing u path-u, nacrtaj grid na ekran i cekaj 100 milisekundi
        pair<int, int> pos = path[i];
        drawGrid(grid, pos, dest);
        this_thread::sleep_for(chrono::milliseconds(100));
    }





    return 0;
}