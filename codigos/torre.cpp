
//  TORRE

#include "piezas.h"

std::vector<Casilla> movimientosTorre(const Tablero& t, int fila, int col) {
    std::vector<Casilla> r;
    const int dirs[4][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };

    for (int d = 0; d < 4; d++) {
        int f = fila + dirs[d][0];
        int c = col  + dirs[d][1];
        while (dentro(f, c) && t.celdas[f][c] == VACIO) {
            Casilla a = { f, c };
            r.push_back(a);
            f += dirs[d][0];
            c += dirs[d][1];
        }
    }
    return r;
}
