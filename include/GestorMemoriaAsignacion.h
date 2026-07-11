#ifndef GESTOR_MEMORIA_ASIGNACION_H
#define GESTOR_MEMORIA_ASIGNACION_H

#include <memory>
#include <vector>
#include "Memoria.h"
#include "Proceso.h"
#include "EstrategiaAsignacion.h"

// Coordina la Memoria y la Estrategia activa. Es el punto de entrada
// que usara tanto el menu interactivo como el lector de archivos.
class GestorMemoriaAsignacion {
private:
    Memoria memoria;
    std::unique_ptr<EstrategiaAsignacion> estrategia;
    std::vector<Proceso> procesosActivos;

public:
    GestorMemoriaAsignacion(int tamanoMemoria, std::unique_ptr<EstrategiaAsignacion> estrategiaInicial);

    void setEstrategia(std::unique_ptr<EstrategiaAsignacion> nuevaEstrategia);
    std::string getNombreEstrategia() const;

    bool asignarProceso(const Proceso& p);
    bool liberarProceso(const std::string& idProceso);

    void mostrarReporte() const;

    void compactarMemoria();
};

#endif
