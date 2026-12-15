// ============================================================
//  Persona.h  -  CLASE ABSTRACTA con herencia (Temas 5 y 6)
//  Persona hereda de Registro y agrega otro metodo virtual puro:
//  encabezado(). Quien herede de Persona debe escribir los dos.
// ============================================================
#ifndef PERSONA_H
#define PERSONA_H

#include "Registro.h"
#include <string>

class Persona : public Registro {
public:
    explicit Persona(const std::string& nombre = "") : nombre_(nombre) {}
    virtual ~Persona() {}

    const std::string& getNombre() const { return nombre_; }
    void setNombre(const std::string& nombre) { nombre_ = nombre; }

    virtual std::string encabezado() const = 0;    // virtual puro: texto para mostrar en el menu

private:
    std::string nombre_;     // PRIVATE: los hijos tambien usan getNombre()
};

#endif
