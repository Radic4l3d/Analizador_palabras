#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// --- CONFIGURACIÓN ---
#define MAX_ESTADOS 20
#define ASCII_SIZE 128
#define ERROR_STATE -1

// Definimos si un estado es final y qué token representa
// 0: No final, 1: IF, 2: INT, 3: ELSE
int tipos_finales[MAX_ESTADOS]; 

// Tabla de Transición
int tabla[MAX_ESTADOS][ASCII_SIZE];

// --- ESTRUCTURAS ---
typedef struct {
    int fila;
    int columna;
} Coordenada;

// --- FUNCIONES DE INICIALIZACIÓN (Manual como pediste) ---
void iniciar_automata() {
    // 1. Limpiar tabla con -1 (Error por defecto)
    for(int i=0; i<MAX_ESTADOS; i++) {
        tipos_finales[i] = 0; // 0 significa no es final
        for(int j=0; j<ASCII_SIZE; j++) {
            tabla[i][j] = ERROR_STATE;
        }
    }

    // 2. Transiciones manuales para: if, int, else
    
    // Estado 0 (Inicial)
    tabla[0]['i'] = 1;
    tabla[0]['e'] = 5;

    // Camino para 'if' e 'int' (Estado 1: vi una 'i')
    tabla[1]['f'] = 2; // llego a if
    tabla[1]['n'] = 3; // sigo camino int

    // Estado 2 (Final IF)
    tipos_finales[2] = 1; // ID 1 para "IF"

    // Camino restante 'int'
    tabla[3]['t'] = 4;
    tipos_finales[4] = 2; // ID 2 para "INT"

    // Camino 'else'
    tabla[5]['l'] = 6;
    tabla[6]['s'] = 7;
    tabla[7]['e'] = 8;
    tipos_finales[8] = 3; // ID 3 para "ELSE"
}

// --- LOGGING E HISTORIAL (Requisito 5) ---
void log_historia(FILE *f_log, char char_leido, int estado_actual, int estado_sig) {
    fprintf(f_log, "Leido: '%c' | Transicion: %d -> %d\n", char_leido, estado_actual, estado_sig);
    // También imprimimos en consola para debug
    printf("Log: '%c' [%d -> %d]\n", char_leido, estado_actual, estado_sig);
}

// --- SIMULACIÓN GRÁFICA (Placeholder para Requisito 6) ---
void graficar_estado(int estado_actual) {
    // AQUÍ iría el código de Raylib o SDL2.
    // Por ahora, simulamos gráfico limpiando pantalla o mostrando estado visual
    printf("\n--- [MODO GRAFICO SIMULADO] ---\n");
    printf("Estado Activo: (( %d ))\n", estado_actual);
    if (tipos_finales[estado_actual] > 0) printf("ESTADO FINAL ALCANZADO\n");
    printf("-------------------------------\n");
}

// --- MOTOR PRINCIPAL ---
void analizar_archivo(const char* nombre_archivo) {
    FILE *archivo = fopen(nombre_archivo, "r");
    FILE *log = fopen("historial_automata.txt", "w");
    
    if (!archivo) { printf("No se pudo abrir el archivo.\n"); return; }

    int estado_actual = 0;
    int estado_siguiente = 0;
    char c;
    int linea = 1, col = 0;
    
    // Buffer para guardar la palabra que estamos armando (solo para mostrar)
    char lexema[50];
    int idx_lex = 0;

    fprintf(log, "--- INICIO DEL ANALISIS ---\n");

    while ((c = fgetc(archivo)) != EOF) {
        col++;
        
        // Manejo de espacios/saltos para resetear automata si es necesario
        if (isspace(c)) {
            if (c == '\n') { linea++; col = 0; }
            
            // Si estábamos en un estado final antes del espacio, confirmamos la palabra
            if (estado_actual != 0 && tipos_finales[estado_actual] > 0) {
                 printf("\n>> PALABRA ENCONTRADA en (%d, %d): ID Tipo %d\n", linea, col-idx_lex, tipos_finales[estado_actual]);
            }
            
            estado_actual = 0; // Reset al inicio
            idx_lex = 0;
            continue;
        }

        // Obtener siguiente movimiento de la tabla
        estado_siguiente = tabla[estado_actual][(int)c];

        // Guardar historia
        log_historia(log, c, estado_actual, estado_siguiente);
        
        // Actualizar modo gráfico
        graficar_estado(estado_siguiente);

        if (estado_siguiente != ERROR_STATE) {
            estado_actual = estado_siguiente;
            lexema[idx_lex++] = c;
            lexema[idx_lex] = '\0';
        } else {
            // Manejo de error o palabra no reconocida
            // Para simplificar, si hay error, reseteamos (o manejamos lógica de rechazo)
            estado_actual = 0; 
            idx_lex = 0;
        }
    }

    fclose(archivo);
    fclose(log);
}

int main() {
    iniciar_automata();
    
    // Crear un archivo de prueba temporalmente
    FILE *f = fopen("codigo_test.c", "w");
    fprintf(f, "if int else if");
    fclose(f);

    printf("Iniciando analisis de 'codigo_test.c'...\n");
    analizar_archivo("codigo_test.c");

    return 0;
}