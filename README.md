# Buscador de palabras  
---
## Objetivo  
**Programar el autómata que reconozca todas las palabras reservadas del compilador C.**

## Instrucciones

1. Diseñar el NFA y transformarlo a DFA mostrando todo los cálculos en el reporte.
2. Realizar la conversión a DFA mostrando todo el proceso a través de los subconjuntos y tablas.
3. El programa deberá de leer un archivo o código.
4. El autómata deberá identificar cada palabra reservada con el DFA, contarlas e indicar dónde las encontró (posición (x,y) en el archivo). Enumerar, contar y anotar donde están las palabras encontradas.
5. En un archivo imprimir la evaluación del autómata por cada carácter que lea y el cambio de estado, es decir, toda la historia del proceso.
6. Graficar el DFA cuando el programa esté corriendo, utilizando modo gráfico no como imagen.
7. Incluir en el reporte el código fuente en latex.

## El sistema consta de dos módulos:
1.  **Motor (C):** Procesa el archivo, genera la tabla de transición y valida la sintaxis.
2.  **Monitor (Python):** Ejecuta el motor y visualiza el funcionamiento del autómata en tiempo real mediante gráficos animados.

---

## Requisitos Previos

hay que asegurarnos de tener instalado `gcc` (compilador de C) y `python3` en el sistema.

```bash
sudo apt update
sudo apt install build-essential python3-venv
```

## Instalación y Configuración
1. Crear el entorno virtual (solo la primera vez):
```bash
python3 -m venv venv
```
2. Activar el entorno:
```bash
source venv/bin/activate
```
3. Instalar librerías necesarias:
```bash
pip install pandas networkx matplotlib
```

## Ejecución
**Hay que asegurarnos que el entorno esta activado()**
- Ejecutar el script monitor.py
```bash
python monitor.py
```