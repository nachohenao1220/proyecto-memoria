#ifndef PAGINACION_H
#define PAGINACION_H

#include <vector>
#include <string>

// Una entrada de la tabla de paginas: a que marco fisico apunta
// una pagina virtual, y si esa entrada es valida (esta cargada).
struct EntradaTablaPaginas {
    int marco;
    bool valida;
};

class TablaPaginas {
private:
    std::vector<EntradaTablaPaginas> entradas;

public:
    explicit TablaPaginas(int numPaginas);

    bool asignarMarco(int pagina, int marco);
    bool liberarPagina(int pagina);
    bool esValida(int pagina) const;
    int getMarco(int pagina) const;
    int getNumPaginas() const;

    void mostrarTabla() const;
};

// Simulador de paginacion de un solo nivel.
// Formula clave de traduccion:
//   numeroPagina = direccionVirtual / tamanoPagina
//   offset       = direccionVirtual % tamanoPagina
//   direccionFisica = (marco * tamanoPagina) + offset
class SimuladorPaginacion {
private:
    int tamanoMemoriaVirtual;
    int tamanoMemoriaFisica;
    int tamanoPagina;
    int numPaginas;
    int numMarcos;
    TablaPaginas tabla;
    std::vector<bool> marcosOcupados;

public:
    SimuladorPaginacion(int tamMemVirtual, int tamMemFisica, int tamPagina);

    bool asignarPagina(int pagina);
    bool liberarPagina(int pagina);

    bool traducirDireccion(int direccionVirtual, int& direccionFisica,
                           int& numPagina, int& offset) const;

    void mostrarEstado() const;
};

#endif
