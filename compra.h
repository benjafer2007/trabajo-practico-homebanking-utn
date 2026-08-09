#include <iostream>
#include <iomanip>
#include <fstream>
#include <string.h>
#include <windows.h>
#include "id.h"
#include "Screen.h"
using namespace id;
using namespace Screen;
using namespace std;
namespace compra{

    void compra();
    void deposito();
    void guardando_datos_TD();
    void guardando_datos_CD();
    void guardando_datos_CA();
    
    struct Fecha{
        int dia;
        int mes;
        int anio;
    };
    
    Fecha fecha_ingreso(){
        
        Fecha f;
        _gotoxy(10,8);
        cout << "Ingresa la fecha (dd mm aaaa) : ";
        cin >> f.dia >> f.mes >> f.anio;
        
        return f;
    }
    
    //registros
    struct MovimientosCA{
        Fecha fecha;
        char tipo;
        char detalle[25];
        double importe;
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


void compra(){
    CONST int mid_ancho = 40;
    //ingreso de saldo y tipo
    movimientoCA.tipo = 'D';
    char metodo;
    _gotoxy(10,5);
    cout << endl << left << setw(mid_ancho) << "Compra";
    _textcolor(10);
    cout << " Banco Doppel";
    _textcolor(7);
    
    
    movimientoCA.fecha = fecha_ingreso(); //fecha
    
    cin.ignore(100,'\n'); // limipia el buffer
    _gotoxy(10,9);
    cout << "Ingresa el detalle: "; cin.getline(movimientoCA.detalle,25); //detalle
    _gotoxy(10,10);
    cout << "Ingresa el importe: "; cin >> movimientoCA.importe;
    
    //poniendo el saldo
    _gotoxy(10,11);
    cout << "Ingrese el metodo de pago (C/D): "; cin >> metodo;
    
    
    //guardando los datos en movimiento caja de ahorro
    guardando_datos_CA();
    
    //pasando datos al metodo
    
    if(metodo == 'D'){
        guardando_datos_TD();
        
    }else if(metodo == 'C'){
        guardando_datos_CD();
    }
    
}
void deposito(){
    //pongo el tipo
    movimientoCA.tipo = 'H';
    CONST int mid_ancho = 40;
    //titulo
    cout << endl << left << setw(mid_ancho) << "Deposito en efectivo";
    
    _textcolor(10);
    cout << right << setw(mid_ancho) << "Banco Doppel";
    _textcolor(7);
    cout << "\n\n\n\n";
    //fecha
    movimientoCA.fecha = fecha_ingreso();
    cin.ignore(100,'\n');
    //detalle
    cout << "Ingrese el detalle: ";
    cin.getline(movimientoCA.detalle,25);
    //deposito
    cout << "Ingrese la cantidad: " ; cin >> movimientoCA.importe;
    cout << "\n\n\n\n\n\n\n";
    //poniendo el saldo
    
    //archivo
    
    guardando_datos_CA();
    
}

void guardando_datos_TD(){
    
    
    movimientoTD.fecha = movimientoCA.fecha;
    strcpy(movimientoTD.detalle,movimientoCA.detalle);
    movimientoTD.importe = movimientoCA.importe;
    
    //guardando en debito
    
    ofstream archivoTD (tarjetasDeDebito[persona],ios::app);
    
    archivoTD << setw(2) << setfill('0') << movimientoTD.fecha.dia << ' '
    << setw(2) << movimientoTD.fecha.mes << ' '
    << right << setw(4)  <<movimientoTD.fecha.anio <<  setfill(' ') << ' '
    << left << setw(28) << movimientoTD.detalle
    << right << setw(10) << fixed << setprecision(2) << movimientoTD.importe << endl;
    
    archivoTD.close();
    
}
void guardando_datos_CD(){
    cin.ignore(100,'\n');
    _gotoxy(10,12);
    cout << "Ingrese la cantidad de cuotas (Ejemplo -> 15/80): "; cin.getline(movimientoCD.cuotas,5);
    
    movimientoCD.fecha = movimientoCA.fecha;
    strcpy(movimientoCD.detalle,movimientoCA.detalle);
    movimientoCD.importe = movimientoCA.importe;
    
    //guardando en credito
    ofstream archivoCD (tarjetasDeCredito[persona],ios::app);
    
    if(archivoCD.fail()){
        cout << "No se pudo abrir el documento";
        return;
    }
    
    archivoCD << setw(2) << setfill('0') << movimientoCD.fecha.dia << ' '
    << setw(2) << movimientoCD.fecha.mes << ' '
    << right << setw(4)  <<movimientoTD.fecha.anio <<  setfill(' ') << ' '
    << left << setw(28) << movimientoCD.detalle
    << right << setw(5) << movimientoCD.cuotas
    << right << setw(13) << fixed << setprecision(2) << movimientoCD.importe << endl;
    
    archivoCD.close();
}
void guardando_datos_CA(){
    
    ofstream archivo(cajaAhorro[persona],ios::app);
    
    if(archivo.fail()){
        cout << "No se pudo abrir el archivo" << endl;
        exit(1);
    }
    
    //primero la fecha
    archivo << setw(2) << setfill('0') << movimientoCA.fecha.dia << ' '
    << setw(2) << movimientoCA.fecha.mes << ' '
    << right << setw(4) <<movimientoCA.fecha.anio <<  setfill(' ') << ' '
    
    //luego lo demas
    << left << setw(2) << movimientoCA.tipo
    << left << setw(25) << movimientoCA.detalle
    << right << setw(13) << fixed << setprecision(2) << movimientoCA.importe << endl;
    
    archivo.close();
}

/*cambié las funciones lectorsaldo, la reemplace por nada xd, tambien modifique la funcion de ingreso_fecha, y la de deposito y guardando_datos_CA,
tambien la de datos TD y CD por las fechas, quite el saldo y guiones en las fechas al guardar y los guiones en la funcion ingreso_fecha()


*/
}