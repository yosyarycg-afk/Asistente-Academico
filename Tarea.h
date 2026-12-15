// ============================================================
//  Tarea.h  -  una tarea con fecha de entrega
// ============================================================
#ifndef TAREA_H
#define TAREA_H

#include "Registro.h"
#include "Fecha.h"
#include <string>

class Tarea : public Registro {
public:
    Tarea(const std::string& titulo = "", const std::string& curso = "",
          const Fecha& fecha = Fecha(), bool completada = false);

    const std::string& getTitulo() const { return titulo_; }
    const std::string& getCurso() const { return curso_; }
    const Fecha& getFecha() const { return fecha_; }
    bool estaCompletada() const { return completada_; }

    void setTitulo(const std::string& titulo) { titulo_ = titulo; }
    void setCurso(const std::string& curso) { curso_ = curso; }
    void setFecha(const Fecha& fecha) { fecha_ = fecha; }
    void setCompletada(bool completada) { completada_ = completada; }

    std::string prioridad() const;                  // VENCIDA / ALTA / MEDIA / BAJA
    bool debeIrDespuesDe(const Tarea& otra) const;  // regla de orden: pendientes primero, por fecha
    void mostrarEnLista(int numero) const;

    std::string serializar() const override;        // "titulo|curso|dia|mes|anio|0/1"
    std::string tipo() const override { return "Tarea"; }

private:
    std::string titulo_;
    std::string curso_;
    Fecha fecha_;
    bool completada_;
};

#endif
