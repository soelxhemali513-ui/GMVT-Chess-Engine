#include "scacchiera.h"
#include "raylib.h"
#include "variabili.h"
#include "grafica.h"
#include <string>

// ── Palette ────────────────────────────────────────────────────────────────────
Color case_bianche;
Color case_scure;
Color selezionata;

Texture2D pedone_bianco;
Texture2D pedone_nero;
Texture2D cavallo_bianco;
Texture2D cavallo_nero;
Texture2D alfiere_bianco;
Texture2D alfiere_nero;
Texture2D torre_bianca;
Texture2D torre_nera;
Texture2D regina_bianca;
Texture2D regina_nera;
Texture2D re_bianco;
Texture2D re_nero;
Texture2D pallino_legale;

// ── Offset board e dimensione casella (da V2grafica) ─────────────────────────
extern int board_offset_x;
extern int board_offset_y;
extern int SQ;

void partita()
{
    if (mossa == false)
    {
        pezzo = 0;
        idx = -1;
        mosse_possibili = 0;
        selezione = false;
        mossa = true;
    }
    if (!promozione && selezione && aggiorna_mosse)
    {
        b.updateBitboards();
        mosse_possibili = 0;
        mosse_legali(b, casa_re, avversario, turno, mossa_possibile, mosse_possibili,
                     riga, col, idx, pezzo, matto, enpassant, idx_enpassant,
                     re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8);
        aggiorna_mosse = false;
    }
    if (promozione)
        promozione_input(b, promozione, turno, idx_promozione);
}

void inizializza_grafica()
{
    // ── Colori originali del primo progetto ───────────────────────────────────
    case_bianche = {237, 214, 176, 255};
    case_scure = {155, 88, 64, 255};

    pedone_bianco = LoadTexture("pezzi/wp.png");
    pedone_nero = LoadTexture("pezzi/bp.png");
    cavallo_bianco = LoadTexture("pezzi/wn.png");
    cavallo_nero = LoadTexture("pezzi/bn.png");
    alfiere_bianco = LoadTexture("pezzi/wb.png");
    alfiere_nero = LoadTexture("pezzi/bb.png");
    torre_bianca = LoadTexture("pezzi/wr.png");
    torre_nera = LoadTexture("pezzi/br.png");
    regina_bianca = LoadTexture("pezzi/wq.png");
    regina_nera = LoadTexture("pezzi/bq.png");
    re_bianco = LoadTexture("pezzi/wk.png");
    re_nero = LoadTexture("pezzi/bk.png");
    pallino_legale = LoadTexture("pezzi/pallino_legale.png");
}

void promozione_input(scacchiera &/*b*/, bool &/*promozione*/, int &/*turno*/, int /*idx_promozione*/)
{
    // Gestione promozione spostata nel menu grafico (disegna_menu_promozione)
}

// ── Scacchiera con coordinate, usa board_offset ───────────────────────────────
void disegna_scacchiera(int, int, int, int, Color case_bianche, Color case_scure)
{
    int sq = SQ;
    int ox = board_offset_x, oy = board_offset_y;
    bool flipped = (colore_giocatore == pezzi::nero && !bot_bianco);

    for (int i = 0; i < 8; i++)
        for (int c = 0; c < 8; c++)
        {
            Color color = ((i + c) % 2 == 0) ? case_bianche : case_scure;
            DrawRectangle(ox + c * sq, oy + i * sq, sq, sq, color);
        }

    Color label_light = {155, 88, 64, 200};
    Color label_dark = {237, 214, 176, 200};
    int fs = sq / 9 < 8 ? 8 : sq / 9; // font proporzionale

    for (int c = 0; c < 8; c++)
    {
        bool onLight = ((7 + c) % 2 == 0);
        char buf[2] = {(char)(flipped ? ('h' - c) : ('a' + c)), 0};
        DrawText(buf, ox + c * sq + sq - fs - 2, oy + 7 * sq + sq - fs - 2, fs,
                 onLight ? label_light : label_dark);
    }
    for (int i = 0; i < 8; i++)
    {
        bool onLight = (i % 2 == 0);
        char buf[2] = {(char)(flipped ? ('1' + i) : ('8' - i)), 0};
        DrawText(buf, ox + 3, oy + i * sq + 3, fs,
                 onLight ? label_light : label_dark);
    }
}

// ── Pezzi con board_offset ────────────────────────────────────────────────────
void disegna_pezzi(scacchiera &b, int righe, int colonne, int, int, Texture2D re_bianco, Texture2D re_nero, Texture2D pedone_bianco, Texture2D pedone_nero, Texture2D cavallo_bianco, Texture2D cavallo_nero, Texture2D alfiere_bianco, Texture2D alfiere_nero, Texture2D torre_bianca, Texture2D torre_nera, Texture2D regina_bianca, Texture2D regina_nera)
{
    int ox = board_offset_x, oy = board_offset_y;
    int maschera = 7;
    bool flipped = (colore_giocatore == pezzi::nero && !bot_bianco);
    for (int cell = 0; cell < 64; cell++)
    {
        int p = b.casa[cell];
        int tipo = p & maschera;
        bool bia = (p & pezzi::bianco) != 0;
        Texture2D *tex = nullptr;
        if (tipo == pezzi::re)
            tex = bia ? &re_bianco : &re_nero;
        else if (tipo == pezzi::pedone)
            tex = bia ? &pedone_bianco : &pedone_nero;
        else if (tipo == pezzi::cavallo)
            tex = bia ? &cavallo_bianco : &cavallo_nero;
        else if (tipo == pezzi::alfiere)
            tex = bia ? &alfiere_bianco : &alfiere_nero;
        else if (tipo == pezzi::regina)
            tex = bia ? &regina_bianca : &regina_nera;
        else if (tipo == pezzi::torre)
            tex = bia ? &torre_bianca : &torre_nera;
        if (tex)
        {
            int vis_c = flipped ? (7 - cell % 8) : (cell % 8);
            int vis_r = flipped ? (7 - cell / 8) : (cell / 8);
            Rectangle src = {0, 0, (float)tex->width, (float)tex->height};
            Rectangle dst = {(float)(ox + vis_c * SQ), (float)(oy + vis_r * SQ),
                             (float)SQ, (float)SQ};
            DrawTexturePro(*tex, src, dst, {0, 0}, 0.0f, WHITE);
        }
    }
}

// ── Input mouse: converte coordinate schermo → casa ───────────────────────────
void casa_selezionata(const int, const int, scacchiera &b, int &col, int &riga, int &idx, int &pezzo, int mossa_possibile[], bool &selezione)
{
    Vector2 mouse = GetMousePosition();
    int vis_col = (int)((mouse.x - board_offset_x) / SQ);
    int vis_riga = (int)((mouse.y - board_offset_y) / SQ);
    if (vis_riga >= 0 && vis_riga < 8 && vis_col >= 0 && vis_col < 8)
    {
        bool flipped = (colore_giocatore == pezzi::nero && !bot_bianco);
        col = flipped ? (7 - vis_col) : vis_col;
        riga = flipped ? (7 - vis_riga) : vis_riga;
        idx = riga * 8 + col;
        pezzo = b.casa[idx];
        for (int i = 0; i < 27; i++)
            mossa_possibile[i] = -1;
        mosse_possibili = 0;
        selezione = true;
    }
}

void muovi_selezionato(bool &promozione, bool &mossa_fatta, bool selezione, scacchiera &b, int &riga, int &col, int idx, int &pezzo, int mossa_possibile[], int &mosse_possibili, int &turno, int &avversario, bool &enpassant, int &idx_enpassant, bool re_e1, bool re_e8, bool torre_a1, bool torre_a8, bool torre_h1, bool torre_h8, bool check)
{
    mossa_fatta = false;
    if (!selezione)
        return;
    Vector2 mouse = GetMousePosition();
    int vis_col_click = (int)((mouse.x - board_offset_x) / SQ);
    int vis_riga_click = (int)((mouse.y - board_offset_y) / SQ);
    if (vis_riga_click >= 0 && vis_riga_click < 8 && vis_col_click >= 0 && vis_col_click < 8)
    {
        bool flipped = (colore_giocatore == pezzi::nero && !bot_bianco);
        int col_click = flipped ? (7 - vis_col_click) : vis_col_click;
        int riga_click = flipped ? (7 - vis_riga_click) : vis_riga_click;
        int idx2 = riga_click * 8 + col_click;
        b.updateBitboards();
        mosse_legali(b, casa_re, avversario, turno, mossa_possibile, mosse_possibili,
                     riga, col, idx, pezzo, matto, enpassant, idx_enpassant,
                     re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8);
        for (int i = 0; i < mosse_possibili; i++)
        {
            if (idx2 == mossa_possibile[i])
            {
                esegui_mossa(b, idx, idx2, matto);
                mossa_fatta = true;
                selezione = false;
                break;
            }
        }
    }
}

// ── Schermata FEN ─────────────────────────────────────────────────────────────
std::string fen_grafica()
{
    const std::string FEN_DEFAULT = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR wKQkq";
    std::string fen = "";
    while (!WindowShouldClose())
    {
        int tasto = GetCharPressed();
        while (tasto > 0)
        {
            if (tasto >= 32 && tasto <= 126)
                fen += (char)tasto;
            tasto = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !fen.empty())
            fen.pop_back();
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_V))
        {
            const char *cb = GetClipboardText();
            if (cb)
                fen += cb;
        }
        if (IsKeyPressed(KEY_ENTER))
            return fen.empty() ? FEN_DEFAULT : fen;

        int w = GetScreenWidth(), h = GetScreenHeight();
        int bw = 800, bh = 80;
        int bx = (w - bw) / 2, by = (h - bh) / 2;
        BeginDrawing();
        ClearBackground({48, 46, 43, 255});
        DrawRectangleRounded({(float)bx, (float)by, (float)bw, (float)bh}, 0.12f, 6, {55, 53, 50, 255});
        DrawRectangleRoundedLines({(float)bx, (float)by, (float)bw, (float)bh}, 0.12f, 6, {90, 90, 85, 255});
        DrawText("Inserisci FEN (INVIO per confermare):", bx + 20, by + 10, 18, {180, 180, 170, 255});
        DrawText(fen.empty() ? "posizione standard..." : fen.c_str(), bx + 20, by + 38, 16, {205, 209, 90, 255});
        EndDrawing();
    }
    return FEN_DEFAULT;
}

void evidenzia_casa(bool) {}
void togli_evidenzia(int evidenziate[])
{
    for (int i = 0; i < 64; i++)
        evidenziate[i] = -1;
    quante_evid = 0;
}
bool torva_array(int evidenzia)
{
    for (int i = 0; i < quante_evid; i++)
        if (evidenziate[i] == evidenzia)
            return true;
    return false;
}
void disegna_eval(int) {}
