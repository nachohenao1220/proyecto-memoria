#include "Paginacion.h"
#include <iostream>
#include <iomanip>

// TablaPaginas

// Constructor de la clase TablaPaginas. Configura el número total de páginas
// asignándoles inicialmente un marco inválido (-1) y estableciendo su bandera en falso.
TablaPaginas::TablaPaginas(int numPaginas) {
    entradas.resize(numPaginas, {-1, false});
}

// Asocia una página virtual con un marco de memoria física física específico,
// marcando dicha entrada como válida dentro de la estructura.
bool TablaPaginas::asignarMarco(int pagina, int marco) {
    if (pagina < 0 || pagina >= (int)entradas.size()) return false;
    entradas[pagina].marco = marco;
    entradas[pagina].valida = true;
    return true;
}

// Desvincula una página de su marco correspondiente. Restablece el valor del marco 
// a -1 y actualiza el estado de la entrada a inválido.
bool TablaPaginas::liberarPagina(int pagina) {
    if (pagina < 0 || pagina >= (int)entradas.size()) return false;
    entradas[pagina].marco = -1;
    entradas[pagina].valida = false;
    return true;
}

// Determina si una página específica se encuentra actualmente mapeada y es válida en memoria.
bool TablaPaginas::esValida(int pagina) const {
    if (pagina < 0 || pagina >= (int)entradas.size()) return false;
    return entradas[pagina].valida;
}

// Devuelve el número de marco físico asignado a la página virtual consultada.
int TablaPaginas::getMarco(int pagina) const {
    if (pagina < 0 || pagina >= (int)entradas.size()) return -1;
    return entradas[pagina].marco;
}

// Retorna la cantidad total de páginas que gestiona la tabla.
int TablaPaginas::getNumPaginas() const { return (int)entradas.size(); }

// Muestra en la consola de manera tabular las entradas, indicando el índice de página,
// si es válida para su uso y el marco físico que tiene asignado.
void TablaPaginas::mostrarTabla() const {
    std::cout << "\n--- Tabla de Paginas ---\n";
    std::cout << std::setw(10) << "Pagina" << std::setw(10) << "Valida" << std::setw(10) << "Marco" << "\n";
    for (size_t i = 0; i < entradas.size(); i++) {
        std::cout << std::setw(10) << i
                  << std::setw(10) << (entradas[i].valida ? "Si" : "No")
                  << std::setw(10) << entradas[i].marco << "\n";
    }
}

// SimuladorPaginacion 

// Constructor de la clase SimuladorPaginacion. Calcula la cantidad de páginas y de marcos
// de acuerdo al tamaño de la memoria y las páginas, inicializando la tabla y el control de marcos ocupados.
SimuladorPaginacion::SimuladorPaginacion(int tamMemVirtual, int tamMemFisica, int tamPagina)
    : tamanoMemoriaVirtual(tamMemVirtual),
      tamanoMemoriaFisica(tamMemFisica),
      tamanoPagina(tamPagina),
      numPaginas(tamMemVirtual / tamPagina),
      numMarcos(tamMemFisica / tamPagina),
      tabla(tamMemVirtual / tamPagina),
      marcosOcupados(tamMemFisica / tamPagina, false) {}

// Busca el primer marco de memoria física disponible para asignarlo a la página virtual solicitada.
// Si no encuentra marcos libres, notifica que la memoria se encuentra llena.
bool SimuladorPaginacion::asignarPagina(int pagina) {
    if (pagina < 0 || pagina >= numPaginas) {
        std::cout << "[ERROR] Pagina fuera de rango (0-" << numPaginas - 1 << ").\n";
        return false;
    }
    if (tabla.esValida(pagina)) {
        std::cout << "[ERROR] La pagina " << pagina << " ya esta asignada.\n";
        return false;
    }
    for (int m = 0; m < numMarcos; m++) {
        if (!marcosOcupados[m]) {
            marcosOcupados[m] = true;
            tabla.asignarMarco(pagina, m);
            std::cout << "[OK] Pagina " << pagina << " asignada al marco " << m << "\n";
            return true;
        }
    }
    std::cout << "[ERROR] No hay marcos disponibles (memoria fisica llena).\n";
    return false;
}

// Libera el marco físico asociado a la página indicada, actualizando el vector 
// de disponibilidad y limpiando la correspondiente entrada en la tabla de páginas.
bool SimuladorPaginacion::liberarPagina(int pagina) {
    if (pagina < 0 || pagina >= numPaginas || !tabla.esValida(pagina)) {
        std::cout << "[ERROR] La pagina " << pagina << " no esta asignada.\n";
        return false;
    }
    int marco = tabla.getMarco(pagina);
    marcosOcupados[marco] = false;
    tabla.liberarPagina(pagina);
    std::cout << "[OK] Pagina " << pagina << " liberada (marco " << marco << " ahora libre).\n";
    return true;
}

// Convierte una dirección lógica (virtual) a una dirección física. Calcula el número de página
// y el desplazamiento, lanzando un fallo de página si la misma no se encuentra en memoria ram.
bool SimuladorPaginacion::traducirDireccion(int direccionVirtual, int& direccionFisica,
                                            int& numPagina, int& offset) const {
    if (direccionVirtual < 0 || direccionVirtual >= tamanoMemoriaVirtual) {
        std::cout << "[ERROR] Direccion virtual fuera de rango.\n";
        return false;
    }
    numPagina = direccionVirtual / tamanoPagina;
    offset = direccionVirtual % tamanoPagina;

    if (!tabla.esValida(numPagina)) {
        std::cout << "[ERROR] Fallo de pagina: la pagina " << numPagina << " no esta cargada en memoria.\n";
        return false;
    }

    int marco = tabla.getMarco(numPagina);
    direccionFisica = (marco * tamanoPagina) + offset;
    return true;
}

// Presenta un desglose completo de la configuración del sistema de paginación,
// detallando la cantidad de marcos disponibles y delegando la impresión de la tabla.
void SimuladorPaginacion::mostrarEstado() const {
    std::cout << "\n=== Estado del Simulador de Paginacion ===\n";
    std::cout << "Memoria Virtual: " << tamanoMemoriaVirtual << "  |  Memoria Fisica: " << tamanoMemoriaFisica << "\n";
    std::cout << "Tamano de Pagina: " << tamanoPagina << "\n";
    std::cout << "Numero de Paginas: " << numPaginas << "  |  Numero de Marcos: " << numMarcos << "\n";

    int libres = 0;
    for (bool ocupado : marcosOcupados) if (!ocupado) libres++;
    std::cout << "Marcos disponibles: " << libres << " de " << numMarcos << "\n";

    tabla.mostrarTabla();
}
