#pragma once
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string.h>
#include "Screen.h"
#include "id.h"
using namespace id;
using namespace Screen;
namespace deposito {
    void compra();
    void deposito();
    void guardando_datos_TD();
    void guardando_datos_CD();
    void guardando_datos_CA();
    double obtenersaldo();
    double lectorsaldo();
    bool archivoVacio(const char* nombreArchivo);
    
    #define mid_ancho 40
    
    //funcion para color
    void textColor(int color) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    }
    
    struct Fecha{
        int dia;
        int mes;
        int anio;
};

//fecha funcion
Fecha fecha_ingreso(){
    
    Fecha f;
    char guion1, guion2;
    Screen::_gotoxy(10,6);
    cout << "Ingresa la fecha (dd-mm-aaaa) : ";
    cin >> f.dia >> guion1 >> f.mes >> guion2 >> f.anio;
    
    return f;
}

//registros
struct MovimientosCA{
    Fecha fecha;
    char tipo;
    char detalle[25];
    double importe;
    double saldo;
} movimientoCA;

struct MovimientosCD{
    Fecha fecha;
    char detalle[25];
    char cuotas[5];
    float importe;
}movimientoCD;

struct MovimientosTD{
    Fecha fecha;
    char detalle[25];
    float importe;
}movimientoTD;

// compra y deposito
void compra(){
    
    Screen::Espera(3000);
    //ingreso de saldo y tipo
    movimientoCA.saldo = lectorsaldo();
    movimientoCA.tipo = 'D';
    char metodo;
    Screen::_gotoxy(10,5);
    cout <<"Compra";
    textColor(10);
    cout <<" Banco Doppel";
    textColor(7);
    
    movimientoCA.fecha = fecha_ingreso(); //fecha
    
    cin.ignore(100,'\n'); // limipia el buffer
    Screen::_gotoxy(10,7);
    cout << "Ingresa el detalle: "; cin.getline(movimientoCA.detalle,25); //detalle
    Screen::_gotoxy(10,8);
    cout << "Ingresa el importe: "; cin >> movimientoCA.importe;
    
    //poniendo el saldo
    movimientoCA.saldo-= movimientoCA.importe;
    
    cout << "Ingrese el metodo de pago credito o debito(C/D): "; cin >> metodo;
    
    
    //guardando los datos en movimiento caja de ahorro
    guardando_datos_CA();
    
    //pasando datos al metodo
    
    if(metodo == 'D'||metodo=='d'){
        guardando_datos_TD();
        
    }else if(metodo == 'C'||metodo=='c'){
        guardando_datos_CD();
    }
    
}
void deposito(){
    //saco el saldo y pongo el tipo
    movimientoCA.saldo = lectorsaldo();
    movimientoCA.tipo = 'H';
    
    
    //titulo
    Screen::_gotoxy(10,5);
    cout <<"Deposito en efectivo";
    textColor(10);
    cout <<"Banco Doppel";
    textColor(7);
    //fecha
    movimientoCA.fecha = fecha_ingreso();
    cin.ignore(100,'\n');
    //detalle
    Screen::_gotoxy(10,7);
    cout << "Ingrese el detalle: ";
    cin.getline(movimientoCA.detalle,25);
    //deposito
    Screen::_gotoxy(10,8);
    cout << "Ingrese la cantidad: " ; cin >> movimientoCA.importe;
    //poniendo el saldo
    movimientoCA.saldo-= movimientoCA.importe;
    
    //archivo
    
    guardando_datos_CA();
    
}

//guardado en archivos
void guardando_datos_TD(){
    
    
    movimientoTD.fecha = movimientoCA.fecha;
    strcpy(movimientoTD.detalle,movimientoCA.detalle);
    movimientoTD.importe = movimientoCA.importe;
    
    //guardando en debito
    
    ofstream archivoTD (tarjetasDeDebito[persona],ios::app);
    
    if(archivoTD.fail()){
        cout << "No se pudo abrir el documento";
        return;
    }
    if(!archivoVacio(tarjetasDeDebito[persona])){
        archivoTD << endl;
    }
    archivoTD << setw(2) << setfill('0') << movimientoTD.fecha.dia << '-'
    << setw(2) << movimientoTD.fecha.mes << '-'
    << left << setw(5) <<  setfill(' ') <<movimientoTD.fecha.anio
    << left << setw(28) << movimientoTD.detalle
    << right << setw(10) << fixed << setprecision(2) << movimientoTD.importe;
    
    archivoTD.close();
    
}
void guardando_datos_CD(){
    cin.ignore(100,'\n');
    cout << "Ingrese la cantidad de cuotas (Ejemplo -> 6/48): "; cin.getline(movimientoCD.cuotas,5);
    
    movimientoCD.fecha = movimientoCA.fecha;
    strcpy(movimientoCD.detalle,movimientoCA.detalle);
    movimientoCD.importe = movimientoCA.importe;
    
    //guardando en credito
    ofstream archivoCD (tarjetasDeCredito[persona],ios::app);
    
    if(archivoCD.fail()){
        cout << "No se pudo abrir el documento";
        return;
    }
    
    if(!archivoVacio(tarjetasDeCredito[persona])){
        archivoCD << endl;
    }   
    archivoCD << setw(2) << setfill('0') << movimientoCD.fecha.dia << '-'
    << setw(2) << movimientoCD.fecha.mes << '-'
            << left << setw(5) <<  setfill(' ') <<movimientoCD.fecha.anio
            << left << setw(28) << movimientoCD.detalle
            << right << setw(5) << movimientoCD.cuotas
            << right << setw(13) << fixed << setprecision(2) << movimientoCD.importe;
                
            archivoCD.close();
}

void guardando_datos_CA(){
    ofstream archivo(titulos[persona],ios::app);
    

    if(archivo.fail()){
        cout << "No se pudo abrir el archivo" << endl;
        exit(1);
    }
    if(!archivoVacio(titulos[persona])){
            archivo << endl;
        }
    //primero la fecha
    archivo << setw(2) << setfill('0') << movimientoCA.fecha.dia << '-'
    << setw(2) << movimientoCA.fecha.mes << '-'
    << left << setw(5) <<  setfill(' ') <<movimientoCA.fecha.anio
    
    //luego lo demas
    << left << setw(2) << movimientoCA.tipo
    << left << setw(28) << movimientoCA.detalle
    << right << setw(23) << fixed << setprecision(2) << movimientoCA.importe
    << right << setw(13) << fixed << setprecision(2) << movimientoCA.saldo;
                
    archivo.close();
}
            
//funciones auxiliares
double lectorsaldo(){
    double saldo;
    char linea[100], ultimalinea[100], salde[15];
    ifstream archivo(titulos[persona],ios::app);
    

    if(archivo.fail()){
        return 0.0; //solucion rapida para ver si funciona
    }
    
    
    while(archivo.getline(linea,100)){
        if(linea[0] != '\0'){
            strcpy(ultimalinea,linea);
        }
    }
    
    archivo.close();
    
    
    //buscamos el espacio en blanco para el saldo
    int longitud = strlen(ultimalinea);
    int pos_espacio = -1;
    
    for(int i = longitud; i >= 0; i--){
        if(ultimalinea[i] == ' ' || ultimalinea[i] == '\t'){
                pos_espacio = i;
            break;
        }
    }
    
    if(pos_espacio == -1) return 0.0;
    
    int conti = 0;
    for (int j = pos_espacio + 1; j <= longitud; j++){
        salde[conti] = ultimalinea[j];
        conti ++;
    } salde[conti] = '\0';
    
    saldo = atof(salde); // lo convierto en float o double
    
    
    return saldo;
}
bool archivoVacio(const char* nombreArchivo){
    int tamano;
    char linea[100];
    ifstream archivo(nombreArchivo, ios::in);
    if(archivo.fail()) return true;
    archivo.getline(linea,100);
    
    tamano = strlen(linea);
    archivo.close();
    return (tamano == 0);
}
}