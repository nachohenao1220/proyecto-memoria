#ifndef ESTRATEGIA_ASIGNACION_H
#define ESTRATEGIA_ASIGNACION_H

#include <vector>
#include <string>
#include "Bloque.h"

// Patron Strategy: cada algoritmo de asignacion implementa esta interfaz.
// Esto permite cambiar de algoritmo en tiempo de ejecucion sin tocar
// el resto del sistema (Principio Abierto/Cerrado - SOLID).
class EstrategiaAsignacion {
public:
    // Devuelve el indice del bloque elegido, o -1 si no hay espacio suficiente.
    virtual int encontrarBloque(std::vector<Bloque>& bloques, int tamanoSolicitado) = 0;
    virtual std::string getNombre() const = 0;
    virtual ~EstrategiaAsignacion() = default;
    size_t ultimoIndice = 0; 
};

// Recorre los bloques en orden y elige el PRIMERO que tenga espacio suficiente.
class FirstFit : public EstrategiaAsignacion {
public:
    int encontrarBloque(std::vector<Bloque>& bloques, int tamanoSolicitado) override;
    std::string getNombre() const override { return "First Fit"; }
};

// Recorre TODOS los bloques libres y elige el mas PEQUENO que alcance.
// Minimiza el desperdicio por asignacion, pero puede generar muchos huecos
// diminutos inutilizables (mas fragmentacion externa en el largo plazo).
class BestFit : public EstrategiaAsignacion {
public:
    int encontrarBloque(std::vector<Bloque>& bloques, int tamanoSolicitado) override;
    std::string getNombre() const override { return "Best Fit"; }
};

// Recorre TODOS los bloques libres y elige el mas GRANDE.
// La idea es dejar, tras partirlo, un residuo grande y util en vez de
// fragmentos pequenos inservibles.
class WorstFit : public EstrategiaAsignacion {
public:
    int encontrarBloque(std::vector<Bloque>& bloques, int tamanoSolicitado) override;
    std::string getNombre() const override { return "Worst Fit"; }
};

// Recorre los bloques en orden y elige el PRIMERO que tenga espacio suficiente.
// Empieza desde el indice donde se realizo la ultima busqueda.
class NextFit : public EstrategiaAsignacion {
public:
    int encontrarBloque(std::vector<Bloque>& bloques, int tamanoSolicitado) override;
    std::string getNombre() const override { return "Next Fit"; }
};

#endif
