
//  AJEDREZ PRUEBA

#include <windows.h>
#include <windowsx.h>
#include <vector>
#include "piezas.h"

static Tablero              g_tablero;
static bool                 g_haySeleccion = false;
static int                  g_selFila = -1, g_selCol = -1;
static std::vector<Casilla> g_verdes;       

// ---------- Seleccion ----------
static void deseleccionar() {
    g_haySeleccion = false;
    g_selFila = g_selCol = -1;
    g_verdes.clear();                       
}

static void clickCasilla(int f, int c) {

    if (g_haySeleccion) {
        for (size_t i = 0; i < g_verdes.size(); i++) {
            if (g_verdes[i].fila == f && g_verdes[i].col == c) {
                g_tablero.celdas[f][c] = g_tablero.celdas[g_selFila][g_selCol];
                g_tablero.celdas[g_selFila][g_selCol] = VACIO;
                deseleccionar();
                return;
            }
        }
    }

    if (g_tablero.celdas[f][c] != VACIO) {
        if (g_haySeleccion && g_selFila == f && g_selCol == c) {
            deseleccionar();
        } else {
            deseleccionar();
            g_haySeleccion = true;
            g_selFila = f;
            g_selCol = c;
            g_verdes = obtenerMovimientos(g_tablero, f, c);
        }
        return;
    }

    deseleccionar();
}


static const wchar_t* glifo(Tipo t) {
    switch (t) {
        case PEON:    return L"\x265F";
        case TORRE:   return L"\x265C";
        case CABALLO: return L"\x265E";
        case ALFIL:   return L"\x265D";
        case REINA:   return L"\x265B";
        case REY:     return L"\x265A";
        default:      return L"";
    }
}

static void geometria(HWND hwnd, int& celda, int& ox, int& oy) {
    RECT r;
    GetClientRect(hwnd, &r);
    int menor = (r.right < r.bottom) ? r.right : r.bottom;
    celda = menor / 8;
    if (celda < 1) celda = 1;
    ox = (r.right  - celda * 8) / 2;
    oy = (r.bottom - celda * 8) / 2;
}

static bool esVerde(int f, int c) {
    for (size_t i = 0; i < g_verdes.size(); i++)
        if (g_verdes[i].fila == f && g_verdes[i].col == c) return true;
    return false;
}

static void dibujar(HDC dc, HWND hwnd, const RECT& rc) {
    int celda, ox, oy;
    geometria(hwnd, celda, ox, oy);

    HBRUSH fondo = CreateSolidBrush(RGB(40, 40, 40));
    FillRect(dc, &rc, fondo);
    DeleteObject(fondo);

    HBRUSH claro    = CreateSolidBrush(RGB(240, 217, 181));
    HBRUSH oscuro   = CreateSolidBrush(RGB(181, 136, 99));
    HBRUSH verde    = CreateSolidBrush(RGB(90, 200, 90));
    HBRUSH amarillo = CreateSolidBrush(RGB(246, 235, 100));

    HFONT fuente = CreateFontW(-(celda * 3 / 4), 0, 0, 0, FW_NORMAL, 0, 0, 0,
                               DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                               ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                               L"Segoe UI Symbol");
    HGDIOBJ fuenteVieja = SelectObject(dc, fuente);
    SetBkMode(dc, TRANSPARENT);

    int borde = celda / 40;
    if (borde < 1) borde = 1;

    for (int f = 0; f < 8; f++) {
        for (int c = 0; c < 8; c++) {
            RECT cuadro;
            cuadro.left   = ox + c * celda;
            cuadro.top    = oy + f * celda;
            cuadro.right  = cuadro.left + celda;
            cuadro.bottom = cuadro.top + celda;

            HBRUSH b = ((f + c) % 2 == 0) ? claro : oscuro;
            if (g_haySeleccion && f == g_selFila && c == g_selCol) b = amarillo;
            else if (esVerde(f, c)) b = verde;
            FillRect(dc, &cuadro, b);

            Tipo t = g_tablero.celdas[f][c];
            if (t != VACIO) {
                const wchar_t* g = glifo(t);
                // contorno negro
                SetTextColor(dc, RGB(0, 0, 0));
                for (int dx = -borde; dx <= borde; dx += borde) {
                    for (int dy = -borde; dy <= borde; dy += borde) {
                        if (dx == 0 && dy == 0) continue;
                        RECT o = cuadro;
                        OffsetRect(&o, dx, dy);
                        DrawTextW(dc, g, -1, &o, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    }
                }

                SetTextColor(dc, RGB(255, 255, 255));
                DrawTextW(dc, g, -1, &cuadro, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
        }
    }

    SelectObject(dc, fuenteVieja);
    DeleteObject(fuente);
    DeleteObject(claro);
    DeleteObject(oscuro);
    DeleteObject(verde);
    DeleteObject(amarillo);
}


static LRESULT CALLBACK ProcVentana(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);
            if (rc.right > 0 && rc.bottom > 0) {
                HDC mem = CreateCompatibleDC(hdc);
                HBITMAP bmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
                HGDIOBJ vieja = SelectObject(mem, bmp);
                dibujar(mem, hwnd, rc);
                BitBlt(hdc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
                SelectObject(mem, vieja);
                DeleteObject(bmp);
                DeleteDC(mem);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_SIZE:
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        case WM_LBUTTONDOWN: {
            int x = GET_X_LPARAM(lp);
            int y = GET_Y_LPARAM(lp);
            int celda, ox, oy;
            geometria(hwnd, celda, ox, oy);
            if (x >= ox && y >= oy && x < ox + celda * 8 && y < oy + celda * 8)
                clickCasilla((y - oy) / celda, (x - ox) / celda);
            else
                deseleccionar();
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nShow) {
    iniciarTablero(g_tablero);              

    WNDCLASSW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc   = ProcVentana;
    wc.hInstance     = hInst;
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = L"AjedrezPruebaClase";
    RegisterClassW(&wc);

    RECT r = { 0, 0, 640, 640 };
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);

    HWND hwnd = CreateWindowW(L"AjedrezPruebaClase", L"Ajedrez Prueba",
                              WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                              CW_USEDEFAULT, CW_USEDEFAULT,
                              r.right - r.left, r.bottom - r.top,
                              NULL, NULL, hInst, NULL);
    if (!hwnd) return 1;
    ShowWindow(hwnd, nShow);

    MSG m;
    while (GetMessageW(&m, NULL, 0, 0)) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    return 0;
}
