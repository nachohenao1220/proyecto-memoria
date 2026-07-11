#include <iostream>
#include <memory>
#include "GestorMemoriaAsignacion.h"
#include "Paginacion.h"
#include "LectorComandos.h"

// Función auxiliar encargada de instanciar y retornar la estrategia de asignación seleccionada 
// por el usuario a través de un puntero inteligente (std::unique_ptr).
std::unique_ptr<EstrategiaAsignacion> crearEstrategia(int opcion) {
    if (opcion == 1) return std::make_unique<FirstFit>();
    if (opcion == 2) return std::make_unique<BestFit>();
    if (opcion == 3) return std::make_unique<WorstFit>();
    return std::make_unique<NextFit>(); // Opción por defecto o número 4
}

// Gestiona el menú interactivo para el simulador de asignación continua de memoria.
// Permite ingresar el tamaño del espacio físico, elegir la estrategia e interactuar con los procesos.
void menuAsignacion() {
    int tamanoMemoria;
    std::cout << "Tamano total de la memoria: ";
    std::cin >> tamanoMemoria;

    std::cout << "Estrategia inicial (1=FirstFit, 2=BestFit, 3=WorstFit, 4=NextFit): ";
    int op;
    std::cin >> op;

    // Se inicializa el gestor de asignación con los parámetros provistos
    GestorMemoriaAsignacion gestor(tamanoMemoria, crearEstrategia(op));

    int opcion;
    do {
        std::cout << "\n=== Simulador de Asignacion de Memoria (" << gestor.getNombreEstrategia() << ") ===\n";
        std::cout << "1. Crear proceso\n";
        std::cout << "2. Liberar proceso\n";
        std::cout << "3. Ver estado de la memoria\n";
        std::cout << "4. Cambiar estrategia\n";
        std::cout << "5. Cargar archivo de comandos\n";
        std::cout << "6. Compactar memoria\n";
        std::cout << "0. Volver al menu principal\n";
        std::cout << "Opcion: ";
        std::cin >> opcion;

        if (opcion == 1) {
            std::string id; int tam;
            std::cout << "ID del proceso: "; std::cin >> id;
            std::cout << "Tamano solicitado: "; std::cin >> tam;
            gestor.asignarProceso(Proceso(id, tam));
        } else if (opcion == 2) {
            std::string id;
            std::cout << "ID del proceso a liberar: "; std::cin >> id;
            gestor.liberarProceso(id);
        } else if (opcion == 3) {
            gestor.mostrarReporte();
        } else if (opcion == 4) {
            std::cout << "Nueva estrategia (1=FirstFit, 2=BestFit, 3=WorstFit, 4=NextFit): ";
            int nueva; std::cin >> nueva;
            gestor.setEstrategia(crearEstrategia(nueva));
        } else if (opcion == 5) {
            std::string ruta;
            std::cout << "Ruta del archivo: "; std::cin >> ruta;
            procesarArchivoAsignacion(ruta, gestor);
        } else if (opcion == 6) {
            std::cout << "\n[PROCESANDO] Ejecutando compactacion de memoria...\n";
            gestor.compactarMemoria();
        }
    } while (opcion != 0);
}

// Controla el entorno interactivo para el simulador de paginación de memoria.
// Configura los límites virtuales, físicos y el tamaño de cada página para evaluar traducciones dinámicas.
void menuPaginacion() {
    int memVirtual, memFisica, tamPagina;
    std::cout << "Tamano de memoria virtual: "; std::cin >> memVirtual;
    std::cout << "Tamano de memoria fisica: "; std::cin >> memFisica;
    std::cout << "Tamano de pagina: "; std::cin >> tamPagina;

    SimuladorPaginacion simulador(memVirtual, memFisica, tamPagina);

    int opcion;
    do {
        std::cout << "\n=== Simulador de Paginacion ===\n";
        std::cout << "1. Asignar pagina a un marco\n";
        std::cout << "2. Liberar pagina\n";
        std::cout << "3. Traducir direccion virtual\n";
        std::cout << "4. Ver estado\n";
        std::cout << "5. Cargar archivo de comandos\n";
        std::cout << "0. Volver al menu principal\n";
        std::cout << "Opcion: ";
        std::cin >> opcion;

        if (opcion == 1) {
            int pagina;
            std::cout << "Numero de pagina: "; std::cin >> pagina;
            simulador.asignarPagina(pagina);
        } else if (opcion == 2) {
            int pagina;
            std::cout << "Numero de pagina: "; std::cin >> pagina;
            simulador.liberarPagina(pagina);
        } else if (opcion == 3) {
            int dv, df, np, off;
            std::cout << "Direccion virtual: "; std::cin >> dv;
            if (simulador.traducirDireccion(dv, df, np, off)) {
                std::cout << "Pagina=" << np << " Offset=" << off << " -> Direccion Fisica=" << df << "\n";
            }
        } else if (opcion == 4) {
            simulador.mostrarEstado();
        } else if (opcion == 5) {
            std::string ruta;
            std::cout << "Ruta del archivo: "; std::cin >> ruta;
            procesarArchivoPaginacion(ruta, simulador);
        }
    } while (opcion != 0);
}

// Punto de entrada principal de la aplicación. Despliega la interfaz general 
// para guiar al usuario hacia el módulo de asignación continua o al de paginación.
int main() {
    int opcion;
    do {
        std::cout << "\n============================================\n";
        std::cout << " SIMULADOR DE ADMINISTRACION DE MEMORIA\n";
        std::cout << "============================================\n";
        std::cout << "1. Simulador de Asignacion de Memoria (First/Best/Worst/Next Fit)\n";
        std::cout << "2. Simulador de Traduccion de Direcciones (Paginacion)\n";
        std::cout << "0. Salir\n";
        std::cout << "Opcion: ";
        std::cin >> opcion;

        if (opcion == 1) menuAsignacion();
        else if (opcion == 2) menuPaginacion();

    } while (opcion != 0);

    std::cout << "Fin del programa.\n";
    return 0;
}
