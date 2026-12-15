// ============================================================
//  Estudiante.h  -  hereda de Persona (que hereda de Registro)
//  Cadena de herencia:  Registro  ->  Persona  ->  Estudiante
// ============================================================
#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include "Persona.h"
#include <string>

class Estudiante : public Persona {
public:
    Estudiante(const std::string& nombre = "", const std::string& codigo = "-",
               const std::string& carrera = "-");

    const std::string& getCodigo() const { return codigo_; }
    const std::string& getCarrera() const { return carrera_; }
    void setCodigo(const std::string& codigo) { codigo_ = codigo; }
    void setCarrera(const std::string& carrera) { carrera_ = carrera; }

    std::string encabezado() const override;
    std::string serializar() const override;     // "nombre|codigo|carrera"
    std::string tipo() const override { return "Estudiante"; }

private:
    std::string codigo_;
    std::string carrera_;
};

#endif
