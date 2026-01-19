#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "funciones.h"

/* ====== memoria ====== */
static Paciente pacientes[MAX_PACIENTES];
static Medicamento meds[MAX_MEDICAMENTOS];
static int totalPac = 0;
static int totalMed = 0;

/* ===== util ===== */
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void leerLinea(char *dest, int tam) {
    /* lee una linea quita salto */
    if (fgets(dest, tam, stdin) == NULL) {
        dest[0] = '\0';
        return;
    }
    size_t n = strlen(dest);
    if (n > 0 && dest[n - 1] == '\n') dest[n - 1] = '\0';
}

/* hhmm debe ser "HH:MM" */
int parseHoraMin(const char *hhmm) {
    int h = -1, m = -1;
    if (hhmm == NULL) return -1;
    if (sscanf(hhmm, "%d:%d", &h, &m) != 2) return -1;
    if (h < 0 || h > 23 || m < 0 || m > 59) return -1;
    return h * 60 + m;
}

void formateaHora(int minutos, char *out, int outSize) {
    int h = (minutos / 60) % 24;
    int m = minutos % 60;
    if (outSize >= 6) {
        snprintf(out, outSize, "%02d:%02d", h, m);
    } else if (outSize > 0) {
        out[0] = '\0';
    }
}

/* ===== helpers internos ===== */
static int buscarPacientePorCedula(const char *cedula) {
    int i;
    for (i = 0; i < totalPac; i++) {
        if (strcmp(pacientes[i].cedula, cedula) == 0) return i;
    }
    return -1;
}

static int pacienteTieneTratamiento(const char *cedula) {
    int i;
    for (i = 0; i < totalMed; i++) {
        if (strcmp(meds[i].cedula, cedula) == 0) return 1;
    }
    return 0;
}

/* ===== archivos ===== */
void cargarDatos() {
    FILE *fp;

    totalPac = 0;
    totalMed = 0;

    fp = fopen("pacientes.dat", "rb");
    if (fp != NULL) {
        totalPac = (int)fread(pacientes, sizeof(Paciente), MAX_PACIENTES, fp);
        fclose(fp);
    }

    fp = fopen("medicamentos.dat", "rb");
    if (fp != NULL) {
        totalMed = (int)fread(meds, sizeof(Medicamento), MAX_MEDICAMENTOS, fp);
        fclose(fp);
    }
}

void guardarPacientes() {
    FILE *fp = fopen("pacientes.dat", "wb");
    if (fp == NULL) {
        printf("Error: no se pudo guardar pacientes.dat\n");
        return;
    }
    fwrite(pacientes, sizeof(Paciente), totalPac, fp);
    fclose(fp);
}

void guardarMedicamentos() {
    FILE *fp = fopen("medicamentos.dat", "wb");
    if (fp == NULL) {
        printf("Error: no se pudo guardar medicamentos.dat\n");
        return;
    }
    fwrite(meds, sizeof(Medicamento), totalMed, fp);
    fclose(fp);
}

/* ===== menu ===== */
int menu() {
    int op;
    printf("\n=== SISTEMA DE RECORDATORIO DE MEDICAMENTOS ===\n");
    printf("1) Registrar paciente\n");
    printf("2) Registrar medicamento del paciente\n");
    printf("3) Mostrar agenda del dia\n");
    printf("4) Generar alertas (ingresar hora actual)\n");
    printf("5) Listar por zona (pacientes con tratamiento)\n");
    printf("6) Salir\n");
    printf("Seleccione: ");
    scanf("%d", &op);
    limpiarBuffer();
    return op;
}

/* ===== acciones ===== */
void registrarPaciente() {
    Paciente p;
    char tmp[80];

    if (totalPac >= MAX_PACIENTES) {
        printf("No se puede registrar: limite de pacientes alcanzado.\n");
        return;
    }

    printf("Cedula: ");
    leerLinea(p.cedula, sizeof(p.cedula));

    if (p.cedula[0] == '\0') {
        printf("Cedula invalida.\n");
        return;
    }

    if (buscarPacientePorCedula(p.cedula) != -1) {
        printf("Ya existe un paciente con esa cedula.\n");
        return;
    }

    printf("Nombre: ");
    leerLinea(p.nombre, sizeof(p.nombre));

    printf("Edad: ");
    leerLinea(tmp, sizeof(tmp));
    p.edad = atoi(tmp);

    printf("Zona (1-5): ");
    leerLinea(tmp, sizeof(tmp));
    p.zona = atoi(tmp);

    if (p.zona < 1 || p.zona > 5) {
        printf("Zona invalida. Debe ser 1 a 5.\n");
        return;
    }

    pacientes[totalPac] = p;
    totalPac++;

    guardarPacientes();
    printf("Paciente registrado y guardado.\n");
}

void registrarMedicamento() {
    Medicamento m;
    char tmp[80];
    int idxPac;

    if (totalMed >= MAX_MEDICAMENTOS) {
        printf("No se puede registrar: limite de medicamentos alcanzado.\n");
        return;
    }

    printf("Cedula del paciente: ");
    leerLinea(m.cedula, sizeof(m.cedula));

    idxPac = buscarPacientePorCedula(m.cedula);
    if (idxPac == -1) {
        printf("No existe paciente con esa cedula. Registre al paciente primero.\n");
        return;
    }

    printf("Nombre del medicamento: ");
    leerLinea(m.nombre, sizeof(m.nombre));

    printf("Dosis (ej: 1 tableta / 10 ml): ");
    leerLinea(m.dosis, sizeof(m.dosis));

    printf("Frecuencia (cada X horas): ");
    leerLinea(tmp, sizeof(tmp));
    m.frecuencia_horas = atoi(tmp);

    if (m.frecuencia_horas <= 0 || m.frecuencia_horas > 24) {
        printf("Frecuencia invalida.\n");
        return;
    }

    printf("Hora de inicio (HH:MM): ");
    leerLinea(tmp, sizeof(tmp));
    m.inicio_min = parseHoraMin(tmp);

    if (m.inicio_min < 0) {
        printf("Hora invalida. Use formato HH:MM.\n");
        return;
    }

    meds[totalMed] = m;
    totalMed++;

    guardarMedicamentos();
    printf("Medicamento registrado y guardado.\n");
}

/* imprime agenda para un medicamento ¿*/
static void imprimirAgendaMedicamento(const Medicamento *m) {
    int paso = m->frecuencia_horas * 60;
    int t = m->inicio_min;
    char hora[8];

    while (t < 24 * 60) {
        formateaHora(t, hora, sizeof(hora));
        printf("   - %s | %s (%s)\n", hora, m->nombre, m->dosis);
        t += paso;
    }
}

void mostrarAgendaDia() {
    int i, j;
    int tiene;

    if (totalPac == 0) {
        printf("No hay pacientes registrados.\n");
        return;
    }
    if (totalMed == 0) {
        printf("No hay medicamentos registrados.\n");
        return;
    }

    printf("\n=== AGENDA DEL DIA (00:00 - 23:59) ===\n");

    for (i = 0; i < totalPac; i++) {
        tiene = 0;
        for (j = 0; j < totalMed; j++) {
            if (strcmp(meds[j].cedula, pacientes[i].cedula) == 0) {
                if (!tiene) {
                    printf("\nPaciente: %s | Cedula: %s | Zona: %d\n",
                           pacientes[i].nombre, pacientes[i].cedula, pacientes[i].zona);
                    tiene = 1;
                }
                imprimirAgendaMedicamento(&meds[j]);
            }
        }
    }
}

/* genera alertas para todos, según hora actual */
void generarAlertas() {
    char tmp[80];
    int ahora, i, t, paso;
    char hora[8];
    int hubo = 0;

    if (totalMed == 0) {
        printf("No hay medicamentos registrados.\n");
        return;
    }

    printf("Ingrese la hora actual (HH:MM): ");
    leerLinea(tmp, sizeof(tmp));
    ahora = parseHoraMin(tmp);

    if (ahora < 0) {
        printf("Hora invalida.\n");
        return;
    }

    printf("\n=== ALERTAS ===\n");

    for (i = 0; i < totalMed; i++) {
        paso = meds[i].frecuencia_horas * 60;
        t = meds[i].inicio_min;

        while (t < 24 * 60) {
            if (t == ahora) {
                formateaHora(t, hora, sizeof(hora));
                printf("Te toca tomar %s (%s) a las %s | Cedula: %s\n",
                       meds[i].nombre, meds[i].dosis, hora, meds[i].cedula);
                hubo = 1;
            } else if (t < ahora) {
                formateaHora(t, hora, sizeof(hora));
                printf("Medicamento atrasado: %s (%s) debia ser a las %s | Cedula: %s\n",
                       meds[i].nombre, meds[i].dosis, hora, meds[i].cedula);
                hubo = 1;
            }
            t += paso;
        }
    }

    if (!hubo) {
        printf("No hay alertas para esa hora.\n");
    }
}

void listarPorZona() {
    int conteo[6] = {0,0,0,0,0,0};
    int i;

    if (totalPac == 0) {
        printf("No hay pacientes registrados.\n");
        return;
    }

    for (i = 0; i < totalPac; i++) {
        if (pacienteTieneTratamiento(pacientes[i].cedula)) {
            if (pacientes[i].zona >= 1 && pacientes[i].zona <= 5) {
                conteo[pacientes[i].zona]++;
            }
        }
    }

    printf("\n=== PACIENTES CON TRATAMIENTO POR ZONA ===\n");
    printf("Zona 1: %d\n", conteo[1]);
    printf("Zona 2: %d\n", conteo[2]);
    printf("Zona 3: %d\n", conteo[3]);
    printf("Zona 4: %d\n", conteo[4]);
    printf("Zona 5: %d\n", conteo[5]);
}