# Imagen con g++ ya instalado
FROM gcc:12

WORKDIR /app

# Copiamos todo el codigo fuente al contenedor
COPY include/ include/
COPY src/ src/
COPY tests/ tests/

# Compilamos el proyecto dentro de la imagen
RUN g++ -std=c++17 -Wall -Iinclude src/*.cpp -o simulador_memoria

# El programa es interactivo por consola (usa std::cin), asi que
# al ejecutar el contenedor hay que usar las banderas -it:
#   docker run -it simulador-memoria
CMD ["./simulador_memoria"]
