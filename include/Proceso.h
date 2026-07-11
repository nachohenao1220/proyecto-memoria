#ifndef PROCESO_H
#define PROCESO_H

#include <string>

// Representa una solicitud de memoria hecha por un "proceso" simulado.
// Es deliberadamente simple: solo guarda identificador y tamano solicitado.
// Se puede extender facilmente (prioridad, tiempo de llegada, etc.)
class Proceso {
private:
    std::string id;
    int tamano;

public:
    Proceso(std::string id, int tamano);

    std::string getId() const;
    int getTamano() const;
};

#endif
