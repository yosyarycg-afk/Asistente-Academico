#ifndef ALMACENAMIENTO_H
#define ALMACENAMIENTO_H

#include "Agenda.h"
#include "Registro.h"
#include <iosfwd>
#include <string>

class Almacenamiento {
public:
    Almacenamiento() = delete;

    static bool cargar(Agenda& a);          // false si no existe el perfil todavia
    static bool guardar(const Agenda& a);   // false si algun archivo no se pudo escribir
    static int totalGuardados() { return guardados_; }

private:
    static int guardados_;                  // cuantas veces se guardo en esta sesion
    static int dividir(const std::string& linea, std::string partes[], int maximo);
    static void escribirRegistros(std::ostream& out, const Registro* const registros[], int cantidad);
};

#endif
