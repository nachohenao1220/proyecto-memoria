#include "GestorMemoriaAsignacion.h"
#include <iostream>
#include <algorithm>

// Constructor de la clase. Inicializa el objeto de tipo memoria con el tamaño indicado
// y configura la estrategia algorítmica inicial mediante el uso de punteros únicos.
GestorMemoriaAsignacion::GestorMemoriaAsignacion(int tamanoMemoria, std::unique_ptr<EstrategiaAsignacion> estrategiaInicial)
    : memoria(tamanoMemoria), estrategia(std::move(estrategiaInicial)) {}

// Cambia de forma dinámica el algoritmo de asignación en tiempo de ejecución
// e informa al usuario sobre la nueva estrategia activa.
void GestorMemoriaAsignacion::setEstrategia(std::unique_ptr<EstrategiaAsignacion> nuevaEstrategia) {
    estrategia = std::move(nuevaEstrategia);
    std::cout << "[INFO] Estrategia cambiada a: " << estrategia->getNombre() << "\n";
}

// Retorna el nombre de la estrategia de asignación que se está utilizando actualmente.
std::string GestorMemoriaAsignacion::getNombreEstrategia() const {
    return estrategia->getNombre();
}

// Intenta ubicar un proceso en la memoria. Utiliza la estrategia activa para buscar un bloque,
// y si lo encuentra, divide el espacio para registrar el proceso y lo añade a la lista de activos.
bool GestorMemoriaAsignacion::asignarProceso(const Proceso& p) {
    int indice = estrategia->encontrarBloque(memoria.getBloques(), p.getTamano());
    if (indice == -1) {
        std::cout << "[ERROR] No hay espacio suficiente para " << p.getId()
                  << " (" << p.getTamano() << ") usando " << estrategia->getNombre() << "\n";
        return false;
    }
    memoria.dividirBloque(indice, p.getTamano(), p.getId());
    procesosActivos.push_back(p);
    std::cout << "[OK] Proceso " << p.getId() << " asignado con " << estrategia->getNombre() << "\n";
    return true;
}

// Busca y libera un proceso por su id. Si el bloque es liberado con éxito,
// también remueve al proceso de la lista interna de procesos activos.
bool GestorMemoriaAsignacion::liberarProceso(const std::string& idProceso) {
    bool liberado = memoria.liberarBloquePorProceso(idProceso);
    if (liberado) {
        procesosActivos.erase(
            std::remove_if(procesosActivos.begin(), procesosActivos.end(),
                [&](const Proceso& p) { return p.getId() == idProceso; }),
            procesosActivos.end());
        std::cout << "[OK] Proceso " << idProceso << " liberado.\n";
    } else {
        std::cout << "[ERROR] Proceso " << idProceso << " no encontrado.\n";
    }
    return liberado;
}

// Muestra en la consola el nombre de la estrategia activa y delega a la clase memoria
// la impresión detallada de la fragmentación y el estado de cada uno de sus bloques.
void GestorMemoriaAsignacion::mostrarReporte() const {
    std::cout << "\nEstrategia activa: " << estrategia->getNombre() << "\n";
    memoria.mostrarEstado();
}

// Invoca el procedimiento de compactación directamente sobre el objeto memoria
// para unificar el espacio libre disperso.
void GestorMemoriaAsignacion::compactarMemoria() {
    memoria.compactarMemoria();
}
