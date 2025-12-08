/* * INSTITUTO POLITÉCNICO NACIONAL - ESCOM
 * MOTOR DE ANÁLISIS LÉXICO (DFA + PDA)
 * Autor: [Tu Nombre]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// --- CONFIGURACIÓN ---
#define MAX_ESTADOS 300   // Suficientes para 32 palabras en estructura Trie
#define MAX_CHARS 128     // Tabla ASCII
#define ARCHIVO_LOG "bitacora_automata.csv"
#define ARCHIVO_REPORTE "reporte_tokens.txt"

// Lista oficial de palabras reservadas ANSI C
const char *KEYWORDS[] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "int", "long", "register", "return", "short", "signed", "sizeof", "static",
    "struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "while"
};

// --- ESTRUCTURAS GLOBALES ---
int tabla_transicion[MAX_ESTADOS][MAX_CHARS];
int es_estado_final[MAX_ESTADOS]; // 0: No, 1: Si
int contador_estados = 1; // 0 es el inicial

// Estructura para reporte de hallazgos
typedef struct {
    char palabra[20];
    int linea;
    int col;
} Hallazgo;

// --- FUNCIONES DEL AUTOMATA (PUNTOS 1 y 2) ---

// Inicializa la tabla con -1
void inicializar_tabla() {
    memset(tabla_transicion, -1, sizeof(tabla_transicion));
    memset(es_estado_final, 0, sizeof(es_estado_final));
}

// Algoritmo de Construcción del Trie (Generador de DFA)
void construir_automata() {
    inicializar_tabla();
    int num_words = sizeof(KEYWORDS) / sizeof(KEYWORDS[0]);

    for (int i = 0; i < num_words; i++) {
        int estado_actual = 0;
        const char *palabra = KEYWORDS[i];
        
        for (int j = 0; j < strlen(palabra); j++) {
            char c = palabra[j];
            
            // Si no existe transición, crear nuevo estado
            if (tabla_transicion[estado_actual][(int)c] == -1) {
                tabla_transicion[estado_actual][(int)c] = contador_estados;
                contador_estados++;
            }
            // Moverse al siguiente estado
            estado_actual = tabla_transicion[estado_actual][(int)c];
        }
        // Marcar el último estado como final
        es_estado_final[estado_actual] = 1;
    }
}

// --- FUNCIÓN PRINCIPAL DE ANÁLISIS ---
void analizar(const char *archivo_entrada) {
    FILE *fuente = fopen(archivo_entrada, "r");
    FILE *log = fopen(ARCHIVO_LOG, "w");
    FILE *rep = fopen(ARCHIVO_REPORTE, "w");

    if (!fuente || !log || !rep) {
        printf("Error: No se pueden abrir los archivos necesarios.\n");
        return;
    }

    // Cabeceras
    fprintf(log, "ESTADO_ANT,CHAR,ESTADO_SIG,ES_FINAL,TOKEN_DETECTADO\n");
    fprintf(rep, "--- REPORTE DE PALABRAS RESERVADAS ENCONTRADAS ---\n");
    fprintf(rep, "%-15s | %-8s | %-8s\n", "PALABRA", "LINEA", "COLUMNA");
    fprintf(rep, "---------------------------------------------\n");

    int estado_actual = 0;
    int linea = 1, col = 0;
    char c;
    char buffer[50]; // Para reconstruir la palabra
    int buf_idx = 0;
    int total_palabras = 0;

    // -- INICIO LECTURA CARACTER POR CARACTER (Punto 3 y 4) --
    while ((c = fgetc(fuente)) != EOF) {
        col++;
        
        int estado_siguiente = -1;
        int codigo_ascii = (int)c;
        
        // Validación básica de rango ASCII
        if (codigo_ascii >= 0 && codigo_ascii < MAX_CHARS) {
            estado_siguiente = tabla_transicion[estado_actual][codigo_ascii];
        }

        // Lógica de Reconocimiento
        // Si hay transición válida, avanzamos
        if (estado_siguiente != -1) {
            fprintf(log, "%d,%c,%d,0,0\n", estado_actual, (c=='\n'?' ':c), estado_siguiente);
            estado_actual = estado_siguiente;
            buffer[buf_idx++] = c;
        } 
        else {
            // El camino se rompió. Verificamos si donde estábamos era final.
            if (estado_actual != 0 && es_estado_final[estado_actual]) {
                // ¡Confirmado! Era una palabra reservada válida hasta el char anterior
                buffer[buf_idx] = '\0';
                
                // (Punto 4: Enumerar, contar y anotar posición)
                total_palabras++;
                fprintf(rep, "%-15s | %-8d | %-8d\n", buffer, linea, col - buf_idx - 1);
                
                // Log especial para Python avisando que encontró palabra
                fprintf(log, "%d,%c,0,1,1\n", estado_actual, (c=='\n'?' ':c)); 
            } else {
                // Log normal de reset
                fprintf(log, "%d,%c,0,0,0\n", estado_actual, (c=='\n'?' ':c));
            }

            // Resetear autómata
            estado_actual = 0;
            buf_idx = 0;
            
            // Caso especial: Si el caracter actual inicia una nueva palabra inmediatamente (ej: "int;if")
            // Revisamos si desde 0 hay camino con 'c'
            if (tabla_transicion[0][codigo_ascii] != -1) {
                estado_siguiente = tabla_transicion[0][codigo_ascii];
                fprintf(log, "0,%c,%d,0,0\n", (c=='\n'?' ':c), estado_siguiente);
                estado_actual = estado_siguiente;
                buffer[buf_idx++] = c;
            }
        }

        // Control de líneas
        if (c == '\n') {
            linea++;
            col = 0;
        }
    }

    fprintf(rep, "\nTotal de palabras encontradas: %d\n", total_palabras);
    printf("Analisis completado. Ver %s y %s\n", ARCHIVO_LOG, ARCHIVO_REPORTE);

    fclose(fuente);
    fclose(log);
    fclose(rep);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        // Crear archivo de prueba por defecto si no se pasa argumento
        FILE *f = fopen("test.c", "w");
        fprintf(f, "int main() { if (a) { return; } else { while(1); } }");
        fclose(f);
        printf("Creado archivo de prueba 'test.c'\n");
        argv[1] = "test.c";
    }

    construir_automata(); // Punto 1 y 2 implícito
    analizar(argv[1]);

    return 0;
}