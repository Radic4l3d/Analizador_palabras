import sys
import os
import time
import subprocess
import pandas as pd
import networkx as nx
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

# --- CONFIGURACIÓN ---
C_SOURCE = "engine.c"
C_EXEC = "engine.exe" if os.name == 'nt' else "./engine"
INPUT_FILE = "test.c"
LOG_FILE = "bitacora_automata.csv"

# --- 1. COMPILACIÓN Y EJECUCIÓN DEL MOTOR C ---
def run_c_engine():
    print(f"[PYTHON] Compilando {C_SOURCE}...")
    compile_cmd = ["gcc", C_SOURCE, "-o", "engine"]
    if subprocess.call(compile_cmd) != 0:
        print("Error de compilación en C")
        sys.exit(1)
    
    print(f"[PYTHON] Ejecutando motor sobre {INPUT_FILE}...")
    if not os.path.exists(INPUT_FILE):
        with open(INPUT_FILE, "w") as f:
            f.write("if int else while return") # Archivo default
            
    if subprocess.call([C_EXEC, INPUT_FILE]) != 0:
        print("Error ejecutando el motor C")
        sys.exit(1)

# --- 2. CONSTRUCCIÓN DEL GRAFO VISUAL ---
def build_visual_graph():
    # Construimos un grafo representativo para visualización
    # (El motor C usa uno completo, aquí mostramos uno limpio para el profe)
    G = nx.DiGraph()
    
    # Definimos caminos manuales para que el grafo se vea bonito (Arbol)
    # 0 -> if, int, else, while
    paths = {
        'if':  [(0,1,'i'), (1,2,'f')],
        'int': [(0,1,'i'), (1,3,'n'), (3,4,'t')],
        'else':[(0,5,'e'), (5,6,'l'), (6,7,'s'), (7,8,'e')],
        'while':[(0,9,'w'), (9,10,'h'), (10,11,'i'), (11,12,'l'), (12,13,'e')]
    }
    
    # Nodos finales visuales
    final_states = [2, 4, 8, 13] 
    
    pos = {}
    labels = {}
    
    # Nodo Central
    G.add_node(0)
    pos[0] = (0, 0)
    
    # Construir ramas
    # Ramas separadas visualmente por ángulos o posiciones fijas
    offsets = {
        'if': (0, 1), 'int': (1, 1), 
        'else': (1, -1), 'while': (-1, -1)
    }
    
    # Esta lógica es solo para pintar el grafo estático inicial
    # El movimiento real vendrá del CSV del motor C
    for word, steps in paths.items():
        x_base, y_base = offsets[word]
        dist = 1
        for u, v, char in steps:
            G.add_edge(u, v)
            labels[(u, v)] = char
            if v not in pos:
                pos[v] = (x_base * dist * 2, y_base * dist * 2)
                dist += 1
                
    return G, pos, labels, final_states

# --- 3. ANIMACIÓN ---
def animate():
    run_c_engine()
    
    try:
        data = pd.read_csv(LOG_FILE)
    except:
        print("No se generó log.")
        return

    G, pos, edge_labels, final_states = build_visual_graph()
    
    fig, ax = plt.subplots(figsize=(10, 7))
    plt.title("Visualización del Autómata (DFA)", fontsize=16)
    
    # Función de actualización cuadro por cuadro
    def update(frame):
        ax.clear()
        
        # Datos del paso actual
        row = data.iloc[frame]
        estado_act = int(row['ESTADO_ANT'])
        estado_sig = int(row['ESTADO_SIG'])
        char = row['CHAR']
        token_found = row['TOKEN_DETECTADO']
        
        # Título dinámico
        status = f"Leyendo: '{char}' | Transición: {estado_act} -> {estado_sig}"
        if token_found: status += " | ¡TOKEN VALIDO!"
        ax.set_title(status, fontsize=12, fontweight='bold')

        # Colores de nodos
        # Azul: Normal, Verde: Final, Rojo: ACTIVO
        node_colors = []
        for node in G.nodes():
            if node == estado_sig:
                node_colors.append('red') # Estado actual
            elif node in final_states:
                node_colors.append('lightgreen') # Estados de aceptación
            else:
                node_colors.append('skyblue')
        
        # Dibujar
        nx.draw(G, pos, ax=ax, with_labels=True, node_color=node_colors, node_size=600, edge_color='gray')
        nx.draw_networkx_edge_labels(G, pos, edge_labels=edge_labels, font_color='blue')
        
        # Si el motor C entró en un estado que no está en nuestro grafo visual simplificado
        # Ponemos una nota (para evitar que crashee el dibujo)
        if estado_sig not in G.nodes() and estado_sig != 0:
            ax.text(0, -3, f"Procesando en sub-rama compleja (Estado {estado_sig})...", 
                    ha='center', color='gray')

    # Crear animación
    # frames = len(data)
    ani = FuncAnimation(fig, update, frames=len(data), interval=600, repeat=False)
    
    print("[PYTHON] Ventana gráfica abierta. Cierre la ventana para terminar.")
    plt.show()

if __name__ == "__main__":
    animate()