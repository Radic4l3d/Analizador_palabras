import subprocess
import time
import os
import networkx as nx
import matplotlib.pyplot as plt
import pandas as pd

# --- CONFIGURACIÓN ---
C_EXECUTABLE = "lexer_engine.exe" if os.name == 'nt' else "./lexer_engine"
SOURCE_FILE = "codigo_entrada.c"  # El archivo que vamos a analizar

def crear_grafo_dfa():
    """Crea la estructura visual del DFA (mismos nodos que en C)"""
    G = nx.DiGraph()
    # Definir nodos y posiciones (simulado para visualización)
    # 0: Inicio, 1: i, 2: if, 3: in, 4: int
    G.add_edges_from([
        (0, 1), (1, 2), (1, 3), (3, 4), (0, 5) # Añadir resto de aristas
    ])
    
    # Etiquetas de aristas
    edge_labels = {
        (0, 1): 'i', (1, 2): 'f', (1, 3): 'n', (3, 4): 't', (0, 5): 'e'
    }
    
    # Posiciones fijas para que no se muevan en la animación
    pos = {
        0: (0, 0), 
        1: (1, 1), 2: (2, 2), 
        3: (2, 0), 4: (3, 0),
        5: (1, -1)
    }
    return G, pos, edge_labels

def ejecutar_c():
    """Compila y ejecuta el programa en C"""
    print("1. Compilando C...")
    subprocess.run(["gcc", "lexer_engine.c", "-o", "lexer_engine"])
    
    print(f"2. Analizando {SOURCE_FILE}...")
    # Crear archivo de prueba si no existe
    if not os.path.exists(SOURCE_FILE):
        with open(SOURCE_FILE, "w") as f:
            f.write("if { int }")
            
    subprocess.run([C_EXECUTABLE, SOURCE_FILE])
    print("3. Análisis completado. Iniciando visualización...")

def animar_proceso():
    # Leer datos generados por C
    try:
        df = pd.read_csv("trace_data.csv")
    except FileNotFoundError:
        print("Error: No se encontró trace_data.csv")
        return

    # Configurar Matplotlib
    G, pos, edge_labels = crear_grafo_dfa()
    plt.ion() # Modo interactivo
    fig, ax = plt.subplots(figsize=(10, 6))
    
    for index, row in df.iterrows():
        estado_act = row['ESTADO_PREV']
        estado_sig = row['ESTADO_SIG']
        char_leido = row['CHAR']
        stack_size = row['STACK_SIZE']
        
        ax.clear()
        
        # Título con info del PDA y Char
        ax.set_title(f"Leyendo: '{char_leido}' | Pila (PDA): {stack_size} items", fontsize=14)
        
        # Colores: Nodo actual Rojo, Resto Azul
        node_colors = ['red' if n == estado_act else 'lightblue' for n in G.nodes()]
        
        # Dibujar Grafo
        nx.draw(G, pos, ax=ax, with_labels=True, node_color=node_colors, node_size=800, arrowsize=20)
        nx.draw_networkx_edge_labels(G, pos, edge_labels=edge_labels, font_color='red')
        
        # Pausa para animación
        plt.draw()
        plt.pause(0.5) # Ajustar velocidad (0.5 segundos por caracter)

    plt.ioff()
    plt.show()

if __name__ == "__main__":
    ejecutar_c()
    animar_proceso()
    
    # Mostrar reporte final
    print("\n--- CONTENIDO DEL REPORTE FINAL ---")
    with open("reporte_final.txt", "r") as f:
        print(f.read())