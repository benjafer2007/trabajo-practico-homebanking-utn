#include <iostream>
#include <fstream>
#include <iomanip>
#include <windows.h>
#include <ctime>
#include "id.h"
using namespace id;
using namespace std;

namespace tarjetas{
    void mostrar_ca();
    void mostrar_td();
    void mostrar_tc();
    double importe_total(int num, const char* nombre);
    
    
    struct Fecha{
    int dia;
    int mes;
    int anio;

    };


Fecha obtenerfecha();

//codigo para color
void textColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}


void mostrar_ca(){
    
    #define mid 38
    #define enie (char)164
    
    ifstream archivo;
    string texto;
    
    Fecha actual = obtenerfecha();
    
    //poniendo el titulo
    //primero la fecha
    textColor(6);
    cout << "Dia: " << actual.dia << " Mes: " << actual.mes << " A" << enie << "o: " << actual.anio << "\n\n";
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
    
    
    
    archivo.open(titulos[persona],ios::in);
    
    if(archivo.fail()){
        cout << "no se pudo abrir el archivo" << endl;
        exit(1); //Procura quitar los exit, son solo provisionales
    }
    
    
    
    while(getline(archivo,texto)){
        
        cout << texto << endl;
    }
    cout << setfill('-') << setw(77) << "" << setfill(' ') << endl;
    
    archivo.close();
    
    
}
void mostrar_tc(){
    //total de caracteres es 57
    ifstream archivo;
    string texto;
    double total_tc;
    
    Fecha actual = obtenerfecha();
    
    textColor(6);
    cout << "Dia: " << actual.dia << " Mes: " << actual.mes << " A" << enie << "o: " << actual.anio << "\n\n";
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
        exit(1); //luego lo cambias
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
        
        
        
    }
    void mostrar_td(){
        //total de caracteres es 57
    ifstream archivo;
    string texto;
    double total_tc;
    int max = 49;
    
    Fecha actual = obtenerfecha();
    
    textColor(6);
    cout << "Dia: " << actual.dia << " Mes: " << actual.mes << " A" << enie << "o: " << actual.anio << "\n\n";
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
        exit(1); //luego lo cambias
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


double importe_total(int num,const char* nombre){
    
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