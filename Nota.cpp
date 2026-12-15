#include "Nota.h"
#include <sstream>
#include <iomanip>

Nota::Nota(const std::string& nombre, double valor, double peso)
    : nombre_(nombre), valor_(0), peso_(0) {
    setValor(valor);
    setPeso(peso);
}

bool Nota::setValor(double valor) {
    if (valor < 0 || valor > NOTA_MAXIMA) return false;
    valor_ = valor;
    return true;
}

bool Nota::setPeso(double peso) {
    if (peso < 0 || peso > 100) return false;
    peso_ = peso;
    return true;
}

std::string Nota::serializar() const {
    std::ostringstream ss;
    ss << nombre_ << "|" << std::fixed << std::setprecision(2) << valor_ << "|" << peso_;
    return ss.str();
}
