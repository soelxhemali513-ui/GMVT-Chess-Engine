#include "scacchiera.h"
#include "variabili.h"
#include <cstdint>
#include <vector>
#include "raylib.h"

Sound suono_move;
Sound suono_promozione;
Sound suono_capture;
Sound suono_scacco;
Sound suono_arrocco;

bool selezione = false;
bool mossa = true;
bool check = false;
bool aggiorna_mosse = false;
bool matto = false;
bool enpassant = false;
bool promozione = false;
bool mossa_fatta = true;
bool re_e1 = true;
bool re_e8 = true;
bool torre_a1 = true;
bool torre_a8 = true;
bool torre_h1 = true;
bool torre_h8 = true;

// by default black is controlled by the bot; white remains human
bool bot_bianco = false;
int col;
int riga;
int idx;
int pezzo;
int mosse_possibili = 0;
int idx2;
int turno;
int idx_enpassant = -1;
int idx_promozione = -1;
int righe = 8;
int colonne = 8;
const int larghezza_case = 800 / righe;
const int altezza_case = 800 / colonne;
int mossa_possibile[64];
int casa_re = 60;
int avversario;
int prom = 0;
scacchiera b;
bool menu = true;
std::string stringa_fen;
int fifty_move = 0;
bool draw = false;
bool ha_abbandonato = false;
bool motore_in_ricerca = false;
long long nodes_searched = 0;
int nodes_per_second = 0;
int profondita_raggiunta = 0;
int tempo_ultima_mossa_ms = 0;
std::vector<uint64_t> history;
std::vector<StatoMossa> storia_mosse;
int mossaC = -1;
int mossaR = -1;
int mossaC_a = -1;
int mossaR_a = -1;
bool si_evidenzia = false;
int evidenzia = -1;
int quante_evid = 0;
int evidenziate[64];
