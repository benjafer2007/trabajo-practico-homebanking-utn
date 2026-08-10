#include <iostream>
#include "Screen.h"
#include <fstream>
#include <string.h>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;
using namespace Screen;

namespace token{

    void token(){
        SetConsoleOutputCP(437);
        srand(time(0));
        
        for (int t = 0; t < 2; t++){
            for (int i = 1; i <= 5; i++){
                _gotoxy(10,5);
                cout << "Cargando: [";
                for (int j = 0; j < i; j++) cout << "\xDB\xDB";
                for (int j = i; j < 5; j++) cout << "  ";
                cout << "]";
                Sleep(1000);
            }
            _gotoxy(10,6);
            cout << "Listo!";
            _gotoxy(10,7);
            cout << "Su token es " << (100000 + rand() % 900000);
            Sleep(3000); // MERGE: baje de 5000 a 3000 ms para no hacer tan lenta la demo
            limpiar();
        }
        _gotoxy(10,10);
        cout << "Volviendo al menu principal...";
        Sleep(2000);
        // MERGE: el Void_Token.cpp original terminaba con system("cls") y el
        // programa quedaba "colgado". Ahora vuelve al menu principal.
    }
}