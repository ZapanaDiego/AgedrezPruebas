
#pragma once
#include <vector>

enum Tipo { VACIO, PEON, TORRE, CABALLO, ALFIL, REINA, REY };

struct Casilla {
    int fila;
    int col;
};

struct Tablero {
    Tipo celdas[8][8];
};

//tablero.cpp 
bool dentro(int fila, int col);
void iniciarTablero(Tablero& t);
// Devuelve las casillas que se pintan de verde para la pieza en (fila, col)
std::vector<Casilla> obtenerMovimientos(const Tablero& t, int fila, int col);

//Un archivo por ficha: cada uno dice como se mueve 
std::vector<Casilla> movimientosPeon   (const Tablero& t, int fila, int col); // peon.cpp
std::vector<Casilla> movimientosTorre  (const Tablero& t, int fila, int col); // torre.cpp
std::vector<Casilla> movimientosCaballo(const Tablero& t, int fila, int col); // caballo_ashley.cpp
std::vector<Casilla> movimientosAlfil  (const Tablero& t, int fila, int col); // alfil_ashley.cpp
std::vector<Casilla> movimientosReina  (const Tablero& t, int fila, int col); // reina_ashley.cpp
std::vector<Casilla> movimientosRey    (const Tablero& t, int fila, int col); // rey_ashley.cpp
