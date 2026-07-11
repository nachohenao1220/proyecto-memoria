#ifndef BLOQUE_H
#define BLOQUE_H

#include <string>

// Un Bloque es un segmento contiguo de memoria. Puede estar libre u ocupado.
// tamanoUsado permite calcular la fragmentacion interna: si el bloque mide 100
// y el proceso solo usa 80, quedan 20 de espacio "atrapado" dentro del bloque.
class Bloque {
private:
    int inicio;
    int tamano;
    int tamanoUsado;
    bool libre;
    std::string idProceso;

public:
    Bloque(int inicio, int tamano);

    bool esLibre() const;
    int getInicio() const;
    int getTamano() const;
    int getTamanoUsado() const;
    std::string getIdProceso() const;

    void ocupar(const std::string& idProceso, int tamanoSolicitado);
    void liberar();

    int getFragmentacionInterna() const;
};

#endif
