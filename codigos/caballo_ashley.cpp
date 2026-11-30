//  CABALLO  -  ASHLEY

#include "piezas.h"

std::vector<Casilla> movimientosCaballo(const Tablero& t, int fila, int col) {
    std::vector<Casilla> r;
    const int saltos[8][2] = {
        {-2, -1}, {-2, 1}, {-1, -2}, {-1, 2},
        { 1, -2}, { 1, 2}, { 2, -1}, { 2, 1}
    };

    for (int i = 0; i < 8; i++) {
        int f = fila + saltos[i][0];
        int c = col + saltos[i][1];
        if (dentro(f, c) && t.celdas[f][c] == VACIO) {
            Casilla a = { f, c };
            r.push_back(a);
        }
    }
    return r;
}
