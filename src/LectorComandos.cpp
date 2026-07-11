#include "LectorComandos.h"
#include <fstream>
#include <sstream>
#include <iostream>

// Procesa un archivo de texto con comandos para el simulador de asignación de memoria continua.
void procesarArchivoAsignacion(const std::string& rutaArchivo, GestorMemoriaAsignacion& gestor) {
    std::ifstream archivo(rutaArchivo);
    // Se verifica si el archivo pudo abrirse correctamente
    if (!archivo.is_open()) {
        std::cout << "[ERROR] No se pudo abrir el archivo: " << rutaArchivo << "\n";
        return;
    }

    std::string linea;
    // Se lee el archivo línea por línea hasta llegar al final
    while (std::getline(archivo, linea)) {
        // Se ignoran las líneas que estén vacías o que comiencen con el carácter de comentario '#'
        if (linea.empty() || linea[0] == '#') continue;

        std::istringstream ss(linea);
        std::string comando;
        ss >> comando; // Se extrae la primera palabra que representa el comando

        // Evaluación de los comandos disponibles para el gestor de asignación
        if (comando == "CREAR") {
            std::string id;
            int tamano;
            ss >> id >> tamano; // Se leen los argumentos correspondientes al proceso
            gestor.asignarProceso(Proceso(id, tamano));
        } else if (comando == "LIBERAR") {
            std::string id;
            ss >> id; // Se lee el identificador del proceso a eliminar
            gestor.liberarProceso(id);
        } else if (comando == "ESTADO") {
            gestor.mostrarReporte();
        } else if (comando == "COMPACTAR") {
            gestor.compactarMemoria(); // Invoca el método para reordenar la memoria libre
        } else if (!comando.empty()) {
            std::cout << "[AVISO] Comando desconocido: " << comando << "\n";
        }
    }
    std::cout << "\n--- Reporte final tras procesar " << rutaArchivo << " ---\n";
    gestor.mostrarReporte();
}

// Procesa un archivo de texto con comandos orientados al simulador de paginación de memoria.
void procesarArchivoPaginacion(const std::string& rutaArchivo, SimuladorPaginacion& simulador) {
    std::ifstream archivo(rutaArchivo);
    // Se valida la apertura correcta del archivo de entrada
    if (!archivo.is_open()) {
        std::cout << "[ERROR] No se pudo abrir el archivo: " << rutaArchivo << "\n";
        return;
    }

    std::string linea;
    // Lectura secuencial de las líneas del flujo de entrada
    while (std::getline(archivo, linea)) {
        // Se omiten los espacios en blanco o líneas comentadas
        if (linea.empty() || linea[0] == '#') continue;

        std::istringstream ss(linea);
        std::string comando;
        ss >> comando; // Se obtiene la instrucción de control

        // Evaluación de las operaciones lógicas de paginación
        if (comando == "ASIGNAR_PAGINA") {
            int pagina;
            ss >> pagina;
            simulador.asignarPagina(pagina);
        } else if (comando == "LIBERAR_PAGINA") {
            int pagina;
            ss >> pagina;
            simulador.liberarPagina(pagina);
        } else if (comando == "TRADUCIR") {
            int direccionVirtual;
            ss >> direccionVirtual;
            int dirFisica, numPagina, offset;
            // Se calcula y muestra la conversión de dirección física si la página es válida
            if (simulador.traducirDireccion(direccionVirtual, dirFisica, numPagina, offset)) {
                std::cout << "[OK] DV=" << direccionVirtual
                          << " -> Pagina=" << numPagina
                          << " Offset=" << offset
                          << " -> DF=" << dirFisica << "\n";
            }
        } else if (comando == "ESTADO") {
            simulador.mostrarEstado();
        } else if (!comando.empty()) {
            std::cout << "[AVISO] Comando desconocido: " << comando << "\n";
        }
    }
    std::cout << "\n--- Reporte final tras procesar " << rutaArchivo << " ---\n";
    simulador.mostrarEstado();
}
