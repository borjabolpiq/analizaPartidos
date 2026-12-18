#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct Jugador {
    int id;
    std::string nombre;
};

struct Pase {
    int origen;
    int destino;
    int cantidad;
};

unsigned int resolverSemilla(int argc, char* argv[], bool& usadaAleatoria) {
    usadaAleatoria = false;
    if (argc < 2) {
        return 42u; // Semilla fija por defecto para reproducibilidad
    }

    const std::string arg = argv[1];
    if (arg == "random") {
        usadaAleatoria = true;
        std::random_device rd;
        return rd();
    }

    char* fin = nullptr;
    const unsigned long valor = std::strtoul(arg.c_str(), &fin, 10);
    if (fin == arg.c_str() || *fin != '\0') {
        std::cerr << "Aviso: semilla no valida ('" << arg << "'), usando 42.\n";
        return 42u;
    }
    return static_cast<unsigned int>(valor);
}

int main(int argc, char* argv[]) {
    fs::create_directories("data");

    bool usadaAleatoria = false;
    const unsigned int semilla = resolverSemilla(argc, argv, usadaAleatoria);
    std::mt19937 rng(semilla);
    std::uniform_int_distribution<int> delta(-4, 6);

    const std::vector<Jugador> jugadores = {
        {0, "Portero"},
        {1, "Lateral_Izq"},
        {2, "Central_Izq"},
        {3, "Central_Der"},
        {4, "Lateral_Der"},
        {5, "Pivote"},
        {6, "Interior_Izq"},
        {7, "Interior_Der"},
        {8, "Extremo_Izq"},
        {9, "Extremo_Der"},
        {10, "Delantero"},
    };

    std::vector<Pase> pases = {
        {0, 2, 12}, {0, 3, 15},
        {2, 1, 10}, {2, 3, 18}, {2, 5, 14},
        {3, 4, 11}, {3, 5, 16}, {3, 2, 17},
        {1, 6, 9},  {1, 8, 6},  {1, 2, 8},
        {4, 7, 10}, {4, 9, 7},  {4, 3, 9},
        {5, 2, 10}, {5, 3, 12}, {5, 6, 20}, {5, 7, 19},
        {6, 5, 11}, {6, 7, 14}, {6, 8, 12}, {6, 10, 8},
        {7, 5, 12}, {7, 6, 13}, {7, 9, 15}, {7, 10, 9},
        {8, 6, 7},  {8, 10, 6},
        {9, 7, 8},  {9, 10, 7},
        {10, 6, 4}, {10, 7, 5},
    };

    for (auto& p : pases) {
        p.cantidad = std::max(1, p.cantidad + delta(rng));
    }

    const std::string ruta_graph = "data/pases_futbol.graph";
    std::ofstream out_graph(ruta_graph);
    if (!out_graph.is_open()) {
        std::cerr << "Error al crear " << ruta_graph << "\n";
        return 1;
    }

    out_graph << jugadores.size() << " " << pases.size() << "\n";
    for (const auto& j : jugadores) {
        out_graph << j.id << " " << j.nombre << "\n";
    }
    for (const auto& p : pases) {
        out_graph << p.origen << " " << p.destino << " " << p.cantidad << "\n";
    }

    const std::string ruta_dot = "data/grafo.dot";
    std::ofstream out_dot(ruta_dot);
    if (!out_dot.is_open()) {
        std::cerr << "Error al crear " << ruta_dot << "\n";
        return 1;
    }

    out_dot << "digraph RedPases {\n";
    out_dot << "  rankdir=LR;\n";
    out_dot << "  node [shape=circle, style=filled, fillcolor=\"#e8f0fe\"];\n";
    for (const auto& j : jugadores) {
        out_dot << "  n" << j.id << " [label=\"" << j.nombre << "\"];\n";
    }
    for (const auto& p : pases) {
        out_dot << "  n" << p.origen << " -> n" << p.destino
                << " [label=\"" << p.cantidad << "\"];\n";
    }
    out_dot << "}\n";

    std::cout << "Generados " << ruta_graph << " y " << ruta_dot
              << " (semilla: " << semilla
              << (usadaAleatoria ? ", aleatoria" : ", fija") << ")\n";
    return 0;
}



