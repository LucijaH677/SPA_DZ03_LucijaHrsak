#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include "dijkstra.h"
using namespace std;

//zadatak 1, bez zidova

void drawGrid(int grid[20][40], pair<int, int> current, pair<int, int> dest) { //crta 20*40 grid
    cout << "\033[H"; // move cursor to top-left

    for (int r = 0; r < 20; r++) {
        for (int c = 0; c < 40; c++) {
            if (r == current.first && c == current.second)
                cout << "X ";
            else if (r == dest.first && c == dest.second)
                cout << "Y ";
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
            if (rp > 0 and re > 0 and ce> 0 and cp > 0)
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

    int row_player, collum_player, row_ending, collum_ending;
    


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

  



    } while (!input_check(row_player,collum_player,row_ending,collum_ending));
   

    row_player--;
    collum_player--;
    row_ending--;
    collum_ending--;


    int grid[20][40] = {};  

    pair<int, int> src = { row_player, collum_player };
    pair<int, int> dest = { row_ending, collum_ending };

    vector<pair<int, int>> path = dijkstra(grid, src, dest);



    for (int i = 0; i < path.size(); i++) {     //for each thing u path-u, nacrtaj grid na ekran i cekaj 100 milisekundi
        pair<int, int> pos = path[i];
        drawGrid(grid, pos, dest);
        this_thread::sleep_for(chrono::seconds(1));
    }





	return 0;
}