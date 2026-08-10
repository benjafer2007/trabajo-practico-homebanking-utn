#include <iostream>
#include <fstream>
#include <iomanip>
#include <windows.h>
#include <ctime>
#include "id.h"
#include "Screen.h"
using namespace std;
using namespace id;
using namespace Screen;
//registros

namespace tarjetas{

    struct Fecha{
        int dia;
        int mes;
        int anio;

    };

    //declaracion de funciones
    void mostrar_ca();
    void mostrar_td();
    void mostrar_tc();
    double importe_total(int num, const char* nombre);
    Fecha obtenerfecha();
    
    //codigo para color
    void textColor(int color) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    }
    
    
    
    void mostrar_ca(){
        
        #define mid 38
        #define enie (char)164
        
        int pos_tipo = 11;
        char tipo;
        ifstream archivo;
        char texto[100];
        _gotoxy(10,5);
        Fecha actual = obtenerfecha();
        
        //poniendo el titulo
        //primero la fecha
        textColor(6);
        cout << "Dia: " << actual.dia << " Mes: " << actual.mes << " Año: " << actual.anio << "\n\n";
        textColor(7);
        cout << setw(17) << "" << "Movimientos caja de Ahorros";
        
        
        textColor(10);
        cout << "   Banco Doppel" << endl;
        textColor(7);
        cout << setfill('-') << setw(77) << "" << setfill(' ') << endl;
        cout    << right << setw(10) << "Fecha"
        << " T "
        << left << setw(25) << "Descripcion"
        << right << setw(13) << "Debe"
        << right << setw(13) << "Haber"
        << right << setw(13) << "Saldo"
        << endl;
        
        cout << setfill('-') << setw(77) << "" << setfill(' ') << endl;
        
        archivo.open(cajaAhorro[persona],ios::in);
        
        if(archivo.fail()){
            cout << "no se pudo abrir el archivo" << endl;
             //Procura quitar los exit, son solo provisionales
        }
        
        
        //declaracion de varaiables para el bucle
        double importin;
        double saldo;
        int signo = -1;
        //bucle para obtener el saldo acumulado de las lineas
        while(archivo.getline(texto,100)){
            tipo = texto[pos_tipo];
            
            for(int m = 0; m <38; m++){
                cout << texto[m];
            }
            if(tipo == 'H'){
                cout << setw(13) << "";
                signo = 1;
            }
            for(int n = 38; n <52; n++){
                cout << texto[n];
            }
            if(tipo != 'H'){
                cout << setw(13) << "";
                signo=-1;
            }
            importin = atof(&texto[51-13]);
            
            saldo += (importin*signo);
            cout << right << setw(13) << fixed << setprecision(2) << saldo;
            cout << endl;
            
        }
        cout << setfill('-') << setw(77) << "" << setfill(' ') << endl;
        
        archivo.close();
        Sleep(5000);
    }
    void mostrar_tc(){
        //total de caracteres es 57
        ifstream archivo;
        string texto;
        double total_tc;
        
        Fecha actual = obtenerfecha();
        _gotoxy(10,5);
        textColor(6);
        cout << "Dia: " << actual.dia << " Mes: " << actual.mes << " Año: " << actual.anio << "\n\n";
        textColor(7);
        
        cout << setw(7) << "" << "Movimientos Tarjeta de Credito";
        
        textColor(10);
        cout << "   Banco Doppel" << endl;
        textColor(7);
        
        cout << setfill('-') << setw(57) << "" << setfill(' ') << endl;
        cout << right << setw(10) << "Fecha"
        << " "
        << left << setw(25) << "Descripcion"
        << right << setw(9) << "Cuotas"
        << right << setw(12) << "Importe"
        << endl;
        cout << setfill('-') << setw(57) << "" << setfill(' ') << endl;
        
        archivo.open(tarjetasDeCredito[persona],ios::in);
        if(archivo.fail()){
            cout << "no se pudo abrir el archivo" << endl;
        }
        
        while(getline(archivo,texto)){
            cout << texto << endl;
        }
        cout << setfill('-') << setw(57) << "" << setfill(' ') << endl;
        
        total_tc = importe_total(57,tarjetasDeCredito[persona]);
        cout << right << setw(44) << "Total TC:     $" 
        << right << setw(12) << fixed << setprecision(2) << total_tc << endl;
        cout << setfill('-') << setw(57) << "" << setfill(' ') << endl;
        archivo.close();
        Sleep(5000);
        
        
    }
    void mostrar_td(){
        //total de caracteres es 57
        ifstream archivo;
        string texto;
        double total_tc;
        int max = 49;
        _gotoxy(10,5);
        Fecha actual = obtenerfecha();
        
        textColor(6);
        cout << "Dia: " << actual.dia << " Mes: " << actual.mes << " Año: " << actual.anio << "\n\n";
        textColor(7);
        
        cout << setw(3) << "" << "Movimientos Tarjeta de Debito";
        
        textColor(10);
        cout << "   Banco Doppel" << endl;
        textColor(7);
        
        cout << setfill('-') << setw(max) << "" << setfill(' ') << endl;
        cout << right << setw(10) << "Fecha"
        << " "
        << left << setw(25) << "Descripcion"
        << right << setw(13) << "Importe"
        << endl;
        cout << setfill('-') << setw(max) << "" << setfill(' ') << endl;
        
        archivo.open(tarjetasDeDebito[persona],ios::in);
        if(archivo.fail()){
            cout << "no se pudo abrir el archivo" << endl;
        }
        
        while(getline(archivo,texto)){
            cout << texto << endl;
        }
        cout << setfill('-') << setw(max) << "" << setfill(' ') << endl;
        
        total_tc = importe_total(max,tarjetasDeDebito[persona]);
        cout << right << setw(max-13) << "Total TD:     $" 
        << right << setw(13) << fixed << setprecision(2) << total_tc << endl;
        cout << setfill('-') << setw(max) << "" << setfill(' ') << endl;
        archivo.close();
        Sleep(5000);
        
        
    }
    Fecha obtenerfecha(){
        
        Fecha f;
        time_t now = time(nullptr); //para tener el tiempo actual de 1970
        
        tm * fecha = localtime(&now);
        
        f.dia = fecha->tm_mday;
        f.mes = fecha->tm_mon+1;
        f.anio = fecha->tm_year+1900;
        
        return f;
        
        
    }
    
    double importe_total(int num, const char* nombre){
        
        ifstream archivo;
        archivo.open(nombre,ios::in);
        
        char linea[100];
        double importe;
        double total = 0;
        while(archivo.getline(linea,100)){
            importe = atof(linea+num-13);
            total += importe;
            
        }
        
        return total;
        
    }
}
    
    /* no me acuerdo si modifique el importe_total, pero mostrar_ca si esta cambiado, quite la funcion archivoVacio() y los condicionales en los 3 mostrar,
    y agregue un condicional de debe y haber para imprimir en posiciones, y un bucle de saldo. Podes probarlo aqui y ver si tiene otro cambio u error
    */