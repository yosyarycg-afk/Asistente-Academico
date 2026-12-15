// ============================================================
//  Almacenamiento.h  -  guardar y cargar en texto plano
//  Los 4 archivos y su formato NO cambiaron respecto a la version original:
//     estudiante.txt  cursos.txt  notas.txt  tareas.txt
//  Tema 3: es amiga (friend) de Agenda
//  Tema 4: todo static + un contador static
//  Tema 7: guarda cualquier Registro* sin saber si es Curso, Tarea...
// ============================================================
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
