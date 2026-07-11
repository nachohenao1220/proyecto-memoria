#ifndef MEMORIA_H
#define MEMORIA_H

#include <vector>
#include <string>
#include "Bloque.h"

// Representa el espacio total de memoria como una lista de bloques.
// Usamos particiones dinamicas: al asignar un proceso, si el bloque es mas
// grande que lo solicitado, se PARTE en dos (uno ocupado, uno libre).
// Esto reduce la fragmentacion interna pero genera fragmentacion externa
// (muchos huecos pequenos dispersos).
class Memoria {
private:
    int tamanoTotal;
    std::vector<Bloque> bloques;

public:
    explicit Memoria(int tamanoTotal);

    std::vector<Bloque>& getBloques();
    int getTamanoTotal() const;

    // Divide el bloque en indice: una parte ocupada (tamanoUsado) y,
    // si sobra espacio, una parte libre.
    void dividirBloque(int indice, int tamanoUsado, const std::string& idProceso);

    bool liberarBloquePorProceso(const std::string& idProceso);

    // Fusiona bloques libres adyacentes (coalescing) para reducir
    // la fragmentacion externa artificial.
    void fusionarBloquesLibres();

    int calcularFragmentacionInterna() const;

    // Definicion: espacio libre que queda "desperdiciado" por estar
    // disperso en huecos mas pequenos que el mayor hueco libre disponible.
    int calcularFragmentacionExterna() const;

    void mostrarEstado() const;
    void compactarMemoria();
};

#endif
