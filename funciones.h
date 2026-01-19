#ifndef FUNCIONES_H
#define FUNCIONES_H

#define MAX_PACIENTES 200
#define MAX_MEDICAMENTOS 500

typedef struct {
    char cedula[16];
    char nombre[60];
    int edad;
    int zona; 
} Paciente;

typedef struct {
    char cedula[16];      
    char nombre[40];      
    char dosis[40];       
    int frecuencia_horas; 
    int inicio_min;       
} Medicamento;

/* util */
void limpiarBuffer();
void leerLinea(char *dest, int tam);
int parseHoraMin(const char *hhmm); 
void formateaHora(int minutos, char *out, int outSize);

/* archivos */
void cargarDatos();
void guardarPacientes();
void guardarMedicamentos();

/* menu */
int menu();

/* acciones */
void registrarPaciente();
void registrarMedicamento();
void mostrarAgendaDia();
void generarAlertas();
void listarPorZona();

#endif
