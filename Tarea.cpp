#include "Tarea.h"
#include <iostream>
#include <sstream>

using namespace std;

Tarea::Tarea(const string& titulo, const string& curso, const Fecha& fecha, bool completada)
    : titulo_(titulo), curso_(curso), fecha_(fecha), completada_(completada) {}

string Tarea::prioridad() const {
    int d = fecha_.diasRestantes();
    if (d < 0) return "VENCIDA";
    if (d <= 1) return "ALTA";
    if (d <= 4) return "MEDIA";
    return "BAJA";
}

bool Tarea::debeIrDespuesDe(const Tarea& otra) const {
    if (completada_ != otra.completada_) return completada_;    // las hechas van al final
    return fecha_.comoNumero() > otra.fecha_.comoNumero();
}

void Tarea::mostrarEnLista(int numero) const {
    cout << numero << ". ";
    if (completada_) cout << "[HECHA]   ";
    else cout << "[" << prioridad() << "] ";
    cout << titulo_ << "  |  " << curso_ << "  |  " << fecha_;     // usa el operator<< amigo de Fecha
    if (!completada_) {
        int dias = fecha_.diasRestantes();
        if (dias < 0) cout << "  (vencio hace " << -dias << " dia(s))";
        else if (dias == 0) cout << "  (es HOY)";
        else cout << "  (faltan " << dias << " dia(s))";
    }
    cout << "\n";
}

string Tarea::serializar() const {
    ostringstream ss;
    ss << titulo_ << "|" << curso_ << "|" << fecha_.getDia() << "|" << fecha_.getMes() << "|"
       << fecha_.getAnio() << "|" << (completada_ ? 1 : 0);
    return ss.str();
}
