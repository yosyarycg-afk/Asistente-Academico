#include "Texto.h"
#include <cctype>
#include <cmath>

using std::string;

string Texto::quitarEspacios(const string& s) {
    int inicio = 0;
    int fin = (int)s.length() - 1;
    while (inicio <= fin && s[inicio] == ' ') inicio++;
    while (fin >= inicio && s[fin] == ' ') fin--;
    return s.substr(inicio, fin - inicio + 1);
}

// El simbolo '|' separa campos en los archivos, por eso se cambia por '/'
string Texto::limpiar(const string& s) {
    string r = s;
    for (int i = 0; i < (int)r.length(); i++)
        if (r[i] == '|') r[i] = '/';
    return quitarEspacios(r);
}

// Tema 9: tolower/toupper necesitan (unsigned char); con tildes o enie, un char
// negativo produce comportamiento indefinido.
string Texto::aMinuscula(string s) {
    for (int i = 0; i < (int)s.length(); i++)
        s[i] = (char)std::tolower((unsigned char)s[i]);
    return s;
}

string Texto::mayusPrimera(const string& texto) {
    string s = quitarEspacios(texto);
    if (s != "") s[0] = (char)std::toupper((unsigned char)s[0]);
    return s;
}

bool Texto::esParticula(const string& palabra) {
    const string particulas[7] = {"de", "del", "la", "las", "los", "y", "e"};
    for (int i = 0; i < 7; i++)
        if (palabra == particulas[i]) return true;
    return false;
}

string Texto::nombrePropio(const string& original) {
    string texto = quitarEspacios(original) + " ";   // el espacio final cierra la ultima palabra
    string resultado = "";
    string palabra = "";
    bool esPrimera = true;
    for (int i = 0; i < (int)texto.length(); i++) {
        if (texto[i] != ' ') {
            palabra += texto[i];
        } else if (palabra != "") {
            string minuscula = aMinuscula(palabra);
            if (!esPrimera && esParticula(minuscula)) palabra = minuscula;
            else palabra[0] = (char)std::toupper((unsigned char)palabra[0]);
            if (!esPrimera) resultado += " ";
            resultado += palabra;
            esPrimera = false;
            palabra = "";
        }
    }
    return resultado;
}

double Texto::redondear(double x) {
    return std::round(x * 100.0) / 100.0;
}
