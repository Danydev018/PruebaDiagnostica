# Ejercicio 2 — Polinomio de Pascal

Descripción
-----------
Este directorio contiene implementaciones (C++ y Python) para el ejercicio 2 — cálculo/representación de un polinomio relacionado con el triángulo de Pascal. El objetivo de este archivo es explicar cómo preparar el sistema, compilar la versión en C++ y ejecutar la versión en Python.

Requisitos
---------
- Sistema basado en Debian/Ubuntu (para los pasos de instalación que usan `apt`).
- Para la versión en C++:
  - `g++` (un compilador moderno de C++).
  - La librería GMP (GNU Multiple Precision Arithmetic Library) y su interfaz en C++.
- Para la versión en Python:
  - `python3`.

Instalación (C++)
----------------
Antes de compilar la versión en C++, instale la dependencia necesaria (`libgmp-dev`) desde el gestor de paquetes:

1. Actualizar la lista de paquetes:
   - `sudo apt-get update`

2. Instalar la librería GMP:
   - `sudo apt-get install libgmp-dev`

Compilar (C++)
--------------
Una vez instalada la librería, compile el programa C++ con `g++`, enlazando contra `gmp` y `gmpxx`. Un ejemplo de comando de compilación:

- `g++ -o polinomioPascal ej2_polinomio.cpp -lgmp -lgmpxx -O2`

Explicación breve de las opciones:
- `-o polinomioPascal`: produce el ejecutable `polinomioPascal`.
- `ej2_polinomio.cpp`: archivo fuente principal.
- `-lgmp -lgmpxx`: enlazan las bibliotecas GMP en C y C++.
- `-O2`: optimizaciones del compilador (opcional, recomendable para velocidad).

Ejecutar (C++)
-------------
Después de compilar, ejecute el programa resultante:

- `./polinomioPascal`

Asegúrese de ejecutar el comando desde el mismo directorio donde se generó el ejecutable o indicando la ruta correcta.

Versión en Python
-----------------
La versión en Python no requiere compilación. Con tener `python3` instalado, puede ejecutar el script:

- `sudo apt install python3`
- `python3 ej2_polinomio.py`

Uso y ejemplos
--------------
- Compilar (C++):
  - `g++ -o polinomioPascal ej2_polinomio.cpp -lgmp -lgmpxx -O2`
- Ejecutar (C++):
  - `./polinomioPascal`
- Ejecutar (Python):
  - `python3 ej2_polinomio.py`

Notas y recomendaciones
-----------------------
- Si obtiene errores de enlace al compilar en C++ (por ejemplo, símbolos de GMP no encontrados), verifique que `libgmp-dev` esté instalado correctamente y que su versión de `g++` sea compatible.
- En algunas distribuciones puede ser necesario instalar `build-essential` para disponer de `g++` y herramientas de compilación:
  - `sudo apt-get install build-essential`
- Mantenga separados los nombres de los ejecutables y los archivos fuente para evitar confusiones al compilar y ejecutar.
