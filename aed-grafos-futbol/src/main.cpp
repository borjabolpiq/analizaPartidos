#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <stack>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

struct Arista {
    int destino;
    int pases;      // Frecuencia real de pases
    double peso;    // Coste para Dijkstra: 1.0 / pases
};

class Grafo {
private:
    int n;
    std::vector<std::string> nombres;
    std::vector<std::vector<Arista>> adj;
    std::vector<std::vector<Arista>> adj_inv;
    std::vector<std::vector<int>> adj_no_dir;

    bool dfsCiclosAux(int u, std::vector<int>& estado) const {
        estado[u] = 1;
        for (const auto& a : adj[u]) {
            if (estado[a.destino] == 1) return true;
            if (estado[a.destino] == 0 && dfsCiclosAux(a.destino, estado)) return true;
        }
        estado[u] = 2;
        return false;
    }

    void dfsOrden(int u, std::vector<bool>& vis, std::stack<int>& st) const {
        vis[u] = true;
        for (const auto& a : adj[u]) {
            if (!vis[a.destino]) dfsOrden(a.destino, vis, st);
        }
        st.push(u);
    }

    void dfsTranspuesto(int u, std::vector<bool>& vis, std::vector<int>& comp) const {
        vis[u] = true;
        comp.push_back(u);
        for (const auto& a : adj_inv[u]) {
            if (!vis[a.destino]) dfsTranspuesto(a.destino, vis, comp);
        }
    }

    void tarjanArticulacionAux(int u, int padre, int& tiempo,
                               std::vector<int>& disc, std::vector<int>& low,
                               std::vector<bool>& esArticulacion) const {
        disc[u] = low[u] = ++tiempo;
        int hijos = 0;

        for (int v : adj_no_dir[u]) {
            if (disc[v] == -1) {
                ++hijos;
                tarjanArticulacionAux(v, u, tiempo, disc, low, esArticulacion);
                low[u] = std::min(low[u], low[v]);
                if (padre != -1 && low[v] >= disc[u]) {
                    esArticulacion[u] = true;
                }
            } else if (v != padre) {
                low[u] = std::min(low[u], disc[v]);
            }
        }
        if (padre == -1 && hijos > 1) {
            esArticulacion[u] = true;
        }
    }

public:
    explicit Grafo(int num_nodos)
        : n(num_nodos),
          nombres(num_nodos),
          adj(num_nodos),
          adj_inv(num_nodos),
          adj_no_dir(num_nodos) {}

    void setNombre(int id, const std::string& nombre) {
        if (id >= 0 && id < n) nombres[id] = nombre;
    }

    int size() const { return n; }

    void agregarArista(int u, int v, int pases) {
        if (u < 0 || u >= n || v < 0 || v >= n || pases <= 0) return;
        const double peso = 1.0 / static_cast<double>(pases);
        adj[u].push_back({v, pases, peso});
        adj_inv[v].push_back({u, pases, peso});

        if (std::find(adj_no_dir[u].begin(), adj_no_dir[u].end(), v) == adj_no_dir[u].end()) {
            adj_no_dir[u].push_back(v);
        }
        if (std::find(adj_no_dir[v].begin(), adj_no_dir[v].end(), u) == adj_no_dir[v].end()) {
            adj_no_dir[v].push_back(u);
        }
    }

    int buscarId(const std::string& nombre) const {
        for (int i = 0; i < n; ++i) {
            if (nombres[i] == nombre) return i;
        }
        return -1;
    }

    void listarJugadores() const {
        std::cout << "\nJugadores en el grafo:\n";
        for (int i = 0; i < n; ++i) {
            std::cout << "  [" << i << "] " << nombres[i]
                      << " (salidas: " << adj[i].size() << ")\n";
        }
    }

    void bfsCaminoMinimo(int origen, int destino) const {
        std::vector<int> dist(n, -1);
        std::vector<int> padre(n, -1);
        std::queue<int> q;

        dist[origen] = 0;
        q.push(origen);

        while (!q.empty()) {
            const int u = q.front();
            q.pop();
            if (u == destino) break;
            for (const auto& a : adj[u]) {
                if (dist[a.destino] == -1) {
                    dist[a.destino] = dist[u] + 1;
                    padre[a.destino] = u;
                    q.push(a.destino);
                }
            }
        }

        std::cout << "\n--- [BFS] Menor numero de pases ---\n";
        if (dist[destino] == -1) {
            std::cout << "No existe secuencia de pases.\n";
            return;
        }
        std::vector<int> camino;
        for (int v = destino; v != -1; v = padre[v]) camino.push_back(v);
        std::reverse(camino.begin(), camino.end());

        std::cout << "Saltos minimos: " << dist[destino] << "\nRuta: ";
        for (std::size_t i = 0; i < camino.size(); ++i) {
            std::cout << nombres[camino[i]] << (i + 1 < camino.size() ? " -> " : "\n");
        }
    }

    void detectarCiclos() const {
        std::vector<int> estado(n, 0);
        bool hayCiclo = false;
        for (int i = 0; i < n; ++i) {
            if (estado[i] == 0 && dfsCiclosAux(i, estado)) {
                hayCiclo = true;
                break;
            }
        }
        std::cout << "\n--- [DFS] Deteccion de ciclos ---\n";
        std::cout << (hayCiclo ? "SI existen ciclos.\n" : "NO existen ciclos.\n");
    }

    void dijkstra(int origen, int destino) const {
        constexpr double INF = std::numeric_limits<double>::infinity();
        std::vector<double> dist(n, INF);
        std::vector<int> padre(n, -1);
        using P = std::pair<double, int>;
        std::priority_queue<P, std::vector<P>, std::greater<P>> pq;

        dist[origen] = 0.0;
        pq.push({0.0, origen});

        while (!pq.empty()) {
            const auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;
            if (u == destino) break;

            for (const auto& a : adj[u]) {
                if (dist[u] + a.peso < dist[a.destino]) {
                    dist[a.destino] = dist[u] + a.peso;
                    padre[a.destino] = u;
                    pq.push({dist[a.destino], a.destino});
                }
            }
        }

        std::cout << "\n--- [Dijkstra] Ruta de mayor frecuencia (coste = 1/pases) ---\n";
        if (dist[destino] == INF) {
            std::cout << "No hay ruta disponible.\n";
            return;
        }
        std::vector<int> camino;
        for (int v = destino; v != -1; v = padre[v]) camino.push_back(v);
        std::reverse(camino.begin(), camino.end());

        std::cout << std::fixed << std::setprecision(4);
        std::cout << "Coste total: " << dist[destino] << "\nRuta: ";
        for (std::size_t i = 0; i < camino.size(); ++i) {
            std::cout << nombres[camino[i]] << (i + 1 < camino.size() ? " -> " : "\n");
        }
    }

    void componentesFuertementeConexas() const {
        std::vector<bool> vis(n, false);
        std::stack<int> st;
        for (int i = 0; i < n; ++i) {
            if (!vis[i]) dfsOrden(i, vis, st);
        }

        std::fill(vis.begin(), vis.end(), false);
        int numComp = 0;
        std::cout << "\n--- [Kosaraju] Componentes Fuertemente Conexas ---\n";
        while (!st.empty()) {
            const int u = st.top();
            st.pop();
            if (!vis[u]) {
                std::vector<int> comp;
                dfsTranspuesto(u, vis, comp);
                ++numComp;
                std::cout << "Componente " << numComp << ": ";
                for (std::size_t i = 0; i < comp.size(); ++i) {
                    std::cout << nombres[comp[i]] << (i + 1 < comp.size() ? ", " : "\n");
                }
            }
        }
    }

    void puntosDeArticulacion() const {
        std::vector<int> disc(n, -1), low(n, -1);
        std::vector<bool> esArticulacion(n, false);
        int tiempo = 0;

        for (int i = 0; i < n; ++i) {
            if (disc[i] == -1) {
                tarjanArticulacionAux(i, -1, tiempo, disc, low, esArticulacion);
            }
        }

        std::cout << "\n--- [Tarjan] Puntos de articulacion ---\n";
        bool alguno = false;
        for (int i = 0; i < n; ++i) {
            if (esArticulacion[i]) {
                std::cout << "- " << nombres[i] << "\n";
                alguno = true;
            }
        }
        if (!alguno) std::cout << "No hay puntos de articulacion.\n";
    }
};

Grafo cargarGrafo(const std::string& ruta) {
    std::ifstream in(ruta);
    if (!in.is_open()) {
        throw std::runtime_error("No se pudo abrir el fichero: " + ruta);
    }
    int n = 0, m = 0;
    if (!(in >> n >> m) || n <= 0 || m < 0) {
        throw std::runtime_error("Cabecera invalida en: " + ruta);
    }
    Grafo g(n);
    std::string linea;
    std::getline(in, linea);

    for (int i = 0; i < n; ++i) {
        int id = -1;
        std::string nombre;
        if (!(in >> id) || !std::getline(in >> std::ws, nombre)) {
            throw std::runtime_error("Error leyendo jugador en: " + ruta);
        }
        g.setNombre(id, nombre);
    }
    for (int i = 0; i < m; ++i) {
        int u = -1, v = -1, pases = 0;
        if (!(in >> u >> v >> pases)) {
            throw std::runtime_error("Error leyendo arista en: " + ruta);
        }
        g.agregarArista(u, v, pases);
    }
    return g;
}

bool pedirPar(const Grafo& g, int& orig, int& dest) {
    std::string origStr, destStr;
    std::cout << "Origen: ";
    if (!(std::cin >> origStr)) return false;
    std::cout << "Destino: ";
    if (!(std::cin >> destStr)) return false;

    orig = g.buscarId(origStr);
    dest = g.buscarId(destStr);
    if (orig == -1 || dest == -1) {
        std::cout << "Jugador no encontrado. Usa la opcion 1 para ver los nombres.\n";
        return false;
    }
    return true;
}

void ejecutarMenu(const Grafo& g) {
    int opcion = -1;
    while (true) {
        std::cout << "\n================ MENU AED1 GRAFOS ================\n"
                  << "1. Listar jugadores\n"
                  << "2. BFS (menor numero de pases entre dos jugadores)\n"
                  << "3. Dijkstra (ruta de mayor frecuencia de pases)\n"
                  << "4. DFS (detectar ciclos)\n"
                  << "5. Kosaraju (componentes fuertemente conexas)\n"
                  << "6. Tarjan (puntos de articulacion)\n"
                  << "7. Ejecutar todos para un par (origen, destino)\n"
                  << "0. Salir\n"
                  << "Opcion: ";

        if (!(std::cin >> opcion)) break;
        if (opcion == 0) break;

        int orig = -1, dest = -1;
        switch (opcion) {
            case 1: g.listarJugadores(); break;
            case 2: if (pedirPar(g, orig, dest)) g.bfsCaminoMinimo(orig, dest); break;
            case 3: if (pedirPar(g, orig, dest)) g.dijkstra(orig, dest); break;
            case 4: g.detectarCiclos(); break;
            case 5: g.componentesFuertementeConexas(); break;
            case 6: g.puntosDeArticulacion(); break;
            case 7:
                if (pedirPar(g, orig, dest)) {
                    g.bfsCaminoMinimo(orig, dest);
                    g.dijkstra(orig, dest);
                    g.detectarCiclos();
                    g.componentesFuertementeConexas();
                    g.puntosDeArticulacion();
                }
                break;
            default:
                std::cout << "Opcion no valida.\n";
                break;
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Uso:\n"
                  << "  " << argv[0] << " <fichero.graph>                 (modo interactivo)\n"
                  << "  " << argv[0] << " <fichero.graph> <Origen> <Destino> (modo directo)\n";
        return 1;
    }

    try {
        const Grafo g = cargarGrafo(argv[1]);
        if (argc >= 4) {
            const int orig = g.buscarId(argv[2]);
            const int dest = g.buscarId(argv[3]);
            if (orig == -1 || dest == -1) {
                std::cerr << "Error: Alguno de los jugadores no existe en el grafo.\n";
                return 1;
            }
            g.bfsCaminoMinimo(orig, dest);
            g.dijkstra(orig, dest);
            g.detectarCiclos();
            g.componentesFuertementeConexas();
            g.puntosDeArticulacion();
        } else {
            ejecutarMenu(g);
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}

