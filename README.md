# Algoritmos Concurrentes y Paralelos

Repositorio con ejemplos prácticos de concurrencia y paralelismo usados en la materia.

**Resumen**
- **Propósito:** Colección de pequeños programas que demuestran el uso de procesos y threads en C/C++.
- **Requisitos:** Compilador C (`gcc`) y/o C++ (`g++`) o un entorno compatible (Linux, WSL, MSYS/MinGW, o Visual Studio).

**Estructura del proyecto**
- **Juego de cartas 7 y medio:** [Juego de cartas 7 y medio/7ymedio.c](Juego de cartas 7 y medio/7ymedio.c#L1) — Simulación del juego "7 y medio" usando procesos y `pipe`/`fork`. Requiere un entorno POSIX (Linux/WSL) para funcionar correctamente.
- **Threads:** carpeta con ejemplos que usan `std::thread` en C++:
  - [Threads/algoritmo1.cpp](Threads/algoritmo1.cpp#L1) — Ejemplo simple de tres threads que imprimen mensajes con distintas demoras.
  - [Threads/algoritmo2.cpp](Threads/algoritmo2.cpp#L1) — Variante usando un array de `thread`.
  - [Threads/algoritmo3.cpp](Threads/algoritmo3.cpp#L1) — Crea varios threads con demoras y repeticiones aleatorias.
  - [Threads/algoritmo4.cpp](Threads/algoritmo4.cpp#L1) — Implementación orientada a objetos con una clase `Hilo` y métodos ejecutados por threads.

**Compilar y ejecutar**
- Compilar `7ymedio.c` (POSIX):
```
gcc -o 7ymedio "Juego de cartas 7 y medio/7ymedio.c"
./7ymedio N  # N = número de jugadores (1..10)
```
Nota: `7ymedio.c` usa `fork` y `pipe` — en Windows nativo puede no compilar; use WSL o un entorno POSIX.

- Compilar los ejemplos de `Threads` con `g++`:
```
g++ -std=c++11 "Threads/algoritmo1.cpp" -o algoritmo1
g++ -std=c++11 "Threads/algoritmo2.cpp" -o algoritmo2
g++ -std=c++11 "Threads/algoritmo3.cpp" -o algoritmo3
g++ -std=c++11 "Threads/algoritmo4.cpp" -o algoritmo4

./algoritmo1
./algoritmo2
./algoritmo3
./algoritmo4
```
En Windows con Visual Studio, use `cl` o cree un proyecto en el IDE. En algunas toolchains POSIX puede ser necesario `-pthread`.

**Notas**
- Los ejemplos están pensados para estudio y experimentación; puede cambiar los parámetros (demoras, repeticiones, número de hilos/jugadores) para observar comportamientos concurrentes.
- Si quieres, puedo:
  - Añadir instrucciones específicas para compilar en Windows (MSVC/MinGW).
  - Documentar cada archivo con comentarios más detallados.

---

