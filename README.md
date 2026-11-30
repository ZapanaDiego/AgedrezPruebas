# AjedrezPrueba

Prototipo de ajedrez con dos partes que se complementan:

1. **Simulador en PC (Windows, C++ Win32):** dibuja un tablero 8x8, permite seleccionar piezas con el clic y resalta en verde sus movimientos legales básicos.
2. **Prueba hardware en Arduino (`arduino/sketch_nov19a`):** test de 2 motores paso a paso (ejes X/Y) + electroimán para un futuro tablero físico que mueva las piezas solo.

> Repositorio: `AgedrezPruebas` | PC: C++11 + Win32 GDI | Hardware: Arduino UNO + CNC Shield | Ejecutable PC: `AjedrezPrueba.exe`

## Características

- Ventana Win32 de 640x640 redimensionable, con doble búfer (`BitBlt`) para dibujo sin parpadeo.
- Tablero clásico claro/oscuro (`RGB(240,217,181)` / `RGB(181,136,99)`).
- Piezas dibujadas con glifos Unicode (♟♜♞♝♛♚) en fuente `Segoe UI Symbol`, con contorno negro.
- Selección amarilla y destinos en verde.
- Lógica de movimientos separada por pieza: un archivo `.cpp` por ficha.
- Compilación PC a un solo `.exe` estático, sin instalación.
- Firmware Arduino de prueba: mueve X/Y 200 pasos adelante/atrás y pulsa el electroimán 1 s en bucle.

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
├── arduino/
│   └── sketch_nov19a/
│       └── sketch_nov19a.ino  # Test motores X/Y + electroimán (IRFZ44N)
├── compilar.bat            # Script de compilación PC con MinGW-w64
└── README.md
```

> Arduino IDE exige que el `.ino` esté dentro de una carpeta con su mismo nombre, por eso va en `arduino/sketch_nov19a/`. No lo dejes suelto en la raíz.

`piezas.h` define el núcleo del simulador:

```cpp
enum Tipo { VACIO, PEON, TORRE, CABALLO, ALFIL, REINA, REY };
struct Casilla { int fila; int col; };
struct Tablero { Tipo celdas[8][8]; };
```

`main.cpp` mantiene el estado global (`g_tablero`, `g_haySeleccion`, `g_verdes`) y el flujo `clickCasilla()` -> `obtenerMovimientos()` -> repintado.

## Requisitos

**Simulador PC:**
- Windows 10/11.
- Para compilar: `g++` de MinGW-w64 (MSYS2 o w64devkit). Solo se necesita en la PC que compila.
- Para jugar: ninguna dependencia, el `.exe` es estático.

**Hardware Arduino:**
- Arduino UNO + CNC Shield V3 + 2 drivers (A4988/DRV8825) + 2 motores NEMA17 (ejes X/Y).
- MOSFET IRFZ44N + resistencia de Gate + electroimán (pin SpnEn del Shield).
- Fuente externa para motores (no alimentar solo por USB).
- Arduino IDE 2.x.

## Compilación y ejecución — PC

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

> El proyecto PC usa `<windows.h>`, por lo que solo compila en Windows.

## Hardware Arduino — `sketch_nov19a.ino`

No es un archivo comprimido, es código fuente Arduino (texto plano C++ con `setup()`/`loop()`). Es solo una **rutina de prueba**, no juega aún: sirve para validar cableado y fuerza antes de conectar el simulador al tablero físico.

Lo que hace en bucle:
1. Activa drivers (`EN_PIN 8 -> LOW`), espera 500 ms.
2. Eje X: 200 pasos adelante + 200 atrás.
3. Eje Y: 200 pasos adelante + 200 atrás.
4. Electroimán ON 1 s (`P20_PIN 12 -> HIGH`) y OFF.
5. Suelta motores (`EN HIGH`) y espera 3 s.

Tabla de pines (CNC Shield V3):

| Pin Arduino | Señal | Destino |
|---|---|---|
| 8 | EN | Enable drivers X/Y (LOW=activo) |
| 2 / 5 | X_STEP / X_DIR | Driver eje X |
| 3 / 6 | Y_STEP / Y_DIR | Driver eje Y |
| 12 | SpnEn | Resistencia -> Gate IRFZ44N -> electroimán |

Para subirlo:
1. Abrir `arduino/sketch_nov19a/sketch_nov19a.ino` en Arduino IDE.
2. Placa: `Arduino UNO`, seleccionar puerto COM.
3. `Subir`. Abrirá el monitor serie si lo necesitas (este sketch no usa Serial).

## Uso

**Simulador:**
1. Ejecuta `AjedrezPrueba.exe`.
2. Haz clic en una pieza para seleccionarla (se pinta amarilla y sus destinos en verde).
3. Haz clic en una casilla verde para moverla.
4. Haz clic de nuevo en la pieza seleccionada o en una casilla vacía no válida para deseleccionar.

**Hardware:**
1. Monta ejes sin correas primero, verifica sentido con el test.
2. Conecta el electroimán al IRFZ44N, prueba que atrape una pieza.
3. Solo después, acopla la mecánica XY bajo el tablero.

## Estado actual y limitaciones

Es una prueba de movimientos + prueba hardware, no un ajedrez completo:

- Solo se colocan piezas blancas (fila 6: peones, fila 7: `TORRE-CABALLO-ALFIL-REINA-REY-ALFIL-CABALLO-TORRE`). No hay piezas negras.
- No hay capturas: todos los movimientos exigen casilla destino `VACIO`.
- El peón solo avanza, no captura en diagonal, no hay promoción, ni paso al paso.
- Sin turnos, sin jaque/jaque mate, sin enroque.
- Sin menú, temporizador ni guardado de partida.
- El `.ino` es un loop fijo de test, sin comunicación serial con la PC todavía.

## Roadmap sugerido

- [ ] Agregar piezas negras y turnos por color.
- [ ] Capturas y validación de `dentro()` + color enemigo.
- [ ] Peón: capturas, promoción y paso al paso.
- [ ] Enroque, jaque y jaque mate.
- [ ] Contador de movimientos / historial.
- [ ] Integrar PC <-> Arduino por Serial (ej. enviar `e2e4` y que XY mueva el imán).
- [ ] Renombrar `sketch_nov19a` a `firmware_tablero` cuando sea la versión final.

## Autores

- Piezas `alfil`, `caballo`, `reina`, `rey`: Ashley.
- Núcleo (`main`, `tablero`, `peon`, `torre`) y script de compilación: equipo del curso Métodos de Software.
- Prueba Arduino XY + electroimán: aporte hardware del equipo.
