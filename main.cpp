#include <iostream>
#include <cstdlib>
#include "raylib.h"
#include "pezzi.h"
#include "scacchiera.h"
#include "variabili.h"
#include "grafica.h"
#include "statistiche.h"
#include "bot.h"
#include "V2grafica.h"
#include <string>

// ── Variabili globali dichiarate qui (extern in variabili.h) ──────────────────
int colore_giocatore = pezzi::bianco;
bool menu_colore = true;

// ─────────────────────────────────────────────────────────────────────────────

int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1200, 800, "Scacchiera");
    SetTargetFPS(60);
    InitAudioDevice();
    suono_move = LoadSound("audio/move-self.mp3");
    suono_promozione = LoadSound("audio/promotion.mp3");
    suono_capture = LoadSound("audio/capture.mp3");
    suono_scacco = LoadSound("audio/move-check.mp3");
    suono_arrocco = LoadSound("audio/castle.mp3");

    inizializza_grafica();
    init_magic_bitboards();

    while (!WindowShouldClose())
    {
        updateLayout();
        avversario = (turno == pezzi::bianco) ? pezzi::nero : pezzi::bianco;

        // ── Tastiera ─────────────────────────────────────────────────────────
        if (IsKeyPressed(KEY_F11) ||
            (IsKeyDown(KEY_LEFT_ALT) && IsKeyPressed(KEY_ENTER)))
            ToggleFullscreen();

        if (IsKeyPressed(KEY_A) && !menu_colore)
            bot_bianco = !bot_bianco;

        if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON) && !menu_colore)
        {
            Vector2 m = GetMousePosition();
            if (onBoard(m))
            {
                int vis_cc = (int)((m.x - board_offset_x) / SQ);
                int vis_rc = (int)((m.y - board_offset_y) / SQ);
                evidenzia = visual_to_idx(vis_rc, vis_cc);
                if (!torva_array(evidenzia))
                {
                    evidenziate[quante_evid++] = evidenzia;
                    si_evidenzia = true;
                }
            }
        }

        if (!bot_bianco && !menu_colore &&
            IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_Z))
        {
            annulla_mossa(b);
            annulla_mossa(b);
        }

        // ── Logica partita ────────────────────────────────────────────────────
        if (!menu_colore)
        {
            partita();
            avversario = (turno == pezzi::bianco) ? pezzi::nero : pezzi::bianco;

            bool bot_deve_muovere = bot_bianco || (turno != colore_giocatore);

            if (!promozione && !mossa_fatta && bot_deve_muovere)
            {
                autoMove();
                risultato_partita();
            }

            if (!promozione && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                Vector2 m = GetMousePosition();
                if (onBoard(m))
                {
                    muovi_selezionato(promozione, mossa_fatta, selezione, b, riga, col,
                                      idx, pezzo, mossa_possibile, mosse_possibili,
                                      turno, avversario, enpassant, idx_enpassant,
                                      re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8,
                                      check);
                    risultato_partita();
                }
            }

            if (!mossa_fatta && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                Vector2 m = GetMousePosition();
                if (onBoard(m))
                {
                    si_evidenzia = false;
                    togli_evidenzia(evidenziate);
                    casa_selezionata(larghezza_case, altezza_case, b, col, riga, idx,
                                     pezzo, mossa_possibile, selezione);
                    aggiorna_mosse = true;
                }
            }
        }

        // ── Disegno ───────────────────────────────────────────────────────────
        BeginDrawing();
        ClearBackground(BG_COLOR);

        if (menu)
        {
            stringa_fen = fen_grafica();
            menu = false;
            fen();
        }

        disegna_scacchiera(righe, colonne, larghezza_case, altezza_case,
                           case_bianche, case_scure);

        disegna_highlights_board();

        disegna_pezzi(b, righe, colonne, larghezza_case, altezza_case,
                      re_bianco, re_nero, pedone_bianco, pedone_nero,
                      cavallo_bianco, cavallo_nero, alfiere_bianco, alfiere_nero,
                      torre_bianca, torre_nera, regina_bianca, regina_nera);

        for (int i = 0; i < mosse_possibili; i++)
        {
            int vc = idx_to_vis_col(mossa_possibile[i]);
            int vr = idx_to_vis_row(mossa_possibile[i]);
            Rectangle src = {0, 0, (float)pallino_legale.width, (float)pallino_legale.height};
            Rectangle dst = {(float)(board_offset_x + vc * SQ),
                             (float)(board_offset_y + vr * SQ),
                             (float)SQ, (float)SQ};
            DrawTexturePro(pallino_legale, src, dst, {0, 0}, 0.0f, WHITE);
        }

        disegna_overlay_risultato();

        // ── Menu promozione ───────────────────────────────────────────────────
        if (promozione && !bot_bianco)
        {
            int turno_prom = (turno == pezzi::bianco) ? pezzi::bianco : pezzi::nero;
            int scelta = disegna_menu_promozione(turno_prom);
            if (scelta != 0) {
                b.casa[idx_promozione] = scelta | turno_prom;
                promozione  = false;
                turno = (turno == pezzi::bianco) ? pezzi::nero : pezzi::bianco;
            }
        }

        disegna_pannello_laterale();

        if (menu_colore)
            menu_colore = disegna_menu_colore();

        EndDrawing();
    }

    UnloadSound(suono_move);
    UnloadSound(suono_promozione);
    UnloadSound(suono_capture);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}

// g++ main.cpp scacchiera.cpp variabili.cpp grafica.cpp V2grafica.cpp bot.cpp autoMoveBot.cpp aperture.cpp statistiche.cpp libraylib.a -o main.exe -lopengl32 -lgdi32 -lwinmm
