// ============================================================
//  Aplicacion.h  -  los menus y las acciones del usuario
//  (antes eran funciones sueltas; ahora son metodos de una clase
//   que POSEE la Agenda: encapsulamiento)
// ============================================================
#ifndef APLICACION_H
#define APLICACION_H

#include "Agenda.h"

class Aplicacion {
public:
    void ejecutar();                       // arranca todo el programa

private:
    Agenda datos_;

    void guardar() const;
    void pedirEstudiante();

    // cursos
    void mostrarCursos() const;
    int elegirCurso() const;               // posicion o -1 si cancela
    void agregarCursoNuevo();
    void editarCurso();
    void eliminarCurso();
    void menuCursos();

    // notas
    void agregarNota(Curso& c);
    void editarNota(Curso& c);
    void eliminarNota(Curso& c);
    void menuNotas(int posCurso);

    // tareas
    void mostrarTareas(int idx[]) const;
    void agregarTareaNueva();
    void editarTarea(int pos);
    void menuTareas();

    // resto
    void mostrarPromedios() const;
    void menuPrincipal();
};

#endif
