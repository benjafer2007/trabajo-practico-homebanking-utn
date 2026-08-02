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
        srand(time(0));
        system("cls");
        
        for (int t = 0; t < 2; t++){
            for (int i = 1; i <= 5; i++){
                cout << "\rCargando: [";
                for (int j = 0; j < i; j++) cout << "\xDB\xDB";
                for (int j = i; j < 5; j++) cout << "  ";
                cout << "]";
                Espera(1000);
            }
            cout << " Listo!\n";
            cout << "Su token es " << (100000 + rand() % 900000) << "\n\n";
            Espera(3000); // MERGE: baje de 5000 a 3000 ms para no hacer tan lenta la demo
        }
        
        cout << "Volviendo al menu principal...";
        Espera(2000);
        // MERGE: el Void_Token.cpp original terminaba con system("cls") y el
        // programa quedaba "colgado". Ahora vuelve al menu principal.
    }
}