# Simulador de Administración de Memoria

Proyecto Sistemas Operativos (Parcial No. 2)
Contiene dos simuladores independientes, integrados en un único menú de consola:

1. **Simulador de Asignación de Memoria**: First Fit, Best Fit, Worst Fit, Next Fit.
2. **Simulador de Traducción de Direcciones**: Paginación de un solo nivel.

## Estructura del proyecto

```
proyecto-memoria/
├── include/            # Headers (.h) — declaraciones de clases
├── src/                # Implementación (.cpp) + main.cpp (menú)
├── tests/              # Archivos de entrada de ejemplo
├── Dockerfile
├── Makefile
└── README.md
```

### Diseño orientado a objetos (resumen)

| Clase | Responsabilidad |
|---|---|
| `Proceso` | Modela una solicitud de memoria (id + tamaño) |
| `Bloque` | Modela un segmento de memoria (libre u ocupado) |
| `Memoria` | Modela el conjunto de bloques, fusión y fragmentación |
| `EstrategiaAsignacion` (+ `FirstFit`, `BestFit`, `WorstFit`, `NextFit`) | Patrón Strategy: algoritmo de búsqueda de bloque |
| `GestorMemoriaAsignacion` | División memoria + estrategia (Simulador 1) |
| `TablaPaginas` / `SimuladorPaginacion` | Traducción de direcciones virtuales a físicas (Simulador 2) |
| `LectorComandos` | Lee archivos de texto con comandos y automatiza pruebas |

## Compilar y ejecutar localmente

```bash
make
./simulador_memoria
```

O manualmente:
```bash
g++ -std=c++17 -Wall -Iinclude src/*.cpp -o simulador_memoria
./simulador_memoria
```

## Ejecutar con Docker

```bash
docker build -t simulador-memoria .
docker run -it simulador-memoria
```

**Importante:** el `-it` es obligatorio porque el programa lee del teclado (`std::cin`) dentro del menú interactivo.

Si quieres correr un archivo de prueba montado desde tu máquina (sin reconstruir la imagen cada vez):
```bash
docker run -it -v $(pwd)/tests:/app/tests simulador-memoria
```
y dentro del menú eliges la opción "Cargar archivo de comandos" con la ruta `tests/entrada_asignacion1.txt`.

## Archivos de prueba incluidos

- `tests/entrada_asignacion1.txt`: caso simple sin fragmentación relevante.
- `tests/entrada_asignacion2.txt`: genera fragmentación externa (libera bloques no contiguos).
- `tests/entrada_paginacion1.txt`: asigna páginas, traduce direcciones (incluye un fallo de página intencional) y libera una página.

Formato de comandos:
```
# Simulador 1 (Asignación)
CREAR <id> <tamano>
LIBERAR <id>
ESTADO

# Simulador 2 (Paginación)
ASIGNAR_PAGINA <numero_pagina>
LIBERAR_PAGINA <numero_pagina>
TRADUCIR <direccion_virtual>
ESTADO
```