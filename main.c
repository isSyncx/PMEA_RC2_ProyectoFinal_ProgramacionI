#include <stdio.h>
#include "funciones.h"

int main() {
    int op;

    cargarDatos();

    do {
        op = menu();
        switch (op) {
            case 1: registrarPaciente(); break;
            case 2: registrarMedicamento(); break;
            case 3: mostrarAgendaDia(); break;
            case 4: generarAlertas(); break;
            case 5: listarPorZona(); break;
            case 6: printf("Saliendo...\n"); break;
            default: printf("Opcion invalida.\n");
        }
    } while (op != 6);

    return 0;
}