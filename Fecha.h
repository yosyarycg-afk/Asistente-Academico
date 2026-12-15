// ============================================================
//  Fecha.h  -  una fecha de calendario
//  Tema 2: constructor con parametros por defecto
//  Tema 3: funcion amiga (friend) operator<<
//  Tema 4: metodos static
//  Tema 8: atributos privados
// ============================================================
#ifndef FECHA_H
#define FECHA_H

#include <iosfwd>

class Fecha {
public:
    // Fecha() -> 1/1/2000 ; Fecha(15) -> 15/1/2000 ; Fecha(15, 12, 2026)
    Fecha(int dia = 1, int mes = 1, int anio = 2000);

    int getDia() const { return dia_; }
    int getMes() const { return mes_; }
    int getAnio() const { return anio_; }

    bool esValida() const;
    bool establecer(int dia, int mes, int anio);   // cambia la fecha solo si es valida
    int comoNumero() const;                        // 2026-10-18 -> 20261018
    int diasRestantes() const;                     // negativo si ya paso

    // STATIC: pertenecen a la clase, no a una fecha concreta
    static bool esBisiesto(int anio);
    static int diasDelMes(int mes, int anio);
    static Fecha leer();                           // pide una fecha por teclado

    // FRIEND: puede leer los atributos privados para poder hacer: cout << fecha;
    friend std::ostream& operator<<(std::ostream& os, const Fecha& f);

private:
    int dia_;
    int mes_;
    int anio_;
};

#endif
