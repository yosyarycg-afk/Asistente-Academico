// ============================================================
//  Consola.h  -  lectura y escritura por teclado/pantalla
//  Tema 2: PARAMETROS POR DEFECTO (se escriben SOLO en el .h)
//  Tema 4: funciones STATIC (no necesitan objeto)
// ============================================================
#ifndef CONSOLA_H
#define CONSOLA_H

#include <string>

class Consola {
public:
    Consola() = delete;

    static std::string leerTexto(const std::string& mensaje);

    // Si no pasas minimo/maximo, se usan 0 y 1000000
    static int leerEntero(const std::string& mensaje, int minimo = 0, int maximo = 1000000);

    // Si no pasas minimo/maximo, se usan 0 y 100
    static double leerDecimal(const std::string& mensaje, double minimo = 0, double maximo = 100);

    static bool preguntarSiNo(const std::string& mensaje);

    // Pausa() sola usa el mensaje por defecto
    static void pausa(const std::string& mensaje = "\nPresiona Enter para continuar...");

    // imprimir(x) sola usa 2 decimales
    static void imprimir(double x, int decimales = 2);
};

#endif
