#include "Proceso.h"

// Constructor de la clase. Inicializa el proceso asignándole un id único 
// (utilizando transferencia de recursos para optimizar el manejo de cadenas) y su tamaño requerido.
Proceso::Proceso(std::string id, int tamano) : id(std::move(id)), tamano(tamano) {}

// Retorna el nombre o identificador único que posee el proceso.
std::string Proceso::getId() const { return id; }

// Devuelve el tamaño total en bytes o unidades de memoria que requiere el proceso para ejecutarse.
int Proceso::getTamano() const { return tamano; }
