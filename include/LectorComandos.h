#ifndef LECTOR_COMANDOS_H
#define LECTOR_COMANDOS_H

#include <string>
#include "GestorMemoriaAsignacion.h"
#include "Paginacion.h"

// Lee un archivo de texto con comandos y los ejecuta sobre el gestor/simulador.
// Formato Simulador 1: CREAR <id> <tam>  |  LIBERAR <id>  |  ESTADO
// Formato Simulador 2: ASIGNAR_PAGINA <n>  |  LIBERAR_PAGINA <n>  |  TRADUCIR <direccion>  |  ESTADO
// Las lineas vacias o que empiezan con # se ignoran (comentarios).
void procesarArchivoAsignacion(const std::string& rutaArchivo, GestorMemoriaAsignacion& gestor);
void procesarArchivoPaginacion(const std::string& rutaArchivo, SimuladorPaginacion& simulador);

#endif
