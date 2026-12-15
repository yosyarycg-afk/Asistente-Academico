// ============================================================
//  Texto.h  -  utilidades de texto
//  Tema 4: todo es STATIC, asi se usa sin crear objetos:  Texto::limpiar("hola")
// ============================================================
#ifndef TEXTO_H
#define TEXTO_H

#include <string>

class Texto {
public:
    Texto() = delete;                                        // no tiene sentido crear un Texto

    static std::string quitarEspacios(const std::string& s);
    static std::string limpiar(const std::string& s);        // cambia '|' por '/' y quita espacios
    static std::string aMinuscula(std::string s);
    static std::string mayusPrimera(const std::string& s);   // "hola mundo" -> "Hola mundo"
    static std::string nombrePropio(const std::string& texto); // "jorge de la cruz" -> "Jorge de la Cruz"
    static double redondear(double x);                       // a 2 decimales

private:
    static bool esParticula(const std::string& palabra);
};

#endif
