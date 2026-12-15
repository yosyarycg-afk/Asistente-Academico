#include "Aplicacion.h"
#include "Almacenamiento.h"
#include "Consola.h"
#include "Texto.h"
#include "Fecha.h"
#include <iostream>
#include <string>

using namespace std;

namespace {
// Tema 9: si quedan menos de 0.1% libres, el minimo no puede ser 0.1 (el usuario quedaria atrapado)
double pesoMinimo(double libre) {
    return (libre < 0.1) ? libre : 0.1;
}
}

void Aplicacion::ejecutar() {
    if (!Almacenamiento::cargar(datos_)) pedirEstudiante();
    menuPrincipal();
}

void Aplicacion::guardar() const {
    if (!Almacenamiento::guardar(datos_))
        cout << "  Aviso: no se pudieron guardar los datos en el disco.\n";
}

// ---------- perfil ----------
void Aplicacion::pedirEstudiante() {
    cout << "=== Bienvenido: configura tu perfil ===\n";
    string nombre = Texto::nombrePropio(Texto::limpiar(Consola::leerTexto("Nombre completo: ")));
    string codigo = Texto::limpiar(Consola::leerTexto("Codigo de estudiante: "));
    string carrera = Texto::mayusPrimera(Texto::limpiar(Consola::leerTexto("Carrera: ")));
    datos_.estudiante().setNombre(nombre == "" ? "Estudiante" : nombre);
    datos_.estudiante().setCodigo(codigo == "" ? "-" : codigo);
    datos_.estudiante().setCarrera(carrera == "" ? "-" : carrera);
    guardar();
}

// ---------- cursos ----------
void Aplicacion::mostrarCursos() const {
    cout << "\n--- MIS CURSOS ---\n";
    if (datos_.numCursos() == 0) {
        cout << "(todavia no hay cursos)\n";
        return;
    }
    for (int i = 0; i < datos_.numCursos(); i++) {
        const Curso& c = datos_.curso(i);
        cout << (i + 1) << ". " << c.getNombre() << "  (" << c.getCreditos() << " cred.)  ";
        if (c.pesoRegistrado() > 0) {
            cout << "Prom. ";
            Consola::imprimir(c.promedioEvaluado());
            cout << "  [" << Curso::textoSemaforo(c.semaforo()) << "]\n";
        } else {
            cout << "sin notas\n";
        }
    }
}

int Aplicacion::elegirCurso() const {
    mostrarCursos();
    if (datos_.numCursos() == 0) return -1;
    int n = Consola::leerEntero("Elige el numero del curso (0 para cancelar): ", 0, datos_.numCursos());
    return n - 1;
}

void Aplicacion::agregarCursoNuevo() {
    if (datos_.numCursos() >= Agenda::MAX_CURSOS) {
        cout << "Llegaste al maximo de " << Agenda::MAX_CURSOS << " cursos.\n";
        return;
    }
    cout << "\n--- Nuevo curso ---\n";
    string nombre = Texto::mayusPrimera(Texto::limpiar(Consola::leerTexto("Nombre del curso: ")));
    if (nombre == "") {
        cout << "El nombre del curso no puede estar vacio.\n";
        return;
    }
    if (datos_.nombreCursoRepetido(nombre)) {
        cout << "Ese curso ya existe.\n";
        return;
    }
    string docente = Texto::nombrePropio(Texto::limpiar(Consola::leerTexto("Docente: ")));
    int creditos = Consola::leerEntero("Creditos (1-10): ", 1, 10);

    datos_.agregarCurso(Curso(nombre, docente == "" ? "-" : docente, creditos));
    guardar();
    cout << "Curso agregado.\n";
}

void Aplicacion::editarCurso() {
    int i = elegirCurso();
    if (i < 0) return;
    Curso& c = datos_.curso(i);
    string viejo = c.getNombre();

    cout << "\n--- Editar curso (Enter deja el valor actual) ---\n";
    string nombre = Texto::limpiar(Consola::leerTexto("Nombre [" + c.getNombre() + "]: "));
    if (nombre == "") nombre = c.getNombre();
    nombre = Texto::mayusPrimera(nombre);
    if (datos_.nombreCursoRepetido(nombre, i)) {
        cout << "Ya existe otro curso con ese nombre.\n";
        return;
    }
    string docente = Texto::limpiar(Consola::leerTexto("Docente [" + c.getDocente() + "]: "));
    if (docente == "") docente = c.getDocente();
    docente = Texto::nombrePropio(docente);
    int creditos = Consola::leerEntero(
        "Creditos actuales " + to_string(c.getCreditos()) + ", nuevo valor (1-10): ", 1, 10);

    c.setNombre(nombre);
    c.setDocente(docente);
    c.setCreditos(creditos);
    if (nombre != viejo)       // las tareas apuntan al curso por su nombre: tambien se actualizan
        datos_.renombrarCursoEnTareas(viejo, nombre);
    guardar();
    cout << "Curso actualizado.\n";
}

void Aplicacion::eliminarCurso() {
    int i = elegirCurso();
    if (i < 0) return;
    string nombre = datos_.curso(i).getNombre();
    if (!Consola::preguntarSiNo("Eliminar \"" + nombre + "\" con sus notas y tareas?")) return;
    datos_.eliminarCurso(i);
    datos_.eliminarTareasDeCurso(nombre);
    guardar();
    cout << "Curso eliminado.\n";
}

void Aplicacion::menuCursos() {
    int opcion = -1;
    while (opcion != 0) {
        mostrarCursos();
        cout << "\n1. Agregar curso\n2. Editar curso\n3. Eliminar curso\n"
             << "4. Abrir un curso (ver y editar sus notas)\n0. Volver\n";
        opcion = Consola::leerEntero("Opcion: ", 0, 4);
        if (opcion == 1) {
            agregarCursoNuevo();
        } else if (opcion == 2) {
            editarCurso();
        } else if (opcion == 3) {
            eliminarCurso();
        } else if (opcion == 4) {
            int i = elegirCurso();
            if (i >= 0) menuNotas(i);
        }
    }
}

// ---------- notas ----------
void Aplicacion::agregarNota(Curso& c) {
    if (c.numNotas() >= Curso::MAX_NOTAS) {
        cout << "Este curso ya tiene el maximo de notas.\n";
        return;
    }
    double libre = c.pesoRestante();
    if (libre <= 0) {
        cout << "Este curso ya tiene el 100% de su peso evaluado.\n";
        return;
    }
    cout << "\n--- Nueva nota ---\n";
    string nombre = Texto::mayusPrimera(Texto::limpiar(Consola::leerTexto("Evaluacion (ej. Parcial): ")));
    if (nombre == "") {
        cout << "Escribe el nombre de la evaluacion.\n";
        return;
    }
    double valor = Consola::leerDecimal("Nota (0-20): ", 0, Nota::NOTA_MAXIMA);
    cout << "Peso libre en el curso: ";
    Consola::imprimir(libre, 1);
    cout << "%\n";
    double peso = Consola::leerDecimal("Peso de esta nota (%): ", pesoMinimo(libre), libre);
    c.agregarNota(Nota(nombre, valor, peso));
    guardar();
    cout << "Nota agregada.\n";
}

void Aplicacion::editarNota(Curso& c) {
    if (c.numNotas() == 0) {
        cout << "No hay notas para editar.\n";
        return;
    }
    int pos = Consola::leerEntero("Numero de la nota a editar (0 para cancelar): ", 0, c.numNotas()) - 1;
    if (pos < 0) return;
    Nota& n = c.nota(pos);
    double maxPeso = Texto::redondear(c.pesoRestante() + n.getPeso());

    cout << "\n--- Editar nota (Enter deja el nombre actual) ---\n";
    string nombre = Texto::limpiar(Consola::leerTexto("Evaluacion [" + n.getNombre() + "]: "));
    if (nombre == "") nombre = n.getNombre();
    n.setNombre(Texto::mayusPrimera(nombre));
    n.setValor(Consola::leerDecimal("Nota (0-20): ", 0, Nota::NOTA_MAXIMA));
    cout << "Peso maximo permitido: ";
    Consola::imprimir(maxPeso, 1);
    cout << "%\n";
    n.setPeso(Consola::leerDecimal("Peso de esta nota (%): ", pesoMinimo(maxPeso), maxPeso));
    guardar();
    cout << "Nota actualizada.\n";
}

void Aplicacion::eliminarNota(Curso& c) {
    if (c.numNotas() == 0) {
        cout << "No hay notas para eliminar.\n";
        return;
    }
    int pos = Consola::leerEntero("Numero de la nota a eliminar (0 para cancelar): ", 0, c.numNotas()) - 1;
    if (pos < 0) return;
    c.eliminarNota(pos);
    guardar();
    cout << "Nota eliminada.\n";
}

void Aplicacion::menuNotas(int posCurso) {
    int opcion = -1;
    while (opcion != 0) {
        Curso& c = datos_.curso(posCurso);
        c.mostrarNotas();
        cout << "\n1. Agregar nota\n2. Editar nota\n3. Eliminar nota\n0. Volver\n";
        opcion = Consola::leerEntero("Opcion: ", 0, 3);
        if (opcion == 1) agregarNota(c);
        else if (opcion == 2) editarNota(c);
        else if (opcion == 3) eliminarNota(c);
    }
}

// ---------- tareas ----------
void Aplicacion::mostrarTareas(int idx[]) const {
    cout << "\n--- TAREAS ---\n";
    datos_.ordenarTareas(idx);
    if (datos_.numTareas() == 0) {
        cout << "(todavia no hay tareas)\n";
        return;
    }
    for (int i = 0; i < datos_.numTareas(); i++)
        datos_.tarea(idx[i]).mostrarEnLista(i + 1);
}

void Aplicacion::agregarTareaNueva() {
    if (datos_.numCursos() == 0) {
        cout << "Primero registra un curso.\n";
        return;
    }
    if (datos_.numTareas() >= Agenda::MAX_TAREAS) {
        cout << "Llegaste al maximo de tareas.\n";
        return;
    }
    cout << "\n--- Nueva tarea ---\n";
    string titulo = Texto::mayusPrimera(Texto::limpiar(Consola::leerTexto("Titulo: ")));
    if (titulo == "") {
        cout << "Escribe el titulo de la tarea.\n";
        return;
    }
    int i = elegirCurso();
    if (i < 0) return;
    cout << "Fecha de entrega:\n";
    Fecha fecha = Fecha::leer();
    datos_.agregarTarea(Tarea(titulo, datos_.curso(i).getNombre(), fecha));
    guardar();
    cout << "Tarea agregada.\n";
}

void Aplicacion::editarTarea(int pos) {
    Tarea& t = datos_.tarea(pos);
    cout << "\n--- Editar tarea (Enter deja el titulo actual) ---\n";
    string titulo = Texto::limpiar(Consola::leerTexto("Titulo [" + t.getTitulo() + "]: "));
    if (titulo == "") titulo = t.getTitulo();
    t.setTitulo(Texto::mayusPrimera(titulo));

    int i = elegirCurso();
    if (i >= 0) t.setCurso(datos_.curso(i).getNombre());
    cout << "Nueva fecha de entrega:\n";
    t.setFecha(Fecha::leer());
    t.setCompletada(Consola::preguntarSiNo("Esta completada?"));
    guardar();
    cout << "Tarea actualizada.\n";
}

void Aplicacion::menuTareas() {
    int idx[Agenda::MAX_TAREAS];     // orden en que se muestran las tareas
    int opcion = -1;
    while (opcion != 0) {
        mostrarTareas(idx);
        cout << "\n1. Agregar tarea\n2. Editar tarea\n3. Marcar como completada\n4. Eliminar tarea\n0. Volver\n";
        opcion = Consola::leerEntero("Opcion: ", 0, 4);

        if (opcion == 1) {
            agregarTareaNueva();
        } else if (opcion >= 2 && opcion <= 4) {
            if (datos_.numTareas() == 0) {
                cout << "No hay tareas.\n";
                continue;
            }
            int n = Consola::leerEntero("Numero de la tarea (0 para cancelar): ", 0, datos_.numTareas());
            if (n == 0) continue;
            int pos = idx[n - 1];       // posicion real en el arreglo
            if (opcion == 2) {
                editarTarea(pos);
            } else if (opcion == 3) {
                datos_.tarea(pos).setCompletada(true);
                guardar();
                cout << "Tarea completada.\n";
            } else {
                datos_.eliminarTarea(pos);
                guardar();
                cout << "Tarea eliminada.\n";
            }
        }
    }
}

// ---------- promedios y menu principal ----------
void Aplicacion::mostrarPromedios() const {
    cout << "\n=== PROMEDIOS ===\n";
    if (datos_.numCursos() == 0) {
        cout << "Registra cursos y notas para ver tus promedios.\n";
        return;
    }
    double suma = 0;
    int creditos = 0;
    for (int i = 0; i < datos_.numCursos(); i++) {
        const Curso& c = datos_.curso(i);
        cout << "\n[" << Curso::textoSemaforo(c.semaforo()) << "] " << c.getNombre()
             << " (" << c.getCreditos() << " creditos)\n";
        c.mostrarDetalle();
        c.mostrarVeredicto();
        if (c.pesoRegistrado() > 0) {
            suma += c.promedioEvaluado() * c.getCreditos();
            creditos += c.getCreditos();
        }
    }
    cout << "\nPromedio ponderado general (por creditos): ";
    if (creditos > 0) Consola::imprimir(suma / creditos);
    else cout << "-";
    cout << "\n";
}

void Aplicacion::menuPrincipal() {
    int opcion = -1;
    while (opcion != 0) {
        const Persona& persona = datos_.estudiante();    // POLIMORFISMO: se usa como Persona
        cout << "\n==============================================\n";
        cout << " ASISTENTE ACADEMICO\n";
        cout << " " << persona.encabezado() << "\n";      // llama al encabezado() de Estudiante
        cout << "==============================================\n";
        cout << "1. Cursos y notas\n2. Tareas\n3. Promedios\n0. Salir\n";
        opcion = Consola::leerEntero("Opcion: ", 0, 3);
        if (opcion == 1) menuCursos();
        else if (opcion == 2) menuTareas();
        else if (opcion == 3) { mostrarPromedios(); Consola::pausa(); }
    }
    cout << "Hasta luego.\n";
}
