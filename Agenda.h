// ============================================================
//  Agenda.h  -  guarda TODOS los datos: estudiante, cursos y tareas
//  (antes era el struct "Datos")
//  Tema 3: Almacenamiento es CLASE AMIGA (friend) y puede leer lo privado
//  Tema 4: MAX_CURSOS y MAX_TAREAS son static
//  Tema 8: arreglos privados, acceso por metodos
// ============================================================
#ifndef AGENDA_H
#define AGENDA_H

#include "Estudiante.h"
#include "Curso.h"
#include "Tarea.h"
#include <string>

class Agenda {
public:
    static const int MAX_CURSOS = 20;
    static const int MAX_TAREAS = 200;

    Agenda();

    Estudiante& estudiante() { return estudiante_; }
    const Estudiante& estudiante() const { return estudiante_; }

    // --- cursos ---
    int numCursos() const { return numCursos_; }
    Curso& curso(int pos);
    const Curso& curso(int pos) const;
    bool agregarCurso(const Curso& c);
    void eliminarCurso(int pos);
    // ignorar = posicion que no cuenta (para editar); -1 = revisar todas
    bool nombreCursoRepetido(const std::string& nombre, int ignorar = -1) const;

    // --- tareas ---
    int numTareas() const { return numTareas_; }
    Tarea& tarea(int pos);
    const Tarea& tarea(int pos) const;
    bool agregarTarea(const Tarea& t);
    void eliminarTarea(int pos);
    void eliminarTareasDeCurso(const std::string& nombreCurso);
    void renombrarCursoEnTareas(const std::string& viejo, const std::string& nuevo);
    void ordenarTareas(int idx[]) const;   // llena idx[] con el orden de muestra (burbuja)

    friend class Almacenamiento;           // CLASE AMIGA

private:
    Estudiante estudiante_;
    Curso cursos_[MAX_CURSOS];
    int numCursos_;
    Tarea tareas_[MAX_TAREAS];
    int numTareas_;
};

#endif
