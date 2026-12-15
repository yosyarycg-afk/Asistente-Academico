#include "Estudiante.h"

Estudiante::Estudiante(const std::string& nombre, const std::string& codigo,
                       const std::string& carrera)
    : Persona(nombre), codigo_(codigo), carrera_(carrera) {}

std::string Estudiante::encabezado() const {
    return "Estudiante: " + getNombre() + "  |  Codigo: " + codigo_ + "  |  " + carrera_;
}

std::string Estudiante::serializar() const {
    return getNombre() + "|" + codigo_ + "|" + carrera_;
}
