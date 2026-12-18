# Análisis de redes de pases en fútbol con grafos (C++17)

Proyecto de **Algoritmos y Estructuras de Datos I (AED1)** que modela una red de pases de un equipo de fútbol como un **grafo dirigido y ponderado** mediante listas de adyacencia en C++17. Incluye un generador reproducible con variación aleatoria opcional y un analizador interactivo por consola.

## Pasos a seguir

1. Abrir una terminal y entrar en el proyecto: Abre la terminal en tu equipo y muévete a la carpeta raíz del repositorio (donde están el Makefile y la carpeta src/): 
`cd /ruta/a/tu/proyecto`

2. Compilar los programas: Escribe make y pulsa Enter para compilar generar_datos y rutas_futbol con g++ en C++:
 `make`

3. Generar los datos del grafo: Escribe make datos para ejecutar el generador con la semilla fija 42 y crear data/pases_futbol.graph y data/grafo.dot:
 `make datos`

Si prefieres que los conteos de pases cambien en cada ejecución o usar otra semilla repetible:
 `./generar_datos random`   # Semilla aleatoria
 `./generar_datos 2026`     # Semilla fija repetible


4. Iniciar el analizador en modo interactivo: Ejecuta ./rutas_futbol data/pases_futbol.graph para abrir el menú en consola, listar jugadores y probar cada algoritmo por separado:
 `./rutas_futbol data/pases_futbol.graph`

5. Limpiar binarios compilados: Cuando termines de probar, ejecuta make clean para borrar los ejecutables generados:
 `make clean`

## Qué hace el proyecto

- **Generación de datos (`src/generar_datos.cpp`):** Crea `data/pases_futbol.graph` (consumido por el analizador) y `data/grafo.dot` (formato Graphviz para visualizar la red). Permite usar una semilla fija por defecto (`42`), una semilla numérica repetible o una semilla aleatoria.
- **Análisis en C++ (`src/main.cpp`):**
  - **BFS:** Calcula la cadena mínima de pases (menor número de saltos) entre dos jugadores.
  - **Dijkstra:** Busca la ruta de mayor frecuencia de pases usando el coste inverso (`1.0 / pases`).
  - **DFS:** Detecta si existen ciclos en el grafo dirigido.
  - **Kosaraju:** Obtiene las componentes fuertemente conexas (núcleos de jugadores mutuamente alcanzables).
  - **Tarjan:** Identifica los puntos de articulación sobre la versión no dirigida de las conexiones (jugadores estructuralmente críticos).

## Estructura del repositorio

```text
.
├── .gitignore
├── Makefile
├── README.md
├── data/
│   ├── pases_futbol.graph   # Generado al ejecutar `make datos`
│   └── grafo.dot            # Generado al ejecutar `make datos`
└── src/
    ├── generar_datos.cpp
    └── main.cpp
