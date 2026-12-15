// ============================================================
//  Curso.h  -  un curso con sus notas
//  Tema 4: MAX_NOTAS es static (una sola copia para todos los cursos)
//  Tema 6/7: hereda de Registro y sobreescribe sus metodos
//  Tema 8: el arreglo de notas es PRIVADO; se accede solo por metodos
// ============================================================
#ifndef CURSO_H
#define CURSO_H

#include "Registro.h"
#include "Nota.h"
#include <string>

class Curso : public Registro {
public:
    static const int MAX_NOTAS = 15;

    enum Semaforo { VERDE = 0, NARANJA = 1, ROJO = 2 };

    // Curso() -> vacio ; Curso("Algebra") ; Curso("Algebra", "Perez", 4)
    Curso(const std::string& nombre = "", const std::string& docente = "-", int creditos = 0);

    // --- lectura / escritura controlada ---
    const std::string& getNombre() const { return nombre_; }
    const std::string& getDocente() const { return docente_; }
    int getCreditos() const { return creditos_; }
    void setNombre(const std::string& nombre) { nombre_ = nombre; }
    void setDocente(const std::string& docente) { docente_ = docente; }
    void setCreditos(int creditos) { creditos_ = (creditos < 0) ? 0 : creditos; }

    // --- notas ---
    int numNotas() const { return numNotas_; }
    const Nota& nota(int pos) const;
    Nota& nota(int pos);
    bool agregarNota(const Nota& n);
    void eliminarNota(int pos);

    // --- calculos ---
    double pesoRegistrado() const;
    double pesoRestante() const;
    double puntosAcumulados() const;     // suma de (nota * peso / 100)
    double promedioEvaluado() const;
    double notaNecesaria() const;        // promedio que necesitas en lo que falta para llegar a 11
    Semaforo semaforo() const;
    static std::string textoSemaforo(Semaforo s);

    // --- pantalla ---
    void mostrarDetalle() const;
    void mostrarVeredicto() const;
    void mostrarNotas() const;

    // --- archivos ---
    std::string serializar() const override;    // "nombre|docente|creditos"
    std::string tipo() const override { return "Curso"; }
    std::string serializarNotas() const;        // una linea por nota: "curso|nombre|valor|peso"

private:
    std::string nombre_;
    std::string docente_;
    int creditos_;
    Nota notas_[MAX_NOTAS];    // arreglo de objetos
    int numNotas_;             // cuantas posiciones estan usadas
};

#endif
