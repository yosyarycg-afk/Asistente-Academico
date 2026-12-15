#include "Agenda.h"
#include "Texto.h"
#include <stdexcept>

using std::string;

Agenda::Agenda() : numCursos_(0), numTareas_(0) {}

Curso& Agenda::curso(int pos) {
    if (pos < 0 || pos >= numCursos_) throw std::out_of_range("Agenda::curso: posicion fuera de rango");
    return cursos_[pos];
}

const Curso& Agenda::curso(int pos) const {
    if (pos < 0 || pos >= numCursos_) throw std::out_of_range("Agenda::curso: posicion fuera de rango");
    return cursos_[pos];
}

bool Agenda::agregarCurso(const Curso& c) {
    if (numCursos_ >= MAX_CURSOS) return false;
    cursos_[numCursos_] = c;
    numCursos_++;
    return true;
}

void Agenda::eliminarCurso(int pos) {
    if (pos < 0 || pos >= numCursos_) return;
    for (int i = pos; i < numCursos_ - 1; i++)
        cursos_[i] = cursos_[i + 1];
    numCursos_--;
}

bool Agenda::nombreCursoRepetido(const string& nombre, int ignorar) const {
    for (int i = 0; i < numCursos_; i++)
        if (i != ignorar && Texto::aMinuscula(cursos_[i].getNombre()) == Texto::aMinuscula(nombre))
            return true;
    return false;
}

Tarea& Agenda::tarea(int pos) {
    if (pos < 0 || pos >= numTareas_) throw std::out_of_range("Agenda::tarea: posicion fuera de rango");
    return tareas_[pos];
}

const Tarea& Agenda::tarea(int pos) const {
    if (pos < 0 || pos >= numTareas_) throw std::out_of_range("Agenda::tarea: posicion fuera de rango");
    return tareas_[pos];
}

bool Agenda::agregarTarea(const Tarea& t) {
    if (numTareas_ >= MAX_TAREAS) return false;
    tareas_[numTareas_] = t;
    numTareas_++;
    return true;
}

void Agenda::eliminarTarea(int pos) {
    if (pos < 0 || pos >= numTareas_) return;
    for (int i = pos; i < numTareas_ - 1; i++)
        tareas_[i] = tareas_[i + 1];
    numTareas_--;
}

void Agenda::eliminarTareasDeCurso(const string& nombreCurso) {
    int i = 0;
    while (i < numTareas_) {
        if (tareas_[i].getCurso() == nombreCurso) eliminarTarea(i);
        else i++;
    }
}

void Agenda::renombrarCursoEnTareas(const string& viejo, const string& nuevo) {
    for (int k = 0; k < numTareas_; k++)
        if (tareas_[k].getCurso() == viejo) tareas_[k].setCurso(nuevo);
}

void Agenda::ordenarTareas(int idx[]) const {
    for (int i = 0; i < numTareas_; i++) idx[i] = i;
    for (int i = 0; i < numTareas_ - 1; i++) {
        for (int j = 0; j < numTareas_ - 1 - i; j++) {
            if (tareas_[idx[j]].debeIrDespuesDe(tareas_[idx[j + 1]])) {
                int aux = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = aux;
            }
        }
    }
}
