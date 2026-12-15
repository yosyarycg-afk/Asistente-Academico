#include "Almacenamiento.h"
#include <fstream>
#include <cstdlib>

using namespace std;

int Almacenamiento::guardados_ = 0;     // los static se definen UNA vez, en el .cpp

// Separa una linea por '|'. Devuelve cuantas partes hay.
int Almacenamiento::dividir(const string& linea, string partes[], int maximo) {
    int cantidad = 0;
    string actual = "";
    for (int i = 0; i < (int)linea.length(); i++) {
        if (linea[i] == '|') {
            if (cantidad < maximo) partes[cantidad] = actual;
            cantidad++;
            actual = "";
        } else if (linea[i] != '\r') {
            actual += linea[i];
        }
    }
    if (cantidad < maximo) partes[cantidad] = actual;
    cantidad++;
    return cantidad;
}

// POLIMORFISMO: recibe punteros a Registro; cada uno responde con SU propio serializar()
void Almacenamiento::escribirRegistros(ostream& out, const Registro* const registros[], int cantidad) {
    for (int i = 0; i < cantidad; i++)
        out << registros[i]->serializar() << "\n";
}

bool Almacenamiento::guardar(const Agenda& a) {
    bool ok = true;

    ofstream fe("estudiante.txt");
    if (!fe) ok = false;
    else {
        const Registro* r[1] = { &a.estudiante_ };    // acceso privado permitido por ser friend
        escribirRegistros(fe, r, 1);
    }

    ofstream fc("cursos.txt");
    ofstream fn("notas.txt");
    if (!fc || !fn) {
        ok = false;
    } else {
        const Registro* cursos[Agenda::MAX_CURSOS];
        for (int i = 0; i < a.numCursos_; i++) {
            cursos[i] = &a.cursos_[i];
            fn << a.cursos_[i].serializarNotas();
        }
        escribirRegistros(fc, cursos, a.numCursos_);
    }

    ofstream ft("tareas.txt");
    if (!ft) {
        ok = false;
    } else {
        const Registro* tareas[Agenda::MAX_TAREAS];
        for (int i = 0; i < a.numTareas_; i++) tareas[i] = &a.tareas_[i];
        escribirRegistros(ft, tareas, a.numTareas_);
    }

    guardados_++;
    return ok;
}

bool Almacenamiento::cargar(Agenda& a) {
    string linea;
    string p[10];

    ifstream fe("estudiante.txt");
    if (!fe) return false;
    if (!getline(fe, linea)) return false;
    if (dividir(linea, p, 10) < 3) return false;
    a.estudiante_.setNombre(p[0]);
    a.estudiante_.setCodigo(p[1]);
    a.estudiante_.setCarrera(p[2]);

    a.numCursos_ = 0;
    a.numTareas_ = 0;

    ifstream fc("cursos.txt");
    while (getline(fc, linea)) {
        if (dividir(linea, p, 10) != 3) continue;
        a.agregarCurso(Curso(p[0], p[1], atoi(p[2].c_str())));
    }

    ifstream fn("notas.txt");
    while (getline(fn, linea)) {
        if (dividir(linea, p, 10) != 4) continue;
        for (int k = 0; k < a.numCursos_; k++) {          // busca a que curso pertenece la nota
            if (a.cursos_[k].getNombre() == p[0])
                a.cursos_[k].agregarNota(Nota(p[1], atof(p[2].c_str()), atof(p[3].c_str())));
        }
    }

    ifstream ft("tareas.txt");
    while (getline(ft, linea)) {
        if (dividir(linea, p, 10) != 6) continue;
        Fecha f(atoi(p[2].c_str()), atoi(p[3].c_str()), atoi(p[4].c_str()));
        if (!f.esValida()) continue;                      // Tema 9: no aceptar fechas imposibles
        a.agregarTarea(Tarea(p[0], p[1], f, p[5] == "1"));
    }
    return true;
}
