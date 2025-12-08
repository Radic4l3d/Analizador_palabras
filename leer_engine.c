#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// --- CONFIGURACIÓN ---
#define MAX_STACK 1000
#define MAX_ESTADOS 20
#define ERROR_STATE -1

// --- ESTRUCTURAS ---

// 1. Estructura para el PDA (Pila para llaves)
typedef struct {
    char items[MAX_STACK];
    int top;
} Stack;

// 2. Estructura para conteo estadístico
typedef struct {
    int letras;
    int digitos;
    int espacios; // espacios y tabs
    int saltos_linea;
    int simbolos; // operadores, llaves, etc.
} Contadores;

// --- VARIABLES GLOBALES ---
int tabla[MAX_ESTADOS][128]; // Tabla de transición DFA
int tipos_finales[MAX_ESTADOS]; // 0: No final, >0: ID del Token

// --- FUNCIONES DE PILA (PDA) ---
void init_stack(Stack *s) { s->top = -1; }
int is_empty(Stack *s) { return s->top == -1; }
void push(Stack *s, char c) { 
    if(s->top < MAX_STACK - 1) s->items[++(s->top)] = c; 
}
char pop(Stack *s) { 
    if(!is_empty(s)) return s->items[(s->top)--]; 
    return '\0'; // Error: underflow
}

// --- CONFIGURACIÓN DEL AUTOMATA (Manual para ejemplo) ---
void iniciar_automata() {
    // Limpiar tabla
    for(int i=0; i<MAX_ESTADOS; i++) {
        tipos_finales[i] = 0;
        for(int j=0; j<128; j++) tabla[i][j] = ERROR_STATE;
    }
    // Estado 0 -> 'i' -> 1
    tabla[0]['i'] = 1; 
    // Estado 1 -> 'f' -> 2 (Final IF)
    tabla[1]['f'] = 2; tipos_finales[2] = 1; 
    // Estado 1 -> 'n' -> 3 -> 't' -> 4 (Final INT)
    tabla[1]['n'] = 3; tabla[3]['t'] = 4; tipos_finales[4] = 2;
    // Estado 0 -> 'e' -> 5 ... (puedes agregar else aquí)
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Uso: %s <archivo_codigo>\n", argv[0]);
        return 1;
    }

    FILE *archivo = fopen(argv[1], "r");
    // Archivo CSV para que Python lo lea fácil: estado_ant, char, estado_sig, pila_status
    FILE *log = fopen("trace_data.csv", "w"); 
    
    if (!archivo || !log) { printf("Error abriendo archivos.\n"); return 1; }

    // Inicialización
    Stack pda; init_stack(&pda);
    Contadores stats = {0,0,0,0,0};
    iniciar_automata();

    int estado_actual = 0;
    int estado_siguiente = 0;
    char c;
    int pda_error = 0; // Bandera de error de sintaxis

    fprintf(log, "ESTADO_PREV,CHAR,ESTADO_SIG,STACK_SIZE\n"); // Header CSV

    while ((c = fgetc(archivo)) != EOF) {
        // --- 1. ESTADÍSTICA ---
        if (isalpha(c)) stats.letras++;
        else if (isdigit(c)) stats.digitos++;
        else if (c == '\n') stats.saltos_linea++;
        else if (isspace(c)) stats.espacios++;
        else stats.simbolos++;

        // --- 2. PDA (Balanceo de llaves) ---
        if (c == '{') {
            push(&pda, '{');
        } else if (c == '}') {
            if (is_empty(&pda)) {
                pda_error = 1; // Cerró llave sin abrir
            } else {
                pop(&pda);
            }
        }

        // --- 3. DFA (Reconocimiento palabras) ---
        // Si es separador, reseteamos el autómata
        if (!isalpha(c)) {
            estado_siguiente = 0; 
        } else {
            estado_siguiente = tabla[estado_actual][(int)c];
            // Si hay error en transición, volvemos a 0 (asumiendo recuperación simple)
            if (estado_siguiente == ERROR_STATE) estado_siguiente = 0;
        }

        // Guardar Log para Python
        // Formato: 0,i,1,5 (Estado 0, leyó i, pasó a 1, pila tiene 5 elementos)
        fprintf(log, "%d,%c,%d,%d\n", estado_actual, (c=='\n'?'N':c), estado_siguiente, pda.top + 1);

        estado_actual = estado_siguiente;
    }

    // Reporte final en archivo separado para lectura fácil
    FILE *reporte = fopen("reporte_final.txt", "w");
    fprintf(reporte, "--- REPORTE LÉXICO ---\n");
    fprintf(reporte, "Letras: %d\nDigitos: %d\nSimbolos: %d\nLineas: %d\n", 
            stats.letras, stats.digitos, stats.simbolos, stats.saltos_linea);
    
    if (pda_error || !is_empty(&pda)) {
        fprintf(reporte, "SINTAXIS: ERROR - Llaves desbalanceadas.\n");
    } else {
        fprintf(reporte, "SINTAXIS: OK - Llaves balanceadas correctamente.\n");
    }

    fclose(archivo);
    fclose(log);
    fclose(reporte);
    return 0;
}