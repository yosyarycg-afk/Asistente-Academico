#include "Fecha.h"
#include "Consola.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <cmath>

Fecha::Fecha(int dia, int mes, int anio) : dia_(dia), mes_(mes), anio_(anio) {}

bool Fecha::esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
}

int Fecha::diasDelMes(int mes, int anio) {
    static const int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes == 2 && esBisiesto(anio)) return 29;
    return dias[mes - 1];
}

bool Fecha::esValida() const {
    if (anio_ < 2000 || anio_ > 2100) return false;
    if (mes_ < 1 || mes_ > 12) return false;
    if (dia_ < 1 || dia_ > diasDelMes(mes_, anio_)) return false;
    return true;
}

bool Fecha::establecer(int dia, int mes, int anio) {
    Fecha prueba(dia, mes, anio);
    if (!prueba.esValida()) return false;
    *this = prueba;
    return true;
}

int Fecha::comoNumero() const {
    return anio_ * 10000 + mes_ * 100 + dia_;
}

int Fecha::diasRestantes() const {
    time_t ahora = time(0);
    tm hoy = *localtime(&ahora);
    hoy.tm_hour = 12; hoy.tm_min = 0; hoy.tm_sec = 0; hoy.tm_isdst = -1;
    tm entrega = hoy;
    entrega.tm_mday = dia_;
    entrega.tm_mon = mes_ - 1;
    entrega.tm_year = anio_ - 1900;
    double segundos = difftime(mktime(&entrega), mktime(&hoy));
    return (int)std::round(segundos / 86400.0);
}

Fecha Fecha::leer() {
    Fecha f;
    while (true) {
        int dia = Consola::leerEntero("  Dia: ", 1, 31);
        int mes = Consola::leerEntero("  Mes: ", 1, 12);
        int anio = Consola::leerEntero("  Año: ", 2000, 2100);
        if (f.establecer(dia, mes, anio)) return f;
        std::cout << "  Esa fecha no existe. Intenta otra vez.\n";
    }
}

std::ostream& operator<<(std::ostream& os, const Fecha& f) {
    os << std::setfill('0') << std::setw(2) << f.dia_ << "/" << std::setw(2) << f.mes_ << "/"
       << f.anio_ << std::setfill(' ');
    return os;
}
