#include "Memoria.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

// Constructor de la clase. Configura el tamaño total de la memoria e inserta
// un único bloque inicial libre que abarca la totalidad del espacio disponible.
Memoria::Memoria(int tamanoTotal) : tamanoTotal(tamanoTotal) {
    bloques.push_back(Bloque(0, tamanoTotal));
}

// Retorna una referencia al vector que almacena todos los bloques de la memoria.
std::vector<Bloque>& Memoria::getBloques() { return bloques; }

// Devuelve la capacidad total configurada para la memoria.
int Memoria::getTamanoTotal() const { return tamanoTotal; }

// Divide un bloque libre si el tamaño requerido por el proceso es menor al del bloque original.
// Crea una partición ocupada al inicio y añade un bloque libre restante a continuación.
void Memoria::dividirBloque(int indice, int tamanoUsado, const std::string& idProceso) {
    Bloque& b = bloques[indice];
    int inicio = b.getInicio();
    int tamanoOriginal = b.getTamano();

    if (tamanoUsado < tamanoOriginal) {
        Bloque ocupado(inicio, tamanoUsado);
        ocupado.ocupar(idProceso, tamanoUsado);

        Bloque libreRestante(inicio + tamanoUsado, tamanoOriginal - tamanoUsado);

        bloques[indice] = ocupado;
        bloques.insert(bloques.begin() + indice + 1, libreRestante);
    } else {
        b.ocupar(idProceso, tamanoUsado);
    }
}

// Busca un bloque asignado a un proceso específico a través de su identificador.
// Si lo encuentra, lo libera y ejecuta la fusión de bloques libres contiguos.
bool Memoria::liberarBloquePorProceso(const std::string& idProceso) {
    for (auto& b : bloques) {
        if (!b.esLibre() && b.getIdProceso() == idProceso) {
            b.liberar();
            fusionarBloquesLibres();
            return true;
        }
    }
    return false;
}

// Recorre el vector de bloques y combina de forma consecutiva aquellos bloques libres
// que se encuentren juntos, con el fin de evitar la fragmentación física.
void Memoria::fusionarBloquesLibres() {
    for (size_t i = 0; i + 1 < bloques.size(); ) {
        if (bloques[i].esLibre() && bloques[i + 1].esLibre()) {
            Bloque fusionado(bloques[i].getInicio(), bloques[i].getTamano() + bloques[i + 1].getTamano());
            bloques[i] = fusionado;
            bloques.erase(bloques.begin() + i + 1);
        } else {
            ++i;
        }
    }
}

// Acumula y devuelve el total de la fragmentación interna sumando el espacio 
// desperdiciado dentro de cada bloque ocupado.
int Memoria::calcularFragmentacionInterna() const {
    int total = 0;
    for (const auto& b : bloques) total += b.getFragmentacionInterna();
    return total;
}

// Calcula la fragmentación externa restando el tamaño del bloque libre más grande
// al espacio total libre acumulado en el sistema.
int Memoria::calcularFragmentacionExterna() const {
    int mayorLibre = 0;
    int totalLibre = 0;
    for (const auto& b : bloques) {
        if (b.esLibre()) {
            totalLibre += b.getTamano();
            mayorLibre = std::max(mayorLibre, b.getTamano());
        }
    }
    return totalLibre - mayorLibre;
}

// Imprime de manera estructurada y con formato el estado actual de la memoria, 
// mostrando direcciones, procesos asignados y métricas de fragmentación.
void Memoria::mostrarEstado() const {
    std::cout << "\n--- Estado de la Memoria (Total: " << tamanoTotal << ") ---\n";
    for (const auto& b : bloques) {
        std::cout << "[" << std::setw(6) << b.getInicio() << " - "
                  << std::setw(6) << (b.getInicio() + b.getTamano() - 1) << "] "
                  << "Tam: " << std::setw(6) << b.getTamano() << "  ";
        if (b.esLibre()) {
            std::cout << "LIBRE";
        } else {
            std::cout << "OCUPADO por " << b.getIdProceso()
                      << " (usado: " << b.getTamanoUsado()
                      << ", frag.interna: " << b.getFragmentacionInterna() << ")";
        }
        std::cout << "\n";
    }
    std::cout << "Fragmentacion interna total: " << calcularFragmentacionInterna() << "\n";
    std::cout << "Fragmentacion externa total: " << calcularFragmentacionExterna() << "\n";
}

// Realiza la compactación física de la memoria. Desplaza todos los bloques ocupados
// de manera contigua hacia el inicio del espacio y agrupa el espacio libre en un solo bloque al final.
void Memoria::compactarMemoria() {
    std::vector<Bloque> bloquesOcupados;
    int espacioLibreTotal = 0;
    int direccionActual = 0;

    // Separamos los bloques usando el vector real de tu clase: 'bloques'
    for (const auto& b : bloques) {
        if (!b.esLibre()) {
            bloquesOcupados.push_back(b);
        } else {
            espacioLibreTotal += b.getTamano();
        }
    }

    // Si no hay huecos libres mezclados, no tiene sentido compactar
    if (espacioLibreTotal == 0) {
        std::cout << "[AVISO] No hay espacio libre disperso para compactar.\n";
        return;
    }

    // Limpiamos el vector principal para reordenarlo desde la posición 0
    bloques.clear();

    // Insertamos todos los ocupados de manera contigua al inicio de la memoria
    for (const auto& b : bloquesOcupados) {
        // Creamos el bloque con la nueva dirección de inicio recalculada
        Bloque bloqueMovido(direccionActual, b.getTamano());
        
        // Mantenemos intacto el proceso asignado y su tamaño usado original
        bloqueMovido.ocupar(b.getIdProceso(), b.getTamanoUsado());
        
        bloques.push_back(bloqueMovido);
        
        // Desplazamos la dirección actual sumando el tamaño de este bloque
        direccionActual += b.getTamano();
    }

    // Al final, creamos un único bloque libre gigante con todo el espacio recolectado
    if (espacioLibreTotal > 0) {
        Bloque bloqueLibreGigante(direccionActual, espacioLibreTotal);
        bloques.push_back(bloqueLibreGigante);
    }

    std::cout << "[OK] Compactacion finalizada con exito. Espacio unificado al final.\n";
}