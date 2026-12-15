#include "Consola.h"
#include "Texto.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>

using namespace std;   // solo en .cpp, NUNCA en un .h (Tema 9)

string Consola::leerTexto(const string& mensaje) {
    string s;
    cout << mensaje;
    if (!getline(cin, s)) exit(0);
    return s;
}

int Consola::leerEntero(const string& mensaje, int minimo, int maximo) {
    int n = 0;     // Tema 9: variable siempre inicializada
    while (true) {
        cout << mensaje;
        if (cin >> n && n >= minimo && n <= maximo) {
            cin.ignore(10000, '\n');
            return n;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "  Valor no valido. Debe estar entre " << minimo << " y " << maximo << ".\n";
    }
}

double Consola::leerDecimal(const string& mensaje, double minimo, double maximo) {
    double x = 0;
    while (true) {
        cout << mensaje;
        if (cin >> x && x >= minimo && x <= maximo) {
            cin.ignore(10000, '\n');
            return x;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "  Valor no valido. Debe estar entre " << minimo << " y " << maximo << ".\n";
    }
}

bool Consola::preguntarSiNo(const string& mensaje) {
    while (true) {
        string r = Texto::aMinuscula(Texto::quitarEspacios(leerTexto(mensaje + " (s/n): ")));
        if (r == "s" || r == "si") return true;
        if (r == "n" || r == "no") return false;
        cout << "  Responde s o n.\n";
    }
}

void Consola::pausa(const string& mensaje) {
    leerTexto(mensaje);
}

void Consola::imprimir(double x, int decimales) {
    cout << fixed << setprecision(decimales) << x;
}
