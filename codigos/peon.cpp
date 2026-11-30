
//  PEON

#include "piezas.h"

std::vector<Casilla> movimientosPeon(const Tablero& t, int fila, int col) {
    std::vector<Casilla> r;

    int f1 = fila - 1;
    if (dentro(f1, col) && t.celdas[f1][col] == VACIO) {
        Casilla a = { f1, col };
        r.push_back(a);

        // Primer movimiento: puede avanzar dos casillas
        if (fila == 6) {
            int f2 = fila - 2;
            if (t.celdas[f2][col] == VACIO) {
                Casilla b = { f2, col };
                r.push_back(b);
            }
        }
    }
    return r;
}
