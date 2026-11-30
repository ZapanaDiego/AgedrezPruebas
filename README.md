# AjedrezPrueba

Prototipo de ajedrez para Windows escrito en C++ con la API Win32 (sin motores ni librerías externas). Dibuja un tablero 8x8 en una ventana de escritorio, permite seleccionar piezas con el clic y resalta en verde sus movimientos legales básicos.

> Repositorio: `AgedrezPruebas` | Ejecutable generado: `AjedrezPrueba.exe` | Lenguaje: C++11

## Características

- Ventana Win32 de 640x640 redimensionable, con doble búfer (`BitBlt`) para dibujo sin parpadeo.
- Tablero clásico claro/oscuro (`RGB(240,217,181)` / `RGB(181,136,99)`).
- Piezas dibujadas con glifos Unicode (♟♜♞♝♛♚) en fuente `Segoe UI Symbol`, con contorno negro.
- Selección amarilla y destinos en verde.
- Lógica de movimientos separada por pieza: un archivo `.cpp` por ficha.
- Compilación a un solo `.exe` estático, sin instalación.

## Estructura del proyecto

```text
AjedrezPrueba/
├── codigos/
│   ├── main.cpp            # WinMain, ventana, dibujo (GDI) y clics
│   ├── piezas.h            # Tipos: enum Tipo, struct Tablero/Casilla y prototipos
│   ├── tablero.cpp         # iniciarTablero(), obtenerMovimientos(), dentro()
│   ├── peon.cpp            # Peón: avanza 1, o 2 desde fila inicial
│   ├── torre.cpp           # Torre: ortogonal hasta chocar
│   ├── caballo_ashley.cpp  # Caballo: 8 saltos en L
│   ├── alfil_ashley.cpp    # Alfil: diagonal hasta chocar
│   ├── reina_ashley.cpp    # Reina: 8 direcciones hasta chocar
│   └── rey_ashley.cpp      # Rey: 1 casilla en 8 direcciones
├── compilar.bat            # Script de compilación con MinGW-w64
└── README.md
```

`piezas.h` define el núcleo:

```cpp
enum Tipo { VACIO, PEON, TORRE, CABALLO, ALFIL, REINA, REY };
struct Casilla { int fila; int col; };
struct Tablero { Tipo celdas[8][8]; };
```

`main.cpp` mantiene el estado global (`g_tablero`, `g_haySeleccion`, `g_verdes`) y el flujo `clickCasilla()` -> `obtenerMovimientos()` -> repintado.

## Requisitos

- Windows 10/11.
- Para compilar: `g++` de MinGW-w64 (MSYS2 o w64devkit). Solo se necesita en la PC que compila.
- Para jugar: ninguna dependencia, el `.exe` es estático.

## Compilación y ejecución

Opción 1 — doble clic en Windows:

```bat
compilar.bat
```

Lo que hace el script:

```bat
g++ codigos\*.cpp -o AjedrezPrueba.exe -std=c++11 -O2 -static -static-libgcc -static-libstdc++ -mwindows -lgdi32
```

Opción 2 — manual (MSYS2/MinGW):

```bash
g++ codigos/*.cpp -o AjedrezPrueba.exe -std=c++11 -O2 -static -static-libgcc -static-libstdc++ -mwindows -lgdi32
./AjedrezPrueba.exe
```

> El proyecto usa `<windows.h>`, por lo que solo compila en Windows.

## Uso

1. Ejecuta `AjedrezPrueba.exe`.
2. Haz clic en una pieza para seleccionarla (se pinta amarilla y sus destinos en verde).
3. Haz clic en una casilla verde para moverla.
4. Haz clic de nuevo en la pieza seleccionada o en una casilla vacía no válida para deseleccionar.

## Estado actual y limitaciones

Es una prueba de movimientos, no un ajedrez completo:

- Solo se colocan piezas blancas (fila 6: peones, fila 7: `TORRE-CABALLO-ALFIL-REINA-REY-ALFIL-CABALLO-TORRE`). No hay piezas negras.
- No hay capturas: todos los movimientos exigen casilla destino `VACIO`.
- El peón solo avanza, no captura en diagonal, no hay promoción, ni paso al paso.
- Sin turnos, sin jaque/jaque mate, sin enroque.
- Sin menú, temporizador ni guardado de partida.

## Roadmap sugerido

- [ ] Agregar piezas negras y turnos por color.
- [ ] Capturas y validación de `dentro()` + color enemigo.
- [ ] Peón: capturas, promoción y paso al paso.
- [ ] Enroque, jaque y jaque mate.
- [ ] Contador de movimientos / historial.

## Autores

- Piezas `alfil`, `caballo`, `reina`, `rey`: Ashley.
- Núcleo (`main`, `tablero`, `peon`, `torre`) y script de compilación: equipo del curso Métodos de Software.
