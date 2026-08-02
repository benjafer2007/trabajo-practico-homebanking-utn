#pragma once
#include <fstream>
#include <string.h>
namespace id{
    int persona;

    struct Usuario{
    int dni;
    char nombre[20];
    char apellido[20];
    char NombreDeUsuario[25];
    char contrasenaUsuario[25];
    char cbu[28];
    char cumpleanos[12];
    /*"DD-MM-AAAA"*/
    char NumeroDeTelefono[12];
    char Email[100];
    char domicilio[80];
    char NumeroCuentaCajaDeAhorro[24];
};
Usuario usuarios[5]={    
    {
            1, "benjamin", "fernandez", "benjamin", "abc1234", 
            "123456789011234567890", "02-02-2007", "2387-3784", 
            "benjaminfernandez@frba.utn", "mi casa", "984721987142"
    },
        
    {
            2, "Juan", "Perez", "juanp", "abc123",
            "2345678912345678890123",
            "15-08-2005", "11223344", "juanperez@frba.utn",
            "Av. Siempre Viva 123", "123456789012"
    },
            
    {
            3, "Maria", "Gomez", "maria", "maria2026",
            "3456789023456789901234",
            "20-11-2004", "22334455", "mariagomez@frba.utn",
            "Calle San Martín 456", "234567890123"
    },
    {
            4, "Lucia", "Martinez", "lucia", "lucia123",
            "4567890134567890123456",
            "10-05-2006", "33445566", "luciam@frba.utn",
            "Belgrano 789", "345678901234"
    },
                    
    {
        5, "Carlos", "Lopez", "carlos", "clave2026",
        "567890124567890123456",
        "28-01-2003", "44556677", "carlosl@frba.utn",
        "Rivadavia 1000", "456789012345"
    }
};

    char titulos[5][20]{
        "BenjaminCA.txt", "JuanCA.txt", "MariaCA.txt", "LuciaCA.txt", "CarlosCA.txt"
    };
    char tarjetasDeCredito[5][25]{
        "BenjaminTC.txt","JuanTC.txt", "MariaTC.txt", "LuciaTC.txt", "CarlosTC.txt"
    };
    char tarjetasDeDebito[5][25]{
        "BenjaminTD.txt","JuanTD.txt", "MariaTD.txt", "LuciaTD.txt", "CarlosTD.txt"
    };
}