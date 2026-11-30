
//  Tablero

#include "piezas.h"

bool dentro(int fila, int col) {
    return fila >= 0 && fila < 8 && col >= 0 && col < 8;
}

void iniciarTablero(Tablero& t) {
    for (int f = 0; f < 8; f++)
        for (int c = 0; c < 8; c++)
            t.celdas[f][c] = VACIO;


    Tipo fondo[8] = { TORRE, CABALLO, ALFIL, REINA, REY, ALFIL, CABALLO, TORRE };
    for (int c = 0; c < 8; c++) {
        t.celdas[7][c] = fondo[c];
        t.celdas[6][c] = PEON;
    }
}

std::vector<Casilla> obtenerMovimientos(const Tablero& t, int fila, int col) {
    switch (t.celdas[fila][col]) {
        case PEON:    return movimientosPeon(t, fila, col);
        case TORRE:   return movimientosTorre(t, fila, col);
        case CABALLO: return movimientosCaballo(t, fila, col);
        case ALFIL:   return movimientosAlfil(t, fila, col);
        case REINA:   return movimientosReina(t, fila, col);
        case REY:     return movimientosRey(t, fila, col);
        default:      return std::vector<Casilla>();
    }
}
