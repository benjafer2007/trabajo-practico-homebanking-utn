#include <iostream>
#include "Screen.h"
#include <fstream>
#include <string.h>
#include "funciones.h"
#include "id.h"
using namespace id;
using namespace std;
using namespace funciones;

void login();

int main(int argc, char const *argv[]){
    login();
    return 0;
}


void login(){
    SetConsoleTitle("doppel");
    int auxDni;
    char auxUsuario[20];
    char auxContrasena[20];

    bool estado = false;
    bool usuarioTF=false, contrasenaTF=false, dniTF = false;
    for (int i = 0; i < 4; i++){
        if (usuarioTF && contrasenaTF && dniTF){
            cout<<"bienvenido (:";
            funciones::menuPrincipal();    
            cout <<"chau";
            exit(0);
        }
        else{
            if(usuarioTF)cout<<"\ningrese nombre de usuario: "<<auxUsuario;
                
            else{  
                cin.ignore();
                cout <<"\ningrese nombre de usuario: ";
                cin.getline(auxUsuario,20);
            }
                
            if(contrasenaTF){cout<<"\ningrese contrasena: "<<auxContrasena;
 
            }
            else{   cout <<"\ningrese contrasena: ";
                    cin.getline(auxContrasena,20);
            }
                
            if(dniTF)cout<<"\ningrese dni: "<<auxDni;    
     
            else{   cout <<"\ningrese dni: ";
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
    cout <<"chau, otra vez";
}




