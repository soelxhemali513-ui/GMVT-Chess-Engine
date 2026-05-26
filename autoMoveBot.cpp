#include <cstdlib>
#include <iostream>
#include <ctime>
#include "variabili.h"
#include "scacchiera.h"
#include "pezzi.h"
#include "bot.h"
#include <utility>

void autoMove() {
    if (mossa_fatta) return;

    std::pair<int,int> mossa_scelta = valuta_mossa();

    if (mossa_scelta.first != -1 && mossa_scelta.second != -1) {
        esegui_mossa(b, mossa_scelta.first, mossa_scelta.second, matto);
        mossa_fatta = true;
        selezione   = false;

        if (promozione) {
            int pezzo_scelto = pezzo_promozione_scelto;
            if (pezzo_scelto == 0) {
                pezzo_scelto = scegli_promozione(b, idx_promozione, turno);
            }
            b.casa[idx_promozione] = pezzo_scelto | turno;
            promozione = false;
            turno = (turno == pezzi::bianco) ? pezzi::nero : pezzi::bianco;
        }
    } else if (scacco_al_re(b, turno, avversario, casa_re, enpassant, idx_enpassant,
                            re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8)) {
        matto = scacco_matto(turno, avversario, b);
        if (matto) selezione = false;
    }
}
