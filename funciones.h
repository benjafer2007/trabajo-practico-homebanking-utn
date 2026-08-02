#pragma once
#include "Screen.h"
#include "id.h"
#include "deposito.h"
#include "tarjetas.h"
#include "token.h"
using namespace deposito;
using namespace Screen;
using namespace id;
using namespace tarjetas;
using namespace token;
namespace funciones{
void limpiar();
int movimiento();
void token();
void simulacionPlazoFijo();
void cbu(); 
void datosPersonales();
void movimientoCajaDeAhorro();
void menuPrincipal();
void movimientoTarjetaDeCredito();
void movimientoTarjetaDeDebito();

    void limpiar(){
        Screen::_gotoxy(0, 0);
        for(int i = 0; i <31; i++){
            for(int j=0; j<102;j++){
                cout<<" ";
            }
            Screen::_gotoxy(0,i);
        }
    }
    int movimiento(){
        Screen::_gotoxy(0,0);
        
        
        char menu[][25] = {
            "A)token",
            "B)simulacion",
            "C)datosPersonales",
            "D)cbu",
            "E)movimientoCaja De Ahr",
            "F)movimientoTrjta De Dbt",
            "G)movimientoTrjta De Crd",
            "H)deposito",
            "I)compra",
            "J)cerrar sesion"
        };
        
        
        
        limpiar();
        int cantOpciones = sizeof(menu) / sizeof(menu[0]);
        Marco(0,0,100,30,15);
        for (int i = 0; i < cantOpciones; i++){
            Screen::_gotoxy(10, 5 + i);
            cout << menu[i];
        }
        
        Screen::_textcolor(14);
        Screen::_gotoxy(10, 5);
        cout << menu[0];
        Screen::_textcolor(15);
        int opcion = Screen::MenuNavegar(menu, 5, 5 + cantOpciones - 1, 10)+65;
        Screen::_gotoxy(10, 20);
        
        return opcion;
    }
        void simulacionPlazoFijo(){
            Screen::_gotoxy(10,5);
            int tiempo;
            float montoInicial, tasa = 25;
            
            cout << "monto inicial: " ; cin >> montoInicial;
            Screen::_gotoxy(10,6);
            cout << "Tiempo: " ; cin >> tiempo;
            Screen::_gotoxy(10,7);
            cout << "Tasa: 25%" << endl;
            
            float resultado = (montoInicial*tasa*tiempo)/36500;
            Screen::_gotoxy(10,9);
            cout << "Interes: " << fixed << setprecision(2) << resultado << endl;
            Espera(3000);
        }
        void datosPersonales(){
            Screen::_gotoxy(10,5);
            cout<<"datos personales:";
            Screen::_gotoxy(10,6);
            cout<<"nombre: "<<usuarios[id::persona].nombre;
            Screen::_gotoxy(10,7);
            cout<<"apellido: "<<usuarios[id::persona].apellido;
            Screen::_gotoxy(10,8);
            cout<<"dni: "<< usuarios[id::persona].dni;
            Screen::_gotoxy(10,9);
            cout<<"cumpleanos: "<< usuarios[id::persona].cumpleanos;
            Screen::_gotoxy(10,10);
            cout<<"email:"<< usuarios[id::persona].Email;
            Screen::_gotoxy(10,11);
            cout<<"nombre de usuario: "<< usuarios[id::persona].NombreDeUsuario;
            Screen::_gotoxy(10,12);
            cout<<"numero de telefono: "<< usuarios[id::persona].NumeroDeTelefono;
            Screen::_gotoxy(10,13);
            cout<<"numero de cuenta: "<< usuarios[id::persona].NumeroCuentaCajaDeAhorro;
            Screen::_gotoxy(10,14);
            cout<<"cbu: "<<usuarios[id::persona].cbu;
            Espera(5000);
        }
        
        void cbu(){
            Screen::_gotoxy(10,5);
            cout<<"cbu: "<<usuarios[id::persona].cbu;
            Espera(3000);
        }
        
        void movimientoCajaDeAhorro(){
            Screen::_gotoxy(10,5);
        }
        void movimientoTarjetaDeDebito(){
            Screen::_gotoxy(10,5);
        }
        void movimientoTarjetaDeCredito(){
            Screen::_gotoxy(10,5);
        }
    void menuPrincipal(){
        bool bandera = true;
    while (bandera){
        
        switch (movimiento()){
            case 'A':limpiar();
            token::token();
            break;
            case 'B':limpiar();
            simulacionPlazoFijo();
            break;
            case 'C':limpiar();
            datosPersonales();
            break;
            case 'D':limpiar();
            cbu();
            break;
            case 'E':limpiar();
            tarjetas::mostrar_ca();
            break;
            case 'F':limpiar();
            tarjetas::mostrar_td();
            break;
            case 'G':limpiar();
            tarjetas::mostrar_tc();
            break;
            case 'H':limpiar();
            deposito::deposito();
            break;
            case 'I':limpiar();
            deposito::compra();
            break;
            case 'J':bandera=false; 
            break;
        }
    }
}
}