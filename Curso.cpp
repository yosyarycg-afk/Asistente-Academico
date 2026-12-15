#include "Curso.h"
#include "Consola.h"
#include "Texto.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

using namespace std;

Curso::Curso(const string& nombre, const string& docente, int creditos)
    : nombre_(nombre), docente_(docente), creditos_(0), numNotas_(0) {
    setCreditos(creditos);
}

const Nota& Curso::nota(int pos) const {
    if (pos < 0 || pos >= numNotas_) throw out_of_range("Curso::nota: posicion fuera de rango");
    return notas_[pos];
}

Nota& Curso::nota(int pos) {
    if (pos < 0 || pos >= numNotas_) throw out_of_range("Curso::nota: posicion fuera de rango");
    return notas_[pos];
}

bool Curso::agregarNota(const Nota& n) {
    if (numNotas_ >= MAX_NOTAS) return false;      // el arreglo esta lleno
    notas_[numNotas_] = n;
    numNotas_++;
    return true;
}

void Curso::eliminarNota(int pos) {
    if (pos < 0 || pos >= numNotas_) return;
    for (int i = pos; i < numNotas_ - 1; i++)      // corre las notas una posicion a la izquierda
        notas_[i] = notas_[i + 1];
    numNotas_--;
}

double Curso::pesoRegistrado() const {
    double total = 0;
    for (int i = 0; i < numNotas_; i++) total += notas_[i].getPeso();
    return Texto::redondear(total);
}

double Curso::pesoRestante() const {
    double restante = Texto::redondear(100.0 - pesoRegistrado());
    if (restante < 0) restante = 0;
    return restante;
}

double Curso::puntosAcumulados() const {
    double total = 0;
    for (int i = 0; i < numNotas_; i++)
        total += notas_[i].getValor() * notas_[i].getPeso() / 100.0;
    return total;
}

double Curso::promedioEvaluado() const {
    double pr = pesoRegistrado();
    if (pr <= 0) return 0;
    return puntosAcumulados() * 100.0 / pr;
}

double Curso::notaNecesaria() const {
    double r = pesoRestante();
    if (r <= 0) return 0;
    return (Nota::NOTA_APROBATORIA - puntosAcumulados()) / (r / 100.0);
}

Curso::Semaforo Curso::semaforo() const {
    if (pesoRestante() <= 0) {                     // el curso ya termino
        if (puntosAcumulados() >= Nota::NOTA_APROBATORIA) return VERDE;
        return ROJO;
    }
    double necesaria = notaNecesaria();
    if (necesaria <= 0) return VERDE;
    if (necesaria > Nota::NOTA_MAXIMA) return ROJO;
    return NARANJA;
}

string Curso::textoSemaforo(Semaforo s) {
    if (s == VERDE) return "VERDE";
    if (s == NARANJA) return "NARANJA";
    return "ROJO";
}

void Curso::mostrarDetalle() const {
    cout << "Evaluado: ";
    Consola::imprimir(pesoRegistrado(), 1);
    cout << "% del curso  |  Puntos acumulados: ";
    Consola::imprimir(puntosAcumulados(), 2);
    cout << " / 20\n";
    if (pesoRegistrado() > 0) {
        cout << "Promedio de lo evaluado: ";
        Consola::imprimir(promedioEvaluado());          // usa los 2 decimales por defecto
        cout << "\n";
    }
    if (pesoRestante() > 0) {
        cout << "Falta evaluar: ";
        Consola::imprimir(pesoRestante(), 1);
        cout << "%\n";
    }
}

void Curso::mostrarVeredicto() const {
    if (pesoRestante() <= 0) {
        double fin = puntosAcumulados();
        cout << "NOTA FINAL: ";
        Consola::imprimir(fin);
        if (fin >= Nota::NOTA_APROBATORIA) cout << "  ->  APROBADO\n";
        else cout << "  ->  DESAPROBADO\n";
        return;
    }
    double necesaria = notaNecesaria();
    if (necesaria <= 0) {
        cout << "Ya aprobaste el curso, sin importar lo que falte.\n";
    } else if (necesaria > Nota::NOTA_MAXIMA) {
        cout << "Necesitarias ";
        Consola::imprimir(necesaria);
        cout << " en lo que falta: ya no es posible aprobar.\n";
    } else {
        cout << "Necesitas promedio ";
        Consola::imprimir(necesaria);
        cout << " en lo que falta para aprobar.\n";
    }
}

void Curso::mostrarNotas() const {
    cout << "\n=== " << nombre_ << " ===\n";
    cout << "Docente: " << docente_ << "\n\n";
    if (numNotas_ == 0) {
        cout << "(este curso todavia no tiene notas)\n";
    } else {
        cout << "N.  Evaluacion                Nota    Peso\n";
        for (int i = 0; i < numNotas_; i++) {
            cout << (i + 1) << ".  " << left << setw(24) << notas_[i].getNombre() << right << "  ";
            Consola::imprimir(notas_[i].getValor(), 1);
            cout << "   ";
            Consola::imprimir(notas_[i].getPeso(), 1);
            cout << " %\n";
        }
    }
    cout << "\n";
    mostrarDetalle();
    cout << "[" << textoSemaforo(semaforo()) << "] ";
    mostrarVeredicto();
}

string Curso::serializar() const {
    ostringstream ss;
    ss << nombre_ << "|" << docente_ << "|" << creditos_;
    return ss.str();
}

string Curso::serializarNotas() const {
    string texto = "";
    for (int i = 0; i < numNotas_; i++)
        texto += nombre_ + "|" + notas_[i].serializar() + "\n";
    return texto;
}
