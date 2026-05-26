#pragma once
#include "raylib.h"
#include "variabili.h"

// ── Costanti layout ───────────────────────────────────────────────────────────
// BOARD_PX e SQ sono calcolati dinamicamente in updateLayout()
extern int BOARD_PX;
extern int SQ;
static const int PANEL_W  = 300;
static const int GAP      = 16;

// ── Palette colori pannello/UI ────────────────────────────────────────────────
extern const Color BG_COLOR;
extern const Color PANEL_BORDER;
extern const Color TEXT_PRIMARY;
extern const Color TEXT_DIM;
extern const Color ACCENT_GREEN;
extern const Color ACCENT_YELLOW;

// ── Offset board e posizione pannello laterale ────────────────────────────────
extern int board_offset_x;
extern int board_offset_y;
extern int panel_x;

// ── Layout ────────────────────────────────────────────────────────────────────
void updateLayout();
bool onBoard(Vector2 m);

// ── Pannello laterale ─────────────────────────────────────────────────────────
void draw_card(int y, int h, Color bg = {55, 53, 50, 255});
void disegna_pannello_laterale();

// ── Overlay risultato (matto / pareggio) ──────────────────────────────────────
void disegna_overlay_risultato();

// ── Highlights board (ultima mossa, selezione, evidenziature) ────────────────
void disegna_highlights_board();

// ── Menu promozione (visuale, clicabile) ──────────────────────────────────────
// Ritorna il tipo di pezzo scelto (pezzi::regina/torre/alfiere/cavallo) oppure 0.
int disegna_menu_promozione(int turno_prom);

// ── Reset partita ─────────────────────────────────────────────────────────────
void reset_partita();

// ── Menu selezione colore ─────────────────────────────────────────────────────
// Ritorna true finche' il menu e' aperto, false quando l'utente ha scelto.
bool disegna_menu_colore();

// ── Helpers rotazione board ───────────────────────────────────────────────────
// Tutte e tre definite inline qui nell'header cosi' ogni .cpp che include
// V2grafica.h le vede gia' compilate, senza bisogno di linkare nulla.

inline int visual_to_idx(int vis_row, int vis_col)
{
    if (colore_giocatore == pezzi::nero && !bot_bianco)
        return (7 - vis_row) * 8 + (7 - vis_col);
    return vis_row * 8 + vis_col;
}

inline int idx_to_vis_col(int cell_idx)
{
    int c = cell_idx % 8;
    if (colore_giocatore == pezzi::nero && !bot_bianco) return 7 - c;
    return c;
}

inline int idx_to_vis_row(int cell_idx)
{
    int r = cell_idx / 8;
    if (colore_giocatore == pezzi::nero && !bot_bianco) return 7 - r;
    return r;
}
