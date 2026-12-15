// ============================================================
//  Registro.h  -  CLASE ABSTRACTA (Tema 5)
//  Todo lo que se guarda en un archivo de texto "es un Registro".
//  No se puede crear un Registro directamente: solo sus hijos.
// ============================================================
#ifndef REGISTRO_H
#define REGISTRO_H

#include <string>

class Registro {
public:
    virtual ~Registro() {}                        // destructor virtual (Tema 9)

    // Metodos VIRTUALES PUROS (= 0): cada hijo esta OBLIGADO a escribirlos
    virtual std::string serializar() const = 0;   // la linea que va al archivo
    virtual std::string tipo() const = 0;         // "Nota", "Curso", "Tarea", "Estudiante"
};

#endif
