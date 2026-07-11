#include "EstrategiaAsignacion.h"

// Busca secuencialmente y selecciona el primer bloque libre que tenga 
// el tamaño suficiente para el proceso.
int FirstFit::encontrarBloque(std::vector<Bloque>& bloques, int tamanoSolicitado) {
    for (size_t i = 0; i < bloques.size(); i++) {
        if (bloques[i].esLibre() && bloques[i].getTamano() >= tamanoSolicitado) {
            ultimoIndice = i;
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Recorre todos los bloques para seleccionar el espacio libre más pequeño 
// posible que pueda contener al proceso, minimizando el desperdicio.
int BestFit::encontrarBloque(std::vector<Bloque>& bloques, int tamanoSolicitado) {
    int mejorIndice = -1;
    int mejorTamano = -1;

    for (size_t i = 0; i < bloques.size(); i++) {
        if (bloques[i].esLibre() && bloques[i].getTamano() >= tamanoSolicitado) {
            if (mejorIndice == -1 || bloques[i].getTamano() < mejorTamano) {
                mejorIndice = static_cast<int>(i);
                ultimoIndice = i;
                mejorTamano = bloques[i].getTamano();
            }
        }
    }
    return mejorIndice;
}

// --- IMPLEMENTACIÓN DE WORST FIT ---
// Examina todos los bloques libres y escoge el que tenga el tamaño más grande 
// con el fin de dejar un residuo de espacio que sea útil para otros procesos.
int WorstFit::encontrarBloque(std::vector<Bloque>& bloques, int tamanoSolicitado) {
    int peorIndice = -1;
    int peorTamano = -1;

    for (size_t i = 0; i < bloques.size(); i++) {
        if (bloques[i].esLibre() && bloques[i].getTamano() >= tamanoSolicitado) {
            if (bloques[i].getTamano() > peorTamano) {
                peorIndice = static_cast<int>(i);
                ultimoIndice = i;
                peorTamano = bloques[i].getTamano();
            }
        }
    }
    return peorIndice;
}

// Variante de First Fit que inicia la exploración a partir de la posición 
// donde finalizó la última búsqueda exitosa, recorriendo el vector circularmente.
int NextFit::encontrarBloque(std::vector<Bloque>& bloques, int tamanoSolicitado) {
    if (bloques.empty()) return -1;

    // Si por alguna razón el índice quedó fuera de rango (ej. se modificó el vector), lo reiniciamos
    if (ultimoIndice >= bloques.size()) {
        ultimoIndice = 0;
    }

    size_t n = bloques.size();
    
    // Recorremos el vector empezando desde ultimoIndice
    for (size_t i = 0; i < n; i++) {
        // Calculamos el índice circular actual usando el residuo (%)
        size_t indiceActual = (ultimoIndice + i) % n;

        if (bloques[indiceActual].esLibre() && bloques[indiceActual].getTamano() >= tamanoSolicitado) {
            // Guardamos dónde encontramos el bloque para la siguiente búsqueda
            ultimoIndice = indiceActual; 
            return static_cast<int>(indiceActual);
        }
    }

    // Si no encontró ningún bloque en toda la vuelta, mantenemos o reiniciamos el índice y retornamos -1
    return -1;
}
