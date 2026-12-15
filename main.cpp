// ============================================================
//  ASISTENTE ACADEMICO UNIVERSITARIO  (version consola, orientada a objetos)
//
//  Mapa del proyecto (cada pareja .h/.cpp es un modulo):
//    Registro.h            clase abstracta base (virtuales puros)
//    Persona.h             abstracta, hereda de Registro
//    Estudiante.h/.cpp     hereda de Persona
//    Nota / Curso / Tarea  heredan de Registro
//    Fecha                 fecha + friend operator<<
//    Texto / Consola       utilidades static
//    Agenda                guarda todos los datos
//    Almacenamiento        archivos .txt (friend de Agenda)
//    Aplicacion            menus y acciones
// ============================================================
#include "Aplicacion.h"

int main() {
    Aplicacion app;
    app.ejecutar();
    return 0;
}
