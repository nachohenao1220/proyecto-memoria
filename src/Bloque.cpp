#include "Bloque.h"

// Constructor de la clase. Inicializa el bloque como libre, 
// define su direccion de inicio, su tamano total y limpia los datos del proceso.
Bloque::Bloque(int inicio, int tamano)
    : inicio(inicio), tamano(tamano), tamanoUsado(0), libre(true), idProceso("") {}

// Indica si el bloque esta disponible para ser asignado.
bool Bloque::esLibre() const { return libre; }

// Devuelve la posicion o direccion inicial del bloque en memoria.
int Bloque::getInicio() const { return inicio; }

// Retorna la capacidad o tamaño total del bloque.
int Bloque::getTamano() const { return tamano; }

// Devuelve el espacio que el proceso esta utilizando realmente.
int Bloque::getTamanoUsado() const { return tamanoUsado; }

// Retorna el identificador del proceso alojado en este bloque.
std::string Bloque::getIdProceso() const { return idProceso; }

// Cambia el estado del bloque a ocupado, asignando el ID del proceso 
// y registrando el tamano que requiere.
void Bloque::ocupar(const std::string& id, int tamanoSolicitado) {
    idProceso = id;
    tamanoUsado = tamanoSolicitado;
    libre = false;
}

// Restablece el bloque, borrando el proceso y marcandolo como libre nuevamente.
void Bloque::liberar() {
    idProceso = "";
    tamanoUsado = 0;
    libre = true;
}

// Calcula la fragmentacion interna restando el tamaño usado al tamaño total.
// Si el bloque esta libre, el resultado es cero.
int Bloque::getFragmentacionInterna() const {
    if (libre) return 0;
    return tamano - tamanoUsado;
}
