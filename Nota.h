// ============================================================
//  Nota.h  -  una evaluacion de un curso (ej. Parcial, 15, 30%)
//  Tema 6: HERENCIA (Nota hereda de Registro)
//  Tema 7: POLIMORFISMO (override de serializar y tipo)
//  Tema 4: constantes static
//  Tema 8: atributos privados + setters que validan
// ============================================================
#ifndef NOTA_H
#define NOTA_H

#include "Registro.h"
#include <string>

class Nota : public Registro {
public:
    // Constantes de la clase (compartidas por todas las notas)
    static constexpr double NOTA_APROBATORIA = 11.0;   // escala de 0 a 20
    static constexpr double NOTA_MAXIMA = 20.0;

    Nota(const std::string& nombre = "", double valor = 0, double peso = 0);

    const std::string& getNombre() const { return nombre_; }
    double getValor() const { return valor_; }
    double getPeso() const { return peso_; }

    void setNombre(const std::string& nombre) { nombre_ = nombre; }
    bool setValor(double valor);    // acepta solo 0..20
    bool setPeso(double peso);      // acepta solo 0..100

    std::string serializar() const override;   // "nombre|valor|peso"
    std::string tipo() const override { return "Nota"; }

private:
    std::string nombre_;
    double valor_;    // de 0 a 20
    double peso_;     // porcentaje que vale dentro del curso
};

#endif
