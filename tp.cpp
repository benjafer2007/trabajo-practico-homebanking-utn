#include <iostream>
#include <string.h>
#include "funciones.h"
#include "id.h"
#include "Screen.h"
using namespace Screen;
using namespace id;
using namespace std;

void login();

int main(int argc, char const *argv[]){
    login();
    return 0;
}


void login(){
    system("mode con cols=101 lines=31");
    BloquearCambioTamano();
    SetConsoleTitle("doppel");
    int auxDni;
    char auxUsuario[20];
    char auxContrasena[20];

    bool estado = false;
    bool usuarioTF=false, contrasenaTF=false, dniTF = false;
    for (int i = 0; i < 4; i++){
        if (usuarioTF && contrasenaTF && dniTF){
            limpiar();
            _gotoxy(10,5);
            cout<<"bienvenido (:";
            Sleep(1000);
            funciones::menuPrincipal();    
            cout <<"chau";
            exit(0);
        }
        else{
            cin.ignore();
            _gotoxy(10,17);
            cout << "(" << i+1 << "/3) intentos restantes";
            _gotoxy(10,5);
            if(usuarioTF)cout<<"ingrese nombre de usuario: "<<auxUsuario;
                
            else{ 
                cout <<"ingrese nombre de usuario: ";
                cin.getline(auxUsuario,20);
            }
            _gotoxy(10,7);
            if(contrasenaTF){cout<<"ingrese contrasena: "<<auxContrasena;
 
            }
            else{   cout <<"ingrese contrasena: ";
                    cin.getline(auxContrasena,20);
            }
            _gotoxy(10,9);
            if(dniTF)cout<<"ingrese dni: "<<auxDni;    
     
            else{   cout <<"ingrese dni: ";
                cin>> auxDni;
            }
                
        }
        for(int x=0; x<5; x++){
            if (strcmp(usuarios[x].NombreDeUsuario, auxUsuario) == 0 && usuarios[x].dni==auxDni)     usuarioTF=true;

            if (strcmp(usuarios[x].contrasenaUsuario, auxContrasena) == 0 && usuarios[x].dni==auxDni)    contrasenaTF=true;
        
            if (usuarios[x].dni == auxDni)    { dniTF=true;
                id::persona=auxDni-1;
            }
        }
    }
    cout <<"chau";
    Sleep(3000);
}




