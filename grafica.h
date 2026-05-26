#pragma once

#include "raylib.h"
#include "variabili.h"

extern Color case_bianche;
extern Color case_scure;
extern Color selezionata;

extern Texture2D pedone_bianco;
extern Texture2D pedone_nero;
extern Texture2D cavallo_bianco;
extern Texture2D cavallo_nero;
extern Texture2D alfiere_bianco;
extern Texture2D alfiere_nero;
extern Texture2D torre_bianca;
extern Texture2D torre_nera;
extern Texture2D regina_bianca;
extern Texture2D regina_nera;
extern Texture2D re_bianco;
extern Texture2D re_nero;
extern Texture2D pallino_legale;

void disegna_scacchiera(int righe, int colonne, int larghezza_case, int altezza_case, Color case_bianche, Color case_scure);
void disegna_pezzi(scacchiera &b, int righe, int colonne, int larghezza_case, int altezza_case, Texture2D re_bianco, Texture2D re_nero, Texture2D pedone_bianco, Texture2D pedone_nero, Texture2D cavallo_bianco, Texture2D cavallo_nero, Texture2D alfiere_bianco, Texture2D alfiere_nero, Texture2D torre_bianca, Texture2D torre_nera, Texture2D regina_bianca, Texture2D regina_nera);
void casa_selezionata(const int larghezza_case, const int altezza_case, scacchiera &b, int &col, int &riga, int &idx, int &pezzo, int mossa_possibile[], bool &selezione);
void promozione_input(scacchiera &b, bool &promozione, int &turno, int idx_promozione);
void muovi_selezionato(bool &promozione, bool &mossa_fatta, bool selezione, scacchiera &b, int &riga, int &col, int idx, int &pezzo, int mossa_possibile[], int &mosse_possibili, int &turno, int &avversario, bool &enpassant, int &idx_enpassant, bool re_e1, bool re_e8, bool torre_a1, bool torre_a8, bool torre_h1, bool torre_h8, bool check);
void inizializza_grafica();
void partita();
std::string fen_grafica();
void togli_evidenzia(int evidenziate[]);
bool torva_array(int evidenzia);
void disegna_eval(int eval);
