#include "V2grafica.h"
#include "raylib.h"
#include "pezzi.h"
#include "scacchiera.h"
#include "variabili.h"
#include "statistiche.h"

// ── Helper: restituisce l'indice visivo tenendo conto della rotazione ─────────
// Se il giocatore è il nero la scacchiera è ruotata di 180°:
//   casella visiva (riga, col) → indice logico (7-riga)*8 + (7-col)
// altrimenti → riga*8 + col (normale)
// ── Palette ───────────────────────────────────────────────────────────────────
const Color BG_COLOR      = { 48,  46,  43, 255};
const Color PANEL_BORDER  = { 70,  68,  64, 255};
const Color TEXT_PRIMARY  = {220, 220, 210, 255};
const Color TEXT_DIM      = {130, 130, 120, 255};
const Color ACCENT_GREEN  = {129, 183,  77, 255};
const Color ACCENT_YELLOW = {205, 209,  90, 255};

// ── Definizioni offset/pannello ───────────────────────────────────────────────
int board_offset_x = 0;
int board_offset_y = 0;
int panel_x        = 0;
int BOARD_PX       = 800;   // aggiornato ogni frame da updateLayout()
int SQ             = 100;

// ── Layout ────────────────────────────────────────────────────────────────────
static const int PADDING_LAY = 24;

void updateLayout()
{
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    // Spazio verticale disponibile (con padding sopra/sotto)
    int avail_h = sh - 2 * PADDING_LAY;
    if (avail_h < 8) avail_h = 8;

    // Spazio orizzontale disponibile per la sola board
    // (sottraiamo pannello + gap + padding sx + padding dx)
    int avail_w = sw - 2 * PADDING_LAY - GAP - PANEL_W;
    if (avail_w < 8) avail_w = 8;

    // Board quadrata: lato = minimo dei due assi, multiplo di 8
    int board_px = (avail_w < avail_h) ? avail_w : avail_h;
    if (board_px < 200) board_px = 200;
    board_px = (board_px / 8) * 8;

    SQ       = board_px / 8;
    BOARD_PX = board_px;

    // Centra orizzontalmente il blocco (board + gap + pannello)
    int total_w = board_px + GAP + PANEL_W;
    int start_x = (sw - total_w) / 2;
    if (start_x < PADDING_LAY) start_x = PADDING_LAY;

    board_offset_x = start_x;

    // Centra verticalmente la board
    board_offset_y = (sh - board_px) / 2;
    if (board_offset_y < PADDING_LAY) board_offset_y = PADDING_LAY;

    // Clamp: il bordo inferiore non deve mai uscire dallo schermo
    if (board_offset_y + board_px > sh - PADDING_LAY)
        board_offset_y = sh - PADDING_LAY - board_px;
    if (board_offset_y < 0) board_offset_y = 0;

    panel_x = board_offset_x + board_px + GAP;
}

bool onBoard(Vector2 m)
{
    return m.x >= board_offset_x && m.x < board_offset_x + BOARD_PX &&
           m.y >= board_offset_y && m.y < board_offset_y + BOARD_PX;
}

// ── Card pannello laterale ────────────────────────────────────────────────────
void draw_card(int y, int h, Color bg)
{
    DrawRectangleRounded    ({(float)panel_x, (float)y, (float)PANEL_W, (float)h}, 0.10f, 6, bg);
    DrawRectangleRoundedLines({(float)panel_x, (float)y, (float)PANEL_W, (float)h}, 0.10f, 6, PANEL_BORDER);
}

// ── Pannello laterale completo ────────────────────────────────────────────────
void disegna_pannello_laterale()
{
    int py0 = board_offset_y;
    int cy  = py0;
    const int G = 10; // gap tra card

    // Titolo
    draw_card(cy, 54);
    DrawText("SCACCHIERA",       panel_x + 12, cy + 12, 18, TEXT_PRIMARY);
    DrawText("motore alfa-beta", panel_x + 12, cy + 36, 11, TEXT_DIM);
    cy += 54 + G;

    // Turno
    {
        bool isW = (turno == pezzi::bianco);
        Color dot = isW ? WHITE : Color{30, 30, 30, 255};
        draw_card(cy, 44);
        DrawCircle(panel_x + 24, cy + 22, 10, dot);
        DrawCircleLines(panel_x + 24, cy + 22, 10, TEXT_DIM);
        DrawText(isW ? "TURNO: BIANCO" : "TURNO: NERO",
                 panel_x + 42, cy + 15, 14, TEXT_PRIMARY);
        cy += 44 + G;
    }

    // Colore giocatore
    {
        draw_card(cy, 44);
        const char *lbl;
        if (bot_bianco)
            lbl = "MODALITA bot vs bot";
        else if (colore_giocatore == pezzi::bianco)
            lbl = "TU: BIANCO  |  BOT: NERO";
        else
            lbl = "TU: NERO   |  BOT: BIANCO";
        DrawText(lbl, panel_x + 12, cy + 15, 12,
                 bot_bianco ? ACCENT_GREEN : ACCENT_YELLOW);
        cy += 44 + G;
    }

    // Comandi
    {
        draw_card(cy, 128);
        DrawText("COMANDI", panel_x + 12, cy + 10, 12, TEXT_DIM);
        int dy = cy + 30;
        #define ROW(k, d, off) \
            DrawText(k, panel_x + 12,      dy + (off), 12, ACCENT_GREEN); \
            DrawText(d, panel_x + 12 + 70, dy + (off), 12, TEXT_DIM);
        ROW("A",        "bot vs bot on/off",  0)
        ROW("Ctrl+Z",   "annulla mossa",     20)
        ROW("Tasto dx", "evidenzia casa",    40)
        ROW("Clic sx",  "seleziona / muovi", 60)
        ROW("F11",      "fullscreen",        80)
        #undef ROW
        cy += 128 + G;
    }

    // Pulsante NUOVA PARTITA / CAMBIA COLORE
    {
        Rectangle btn = {(float)(panel_x + 8), (float)cy, (float)(PANEL_W - 16), 42};
        bool hover = CheckCollisionPointRec(GetMousePosition(), btn);
        Color bg = hover ? Color{100, 155, 65, 255} : Color{65, 100, 45, 255};
        DrawRectangleRounded(btn, 0.18f, 6, bg);
        DrawRectangleRoundedLines(btn, 0.18f, 6,
                                  hover ? ACCENT_GREEN : Color{80, 110, 55, 255});
        const char *btn_lbl = "NUOVA PARTITA / CAMBIA COLORE";
        int tlw = MeasureText(btn_lbl, 11);
        DrawText(btn_lbl, panel_x + 8 + ((PANEL_W - 16) - tlw) / 2, cy + 15, 11, WHITE);
        if (hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            menu_colore = true;
        cy += 42 + G;
    }

    // Pulsante SALVA PNG
    {
        Rectangle btn = {(float)(panel_x + 8), (float)cy, (float)(PANEL_W - 16), 42};
        bool hover = CheckCollisionPointRec(GetMousePosition(), btn);
        Color bg = hover ? Color{70, 110, 160, 255} : Color{45, 75, 115, 255};
        DrawRectangleRounded(btn, 0.18f, 6, bg);
        DrawRectangleRoundedLines(btn, 0.18f, 6,
                                  hover ? Color{100, 160, 230, 255} : Color{60, 95, 140, 255});
        const char *btn_lbl = "SALVA SCACCHIERA (PNG)";
        int tlw = MeasureText(btn_lbl, 11);
        DrawText(btn_lbl, panel_x + 8 + ((PANEL_W - 16) - tlw) / 2, cy + 15, 11, WHITE);
        if (hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Image screenshot = LoadImageFromScreen();
            Rectangle area = {
                (float)board_offset_x, (float)board_offset_y,
                (float)BOARD_PX,       (float)BOARD_PX
            };
            Image board_img = ImageFromImage(screenshot, area);
            char filename[64];
            TextCopy(filename, TextFormat("scacchiera_%d.png", (int)GetTime()));
            ExportImage(board_img, filename);
            UnloadImage(board_img);
            UnloadImage(screenshot);
        }
        cy += 42 + G;
    }

    // Pulsante ANNULLA MOSSA (1 indietro)
    {
        bool abilitato = !bot_bianco && storia_mosse.size() >= 1 && !matto && !draw;
        Rectangle btn = {(float)(panel_x + 8), (float)cy, (float)(PANEL_W - 16), 42};
        bool hover = abilitato && CheckCollisionPointRec(GetMousePosition(), btn);
        Color bg = abilitato
            ? (hover ? Color{160, 120, 45, 255} : Color{110, 82, 30, 255})
            : Color{55, 53, 50, 255};
        Color border = abilitato
            ? (hover ? ACCENT_YELLOW : Color{130, 100, 40, 255})
            : Color{65, 63, 60, 255};
        DrawRectangleRounded(btn, 0.18f, 6, bg);
        DrawRectangleRoundedLines(btn, 0.18f, 6, border);
        const char *btn_lbl = "< ANNULLA ULTIMA MOSSA";
        int tlw = MeasureText(btn_lbl, 11);
        DrawText(btn_lbl, panel_x + 8 + ((PANEL_W - 16) - tlw) / 2, cy + 15, 11,
                 abilitato ? WHITE : TEXT_DIM);
        if (hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (storia_mosse.size() >= 2)
            {
                annulla_mossa(b);
                annulla_mossa(b);
            }
            else
            {
                annulla_mossa(b);
            }
            matto       = false;
            draw        = false;
            selezione   = false;
            mossa_fatta = false;
        }
        cy += 42 + G;
    }

    // Pulsante ABBANDONA
    if (!matto && !draw)
    {
        Rectangle btn = {(float)(panel_x + 8), (float)cy, (float)(PANEL_W - 16), 42};
        bool hover = CheckCollisionPointRec(GetMousePosition(), btn);
        Color bg = hover ? Color{160, 45, 45, 255} : Color{110, 30, 30, 255};
        DrawRectangleRounded(btn, 0.18f, 6, bg);
        DrawRectangleRoundedLines(btn, 0.18f, 6,
                                  hover ? Color{220, 80, 80, 255} : Color{140, 50, 50, 255});
        const char *btn_lbl = "ABBANDONA";
        int tlw = MeasureText(btn_lbl, 13);
        DrawText(btn_lbl, panel_x + 8 + ((PANEL_W - 16) - tlw) / 2, cy + 14, 13, WHITE);
        if (hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            matto = true;   // mostra il banner "VINCE" come se l'avversario vincesse
        }
        cy += 42 + G;
    }

    // Statistiche
    disegna_statistiche();
    (void)cy;
}

// ── Overlay risultato ─────────────────────────────────────────────────────────
void disegna_overlay_risultato()
{
    int ox = board_offset_x, oy = board_offset_y;
    int fs = SQ >= 80 ? 52 : (SQ >= 60 ? 36 : 24);
    int banner_h = fs + 32;
    int banner_y = oy + BOARD_PX / 2 - banner_h / 2;
    if (matto) {
        DrawRectangle(ox, banner_y, BOARD_PX, banner_h, Fade(BLACK, 0.72f));
        const char *msg = (turno == pezzi::bianco) ? "VINCE IL NERO" : "VINCE IL BIANCO";
        int tw = MeasureText(msg, fs);
        DrawText(msg, ox + (BOARD_PX - tw) / 2, banner_y + (banner_h - fs) / 2, fs, ACCENT_GREEN);
    } else if (draw) {
        DrawRectangle(ox, banner_y, BOARD_PX, banner_h, Fade(BLACK, 0.72f));
        int tw = MeasureText("PAREGGIO", fs);
        DrawText("PAREGGIO", ox + (BOARD_PX - tw) / 2, banner_y + (banner_h - fs) / 2, fs, ACCENT_YELLOW);
    }
}

// ── Highlights board ──────────────────────────────────────────────────────────
void disegna_highlights_board()
{
    int ox = board_offset_x, oy = board_offset_y;

    if (mossaC >= 0 && mossaR >= 0) {
        int idx_da = mossaR * 8 + mossaC;
        DrawRectangle(ox + idx_to_vis_col(idx_da) * SQ,
                      oy + idx_to_vis_row(idx_da) * SQ, SQ, SQ, {205, 209, 90, 160});
    }
    if (mossaC_a >= 0 && mossaR_a >= 0) {
        int idx_a = mossaR_a * 8 + mossaC_a;
        DrawRectangle(ox + idx_to_vis_col(idx_a) * SQ,
                      oy + idx_to_vis_row(idx_a) * SQ, SQ, SQ, {205, 209, 90, 160});
    }

    if (selezione)
        DrawRectangle(ox + idx_to_vis_col(idx) * SQ,
                      oy + idx_to_vis_row(idx) * SQ, SQ, SQ, {246, 246, 105, 170});

    if (si_evidenzia)
        for (int i = 0; i < quante_evid; i++)
            DrawRectangle(ox + idx_to_vis_col(evidenziate[i]) * SQ,
                          oy + idx_to_vis_row(evidenziate[i]) * SQ,
                          SQ, SQ, {200, 70, 40, 130});
}

// ── Menu promozione ───────────────────────────────────────────────────────────
// Restituisce il tipo di pezzo scelto (pezzi::regina/torre/alfiere/cavallo)
// oppure 0 se l'utente non ha ancora scelto.
int disegna_menu_promozione(int turno_prom)
{
    int sw = GetScreenWidth(), sh = GetScreenHeight();

    // Sfondo semi-trasparente
    DrawRectangle(0, 0, sw, sh, {0, 0, 0, 160});

    // Finestra
    int pw = 480, ph = 220;
    int px = (sw - pw) / 2, py = (sh - ph) / 2;
    DrawRectangleRounded({(float)px, (float)py, (float)pw, (float)ph},
                         0.12f, 8, {40, 38, 35, 255});
    DrawRectangleRoundedLines({(float)px, (float)py, (float)pw, (float)ph},
                              0.12f, 8, {90, 88, 80, 255});

    const char *titolo = "PROMOZIONE - SCEGLI IL PEZZO";
    int tw = MeasureText(titolo, 18);
    DrawText(titolo, px + (pw - tw) / 2, py + 18, 18, TEXT_PRIMARY);

    struct OpzionePromozione {
        int tipo;
        const char *simbolo;
        const char *nome;
    };

    // Usiamo simboli Unicode standard dei pezzi bianchi/neri a seconda del turno
    bool is_white = (turno_prom == pezzi::bianco);
    OpzionePromozione opzioni[4] = {
        { pezzi::regina,  is_white ? "\xe2\x99\x9b" : "\xe2\x99\x9f", "REGINA"  },
        { pezzi::torre,   is_white ? "\xe2\x99\x9c" : "\xe2\x99\x9c", "TORRE"   },
        { pezzi::alfiere, is_white ? "\xe2\x99\x9d" : "\xe2\x99\x9d", "ALFIERE" },
        { pezzi::cavallo, is_white ? "\xe2\x99\x9e" : "\xe2\x99\x9e", "CAVALLO" },
    };

    int btn_w = 96, btn_h = 110;
    int total_w = 4 * btn_w + 3 * 10;
    int start_x = px + (pw - total_w) / 2;
    int btn_y   = py + 60;

    Vector2 mouse    = GetMousePosition();
    bool    cliccato = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

    for (int i = 0; i < 4; i++) {
        int bx = start_x + i * (btn_w + 10);
        Rectangle btn = {(float)bx, (float)btn_y, (float)btn_w, (float)btn_h};
        bool hover = CheckCollisionPointRec(mouse, btn);

        Color bg     = hover ? Color{80, 120, 60, 255} : Color{55, 53, 50, 255};
        Color border = hover ? ACCENT_GREEN : PANEL_BORDER;

        DrawRectangleRounded(btn, 0.16f, 6, bg);
        DrawRectangleRoundedLines(btn, 0.16f, 6, border);

        // Simbolo pezzo
        int isz = 38;
        int iw = MeasureText(opzioni[i].simbolo, isz);
        DrawText(opzioni[i].simbolo,
                 bx + (btn_w - iw) / 2,
                 btn_y + 14,
                 isz,
                 hover ? WHITE : TEXT_PRIMARY);

        // Nome
        int lsz = 10;
        int lw  = MeasureText(opzioni[i].nome, lsz);
        DrawText(opzioni[i].nome,
                 bx + (btn_w - lw) / 2,
                 btn_y + btn_h - 22,
                 lsz,
                 hover ? ACCENT_GREEN : TEXT_DIM);

        if (hover && cliccato)
            return opzioni[i].tipo;
    }

    return 0; // nessuna scelta ancora
}
void reset_partita()
{
    b = scacchiera();
    storia_mosse.clear();
    history.clear();
    turno           = pezzi::bianco;
    avversario      = pezzi::nero;
    matto           = false;
    draw            = false;
    selezione       = false;
    mossa           = false;
    promozione      = false;
    enpassant       = false;
    re_e1           = true;
    re_e8           = true;
    torre_a1        = true;
    torre_a8        = true;
    torre_h1        = true;
    torre_h8        = true;
    casa_re         = 60;
    idx_enpassant   = -1;
    mosse_possibili = 0;
    mossaC = mossaR = mossaC_a = mossaR_a = -1;
    si_evidenzia    = false;
    quante_evid     = 0;
    fifty_move      = 0;

    fen();

    for (int i = 0; i < 64; i++)
        if (b.casa[i] == (pezzi::re | pezzi::bianco)) { casa_re = i; break; }

    mossa_fatta = false;
}

// ── Menu selezione colore ─────────────────────────────────────────────────────
bool disegna_menu_colore()
{
    int sw = GetScreenWidth(), sh = GetScreenHeight();

    DrawRectangle(0, 0, sw, sh, {20, 18, 16, 230});

    int pw = 520, ph = 310;
    int px = (sw - pw) / 2, py = (sh - ph) / 2;
    DrawRectangleRounded({(float)px, (float)py, (float)pw, (float)ph},
                         0.10f, 8, {40, 38, 35, 255});
    DrawRectangleRoundedLines({(float)px, (float)py, (float)pw, (float)ph},
                              0.10f, 8, {90, 88, 80, 255});

    const char *titolo = "SCEGLI IL TUO COLORE";
    int tw = MeasureText(titolo, 22);
    DrawText(titolo, px + (pw - tw) / 2, py + 22, 22, TEXT_PRIMARY);

    int sw2 = MeasureText("Il bot giochera con il colore opposto", 13);
    DrawText("Il bot giochera con il colore opposto",
             px + (pw - sw2) / 2, py + 52, 13, TEXT_DIM);

    struct Bottone {
        Rectangle   r;
        const char *label;
        const char *icona;
        Color       bg;
        Color       hover_bg;
        Color       testo;
        int         scelta;
    };

    Bottone bottoni[3] = {
        { {(float)(px + 30),  (float)(py + 100), 130, 130},
          "BIANCO", "\xe2\x99\x99",
          {230, 230, 218, 255}, {255, 255, 240, 255}, {40, 40, 40, 255},
          pezzi::bianco },
        { {(float)(px + 195), (float)(py + 100), 130, 130},
          "NERO", "\xe2\x99\x9f",
          {52, 50, 46, 255}, {72, 70, 66, 255}, {230, 230, 218, 255},
          pezzi::nero },
        { {(float)(px + 360), (float)(py + 100), 130, 130},
          "CASUALE", "?",
          {65, 100, 45, 255}, {90, 140, 60, 255}, {230, 230, 218, 255},
          -1 },
    };

    Vector2 mouse    = GetMousePosition();
    bool    cliccato = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

    for (auto &bt : bottoni) {
        bool  hover = CheckCollisionPointRec(mouse, bt.r);
        Color bg    = hover ? bt.hover_bg : bt.bg;
        Color bordo = hover ? ACCENT_GREEN : Color{80, 78, 74, 255};

        DrawRectangleRounded(bt.r, 0.14f, 6, bg);
        DrawRectangleRoundedLines(bt.r, 0.14f, 6, bordo);

        int isz = 52;
        int iw  = MeasureText(bt.icona, isz);
        DrawText(bt.icona,
                 (int)(bt.r.x + (bt.r.width  - iw) / 2),
                 (int)(bt.r.y + 16),
                 isz, bt.testo);

        int lw = MeasureText(bt.label, 14);
        DrawText(bt.label,
                 (int)(bt.r.x + (bt.r.width  - lw) / 2),
                 (int)(bt.r.y + bt.r.height - 26),
                 14, bt.testo);

        if (hover && cliccato) {
            colore_giocatore = (bt.scelta == -1)
                ? ((GetRandomValue(0, 1) == 0) ? pezzi::bianco : pezzi::nero)
                : bt.scelta;
            bot_bianco = false;
            reset_partita();
            return false;
        }
    }

    const char *nota = "Premi  A  in partita per la modalita bot vs bot";
    int nw = MeasureText(nota, 12);
    DrawText(nota, px + (pw - nw) / 2, py + ph - 28, 12, TEXT_DIM);

    return true;
}
