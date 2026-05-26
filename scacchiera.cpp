#include "scacchiera.h"
#include "raylib.h"
#include "variabili.h"
#include "pezzi.h"
#include <cstdlib>
#include <iostream>
#include <string>
#include <cstdint>
#include <vector>
#include <cstring>
using namespace std;

EntrataMagica torri[64];
EntrataMagica alfieri[64];

static const uint64_t MAGICI_TORRE[64] = {
    0x0080002040005d80ULL, 0x0040004010002000ULL, 0x0880100084200009ULL,
    0x0880100004800800ULL, 0x0880080080040082ULL, 0x4080020080040001ULL,
    0xb18000800a000100ULL, 0x0200012145020094ULL, 0x0031800121804000ULL,
    0x0200404010002000ULL, 0x0010802000801001ULL, 0x0002801000080080ULL,
    0x0001800401080082ULL, 0x0206001200041008ULL, 0x2801000402000100ULL,
    0x0002001400488122ULL, 0x0000208000804002ULL, 0x0040002010002800ULL,
    0x2829010040200010ULL, 0x8010004040080400ULL, 0x4288808008000400ULL,
    0x0516008100800400ULL, 0x0800840001081002ULL, 0x4200420001008044ULL,
    0x0800822380024002ULL, 0x0400400280200080ULL, 0x0008200100401104ULL,
    0x0222081200204200ULL, 0x0020040080800800ULL, 0x00a2040080020080ULL,
    0x0000260400d01908ULL, 0x0008806200078104ULL, 0x00c0004281800022ULL,
    0x0040002185004700ULL, 0x0000100084802000ULL, 0x0000800802801000ULL,
    0x0001002803001004ULL, 0x040200502e000448ULL, 0x1020080184000230ULL,
    0x0041004402000081ULL, 0x4000400080018028ULL, 0x0000200050004000ULL,
    0x0202410020030010ULL, 0x4200120008420020ULL, 0x5004050008010010ULL,
    0x2404008002008004ULL, 0x0000010208040010ULL, 0x1002006894020001ULL,
    0x0800804210210200ULL, 0xa000401000200040ULL, 0x0b02200011004300ULL,
    0x1100880080100480ULL, 0x00228c5118010100ULL, 0x0200800400020080ULL,
    0x4002008801040200ULL, 0x000c004428910200ULL, 0x0000428811002202ULL,
    0x8000400012208701ULL, 0x0d00400900200011ULL, 0x001108d000442101ULL,
    0x0022003824706092ULL, 0x1c01002208240039ULL, 0x0000302081080204ULL,
    0x0042002044008102ULL};

static const uint64_t MAGICI_ALFIERE[64] = {
    0x1582101503030200ULL, 0x000202920c010808ULL, 0x0008860442008400ULL,
    0x0044040088000004ULL, 0x0001104084000064ULL, 0x2202080208042089ULL,
    0x0d02020202400880ULL, 0x0102028441282011ULL, 0x0000052002140900ULL,
    0x4020210810950940ULL, 0x00a0040800811d01ULL, 0x1010190401038000ULL,
    0x0051020210000000ULL, 0x0000010108420000ULL, 0x0010440486905000ULL,
    0x0030502202300480ULL, 0x0840002088810142ULL, 0x000208041842041cULL,
    0x2004201204220200ULL, 0x0020200a02004400ULL, 0x0004018210220000ULL,
    0x4008a00202842020ULL, 0x8020884412013080ULL, 0xc180200282011041ULL,
    0xa0032080c8481012ULL, 0x0001085004101400ULL, 0x00c8020001020208ULL,
    0x1001004024004200ULL, 0x6001001001004000ULL, 0xb044050008b00210ULL,
    0x1519040201040140ULL, 0x0000802048820800ULL, 0x1030440401a0a800ULL,
    0x0040900920100210ULL, 0x0104145000480080ULL, 0x9000020080080080ULL,
    0x240c008208040100ULL, 0x0180a80040920100ULL, 0x0002840406084200ULL,
    0x0088c4108040c201ULL, 0x0042080308214018ULL, 0x9040451820100801ULL,
    0x9012022208000100ULL, 0x4000202011002804ULL, 0x0080220204100a00ULL,
    0x0001200080810102ULL, 0x0008010800800218ULL, 0x2081420210484200ULL,
    0x0804088c100a9540ULL, 0x0000420094a00000ULL, 0x000040c200f00004ULL,
    0x000c408084040004ULL, 0x0000440450440101ULL, 0x120450a2100100a4ULL,
    0x4604200801012040ULL, 0x00901c8800982001ULL, 0x0022218208394000ULL,
    0x0002082202022000ULL, 0x0800140300a80400ULL, 0x000200080a421208ULL,
    0x2004002004050400ULL, 0x2200002002024208ULL, 0x00022084102a0850ULL,
    0x00100208b4058a00ULL};

uint64_t maschera_torre(int casella)
{
    uint64_t mask = 0;
    int r = casella / 8; // riga nel tuo schema (0=alto, 7=basso)
    int c = casella % 8; // colonna (0=sinistra, 7=destra)

    // verso l'alto (riga decresce): escludi riga 0 = bordo
    for (int i = r - 1; i >= 1; i--)
        mask |= (1ULL << (i * 8 + c));

    // verso il basso (riga cresce): escludi riga 7 = bordo
    for (int i = r + 1; i <= 6; i++)
        mask |= (1ULL << (i * 8 + c));

    // verso sinistra (col decresce): escludi col 0 = bordo
    for (int i = c - 1; i >= 1; i--)
        mask |= (1ULL << (r * 8 + i));

    // verso destra (col cresce): escludi col 7 = bordo
    for (int i = c + 1; i <= 6; i++)
        mask |= (1ULL << (r * 8 + i));

    return mask;
}

uint64_t maschera_alfiere(int casella)
{
    uint64_t mask = 0;
    int r = casella / 8;
    int c = casella % 8;

    // diagonale su-destra
    for (int i = r - 1, j = c + 1; i >= 1 && j <= 6; i--, j++)
        mask |= (1ULL << (i * 8 + j));

    // diagonale su-sinistra
    for (int i = r - 1, j = c - 1; i >= 1 && j >= 1; i--, j--)
        mask |= (1ULL << (i * 8 + j));

    // diagonale giù-destra
    for (int i = r + 1, j = c + 1; i <= 6 && j <= 6; i++, j++)
        mask |= (1ULL << (i * 8 + j));

    // diagonale giù-sinistra
    for (int i = r + 1, j = c - 1; i <= 6 && j >= 1; i++, j--)
        mask |= (1ULL << (i * 8 + j));

    return mask;
}

static uint64_t mosse_torre_lente(int casella, uint64_t blockers)
{
    uint64_t result = 0;
    int r = casella / 8;
    int c = casella % 8;

    // verso l'alto
    for (int i = r - 1; i >= 0; i--)
    {
        uint64_t bit = 1ULL << (i * 8 + c);
        result |= bit;
        if (blockers & bit)
            break;
    }
    // verso il basso
    for (int i = r + 1; i <= 7; i++)
    {
        uint64_t bit = 1ULL << (i * 8 + c);
        result |= bit;
        if (blockers & bit)
            break;
    }
    // verso sinistra
    for (int i = c - 1; i >= 0; i--)
    {
        uint64_t bit = 1ULL << (r * 8 + i);
        result |= bit;
        if (blockers & bit)
            break;
    }
    // verso destra
    for (int i = c + 1; i <= 7; i++)
    {
        uint64_t bit = 1ULL << (r * 8 + i);
        result |= bit;
        if (blockers & bit)
            break;
    }

    return result;
}

static uint64_t mosse_alfiere_lente(int casella, uint64_t blockers)
{
    uint64_t result = 0;
    int r = casella / 8;
    int c = casella % 8;

    // su-sinistra
    for (int i = r - 1, j = c - 1; i >= 0 && j >= 0; i--, j--)
    {
        uint64_t bit = 1ULL << (i * 8 + j);
        result |= bit;
        if (blockers & bit)
            break;
    }
    // su-destra
    for (int i = r - 1, j = c + 1; i >= 0 && j <= 7; i--, j++)
    {
        uint64_t bit = 1ULL << (i * 8 + j);
        result |= bit;
        if (blockers & bit)
            break;
    }
    // giù-sinistra
    for (int i = r + 1, j = c - 1; i <= 7 && j >= 0; i++, j--)
    {
        uint64_t bit = 1ULL << (i * 8 + j);
        result |= bit;
        if (blockers & bit)
            break;
    }
    // giù-destra
    for (int i = r + 1, j = c + 1; i <= 7 && j <= 7; i++, j++)
    {
        uint64_t bit = 1ULL << (i * 8 + j);
        result |= bit;
        if (blockers & bit)
            break;
    }

    return result;
}

void init_magic_bitboards()
{
    for (int sq = 0; sq < 64; sq++)
    {

        // ── TORRE ────────────────────────────────────────────────
        {
            EntrataMagica &e = torri[sq];
            e.maschera = maschera_torre(sq);
            e.magico = MAGICI_TORRE[sq];
            e.shift = 64 - __builtin_popcountll(e.maschera);

            // azzera la tabella
            memset(e.tabella, 0, sizeof(e.tabella));

            // itera su tutti i 2^N subset della maschera (Carry-Ripple, include s=0)
            uint64_t s = e.maschera;
            do
            {
                int idx = (int)((s * e.magico) >> e.shift);
                e.tabella[idx] = mosse_torre_lente(sq, s);
                s = (s - 1) & e.maschera; // prossimo subset in ordine decrescente
            } while (s != e.maschera);
            // visita s=0 (board vuota) esplicitamente — l'iterazione si ferma prima
            {
                int idx = (int)((0ULL * e.magico) >> e.shift);
                e.tabella[idx] = mosse_torre_lente(sq, 0ULL);
            }
        }

        // ── ALFIERE ──────────────────────────────────────────────
        {
            EntrataMagica &e = alfieri[sq];
            e.maschera = maschera_alfiere(sq);
            e.magico = MAGICI_ALFIERE[sq];
            e.shift = 64 - __builtin_popcountll(e.maschera);

            memset(e.tabella, 0, sizeof(e.tabella));

            // itera su tutti i 2^N subset della maschera (Carry-Ripple, include s=0)
            uint64_t s = e.maschera;
            do
            {
                int idx = (int)((s * e.magico) >> e.shift);
                e.tabella[idx] = mosse_alfiere_lente(sq, s);
                s = (s - 1) & e.maschera;
            } while (s != e.maschera);
            // visita s=0 (board vuota) esplicitamente
            {
                int idx = (int)((0ULL * e.magico) >> e.shift);
                e.tabella[idx] = mosse_alfiere_lente(sq, 0ULL);
            }
        }
    }
}

uint64_t mosse_torre_magic(int casella, uint64_t occupancy)
{
    EntrataMagica &e = torri[casella];
    uint64_t subset = occupancy & e.maschera;
    int idx = (int)((subset * e.magico) >> e.shift);
    return e.tabella[idx];
}

uint64_t mosse_alfiere_magic(int casella, uint64_t occupancy)
{
    EntrataMagica &e = alfieri[casella];
    uint64_t subset = occupancy & e.maschera;
    int idx = (int)((subset * e.magico) >> e.shift);
    return e.tabella[idx];
}

static const uint64_t mosse_cavallo[64] = {
    0x0000000000020400ULL,
    0x0000000000050800ULL,
    0x00000000000A1100ULL,
    0x0000000000142200ULL,
    0x0000000000284400ULL,
    0x0000000000508800ULL,
    0x0000000000A01000ULL,
    0x0000000000402000ULL,
    0x0000000002040004ULL,
    0x0000000005080008ULL,
    0x000000000A110011ULL,
    0x0000000014220022ULL,
    0x0000000028440044ULL,
    0x0000000050880088ULL,
    0x00000000A0100010ULL,
    0x0000000040200020ULL,
    0x0000000204000402ULL,
    0x0000000508000805ULL,
    0x0000000A1100110AULL,
    0x0000001422002214ULL,
    0x0000002844004428ULL,
    0x0000005088008850ULL,
    0x000000A0100010A0ULL,
    0x0000004020002040ULL,
    0x0000020400040200ULL,
    0x0000050800080500ULL,
    0x00000A1100110A00ULL,
    0x0000142200221400ULL,
    0x0000284400442800ULL,
    0x0000508800885000ULL,
    0x0000A0100010A000ULL,
    0x0000402000204000ULL,
    0x0002040004020000ULL,
    0x0005080008050000ULL,
    0x000A1100110A0000ULL,
    0x0014220022140000ULL,
    0x0028440044280000ULL,
    0x0050880088500000ULL,
    0x00A0100010A00000ULL,
    0x0040200020400000ULL,
    0x0204000402000000ULL,
    0x0508000805000000ULL,
    0x0A1100110A000000ULL,
    0x1422002214000000ULL,
    0x2844004428000000ULL,
    0x5088008850000000ULL,
    0xA0100010A0000000ULL,
    0x4020002040000000ULL,
    0x0400040200000000ULL,
    0x0800080500000000ULL,
    0x1100110A00000000ULL,
    0x2200221400000000ULL,
    0x4400442800000000ULL,
    0x8800885000000000ULL,
    0x100010A000000000ULL,
    0x2000204000000000ULL,
    0x0004020000000000ULL,
    0x0008050000000000ULL,
    0x00110A0000000000ULL,
    0x0022140000000000ULL,
    0x0044280000000000ULL,
    0x0088500000000000ULL,
    0x0010A00000000000ULL,
    0x0020400000000000ULL,
};

scacchiera::scacchiera()
{
    for (int i = 0; i < 64; i++)
        casa[i] = pezzi::vuoto;
    for (int i = 0; i < 12; i++)
        bitboard_pieces[i] = 0ULL;
    occupancies[0] = occupancies[1] = occupancies[2] = 0ULL;
}

int scacchiera::pieceIndex(int p)
{
    if (p == pezzi::vuoto)
        return -1;
    int type = p & 7;
    int color = ((p & 24) == pezzi::nero) ? 1 : 0;
    return color * 6 + (type - 1);
}

void scacchiera::updateBitboards()
{
    for (int i = 0; i < 12; i++)
        bitboard_pieces[i] = 0ULL;
    occupancies[0] = occupancies[1] = occupancies[2] = 0ULL;
    for (int i = 0; i < 64; i++)
    {
        int p = casa[i];
        int idx = pieceIndex(p);
        if (idx >= 0)
        {
            bitboard_pieces[idx] |= (1ULL << i);
        }
    }
    for (int i = 0; i < 6; i++)
        occupancies[0] |= bitboard_pieces[i];
    for (int i = 6; i < 12; i++)
        occupancies[1] |= bitboard_pieces[i];
    occupancies[2] = occupancies[0] | occupancies[1];
}
void fen()
{
    bool colore = false;
    bool spazio = false;
    int casella = 0;
    for (int i = 0; i < stringa_fen.length(); i++)
    {
        if (casella < 64)
        {
            switch (stringa_fen[i])
            {
            case 'K':
                b.casa[casella] = pezzi::re | pezzi::bianco;
                casella++;
                break;
            case 'Q':
                b.casa[casella] = pezzi::regina | pezzi::bianco;
                casella++;
                break;
            case 'R':
                b.casa[casella] = pezzi::torre | pezzi::bianco;
                casella++;
                break;
            case 'B':
                b.casa[casella] = pezzi::alfiere | pezzi::bianco;
                casella++;
                break;
            case 'N':
                b.casa[casella] = pezzi::cavallo | pezzi::bianco;
                casella++;
                break;
            case 'P':
                b.casa[casella] = pezzi::pedone | pezzi::bianco;
                casella++;
                break;
            case 'k':
                b.casa[casella] = pezzi::re | pezzi::nero;
                casella++;
                break;
            case 'q':
                b.casa[casella] = pezzi::regina | pezzi::nero;
                casella++;
                break;
            case 'r':
                b.casa[casella] = pezzi::torre | pezzi::nero;
                casella++;
                break;
            case 'b':
                b.casa[casella] = pezzi::alfiere | pezzi::nero;
                casella++;
                break;
            case 'n':
                b.casa[casella] = pezzi::cavallo | pezzi::nero;
                casella++;
                break;
            case 'p':
                b.casa[casella] = pezzi::pedone | pezzi::nero;
                casella++;
                break;
            case '1':
                b.casa[casella] = pezzi::vuoto;
                casella++;
                break;
            case '2':
                for (int i = 0; i < 2; i++)
                {
                    b.casa[casella] = pezzi::vuoto;
                    casella++;
                }
                break;
            case '3':
                for (int i = 0; i < 3; i++)
                {
                    b.casa[casella] = pezzi::vuoto;
                    casella++;
                }
                break;
            case '4':
                for (int i = 0; i < 4; i++)
                {
                    b.casa[casella] = pezzi::vuoto;
                    casella++;
                }
                break;
            case '5':
                for (int i = 0; i < 5; i++)
                {
                    b.casa[casella] = pezzi::vuoto;
                    casella++;
                }
                break;
            case '6':
                for (int i = 0; i < 6; i++)
                {
                    b.casa[casella] = pezzi::vuoto;
                    casella++;
                }
                break;
            case '7':
                for (int i = 0; i < 7; i++)
                {
                    b.casa[casella] = pezzi::vuoto;
                    casella++;
                }
                break;
            case '8':
                for (int i = 0; i < 8; i++)
                {
                    b.casa[casella] = pezzi::vuoto;
                    casella++;
                }
                break;
            }
        }
        if (stringa_fen[i] == ' ' && !spazio)
        {
            spazio = true;
        }
        if (spazio)
        {
            if (colore == false)
            {
                switch (stringa_fen[i])
                {
                case 'w':
                    turno = pezzi::bianco;
                    colore = true;
                    break;
                case 'b':
                    turno = pezzi::nero;
                    colore = true;
                    break;
                }
            }
            if (colore == true)
            {
                switch (stringa_fen[i])
                {
                case 'K':
                    torre_h1 = true;
                    re_e1 = true;
                    break;
                case 'Q':
                    torre_a1 = true;
                    re_e1 = true;
                    break;
                case 'k':
                    torre_h8 = true;
                    re_e8 = true;
                    break;
                case 'q':
                    torre_a8 = true;
                    re_e8 = true;
                    break;
                case '-':
                    break;
                }
                if (stringa_fen[i] >= 'a' && stringa_fen[i] <= 'h')
                {
                    idx_enpassant = notazione_idx(i);
                    i += 2;
                }
            }
        }
    }
    b.updateBitboards();
}
// manca mosse da fine partita

void tutte_mosse(scacchiera &b, int &riga, int &col, int idx, int &pezzo, int mossa_possibile[], int &mosse_possibili, int &turno, int &avversario, bool &enpassant, int &idx_enpassant, bool re_e1, bool re_e8, bool torre_a1, bool torre_a8, bool torre_h1, bool torre_h8, int casa_re)
{
    mosse_possibili = 0;
    int mossa_possibile_pin[64];
    int mosse_possibili_pin = 0;
    int nuova_riga, nuova_colonna;
    for (int i = 0; i < 64; i++)
    {
        mossa_possibile_pin[i] = -1;
    }
    // mosse legali pedone
    if (pezzo == (pezzi::pedone | turno))
    {
        int direzione;
        int riga_iniziale;
        int riga_enpassant;
        int riga_finale;
        if (turno == pezzi::bianco)
        {
            direzione = -8;
            riga_iniziale = 6;
            riga_enpassant = 3;
            riga_finale = 0;
        }
        else
        {
            direzione = 8;
            riga_iniziale = 1;
            riga_finale = 7;
            riga_enpassant = 4;
        }
        bool bloccato = true;
        // mossa avanti -- bounds check PRIMA dell'accesso all'array
        {
            int dest_avanti = idx + direzione;
            if (dest_avanti >= 0 && dest_avanti < 64 && !(b.casa[dest_avanti] & turno) && !(b.casa[dest_avanti] & avversario))
            {
                mossa_possibile_pin[mosse_possibili_pin++] = dest_avanti;
                bloccato = false;
            }
        }
        // cattura a sinistra
        {
            int dest_sx = idx + direzione - 1;
            if (col != 0 && dest_sx >= 0 && dest_sx < 64 && b.casa[dest_sx] != pezzi::vuoto && (b.casa[dest_sx] & avversario))
            {
                mossa_possibile_pin[mosse_possibili_pin++] = dest_sx;
            }
        }
        // cattura a destra
        {
            int dest_dx = idx + direzione + 1;
            if (col != 7 && dest_dx >= 0 && dest_dx < 64 && b.casa[dest_dx] != pezzi::vuoto && (b.casa[dest_dx] & avversario))
            {
                mossa_possibile_pin[mosse_possibili_pin++] = dest_dx;
            }
        }
        // mossa avanti di 2
        {
            int dest_doppio = idx + 2 * direzione;
            if (!bloccato && riga == riga_iniziale && dest_doppio >= 0 && dest_doppio < 64 && !(b.casa[dest_doppio] & turno) && !(b.casa[dest_doppio] & avversario))
            {
                mossa_possibile_pin[mosse_possibili_pin++] = dest_doppio;
            }
        }
        // en passant
        if (idx_enpassant != -1)
        {
            // pedone bianco
            if (turno == pezzi::bianco)
            {
                if (riga == 3)
                {
                    if (col > 0 && idx - 9 == idx_enpassant)
                    {
                        mossa_possibile_pin[mosse_possibili_pin++] = idx_enpassant;
                    }
                    if (col < 7 && idx - 7 == idx_enpassant)
                    {
                        mossa_possibile_pin[mosse_possibili_pin++] = idx_enpassant;
                    }
                }
            }
            // pedone nero
            else
            {
                if (riga == 4)
                {
                    if (col > 0 && idx + 7 == idx_enpassant)
                    {
                        mossa_possibile_pin[mosse_possibili_pin++] = idx_enpassant;
                    }
                    if (col < 7 && idx + 9 == idx_enpassant)
                    {
                        mossa_possibile_pin[mosse_possibili_pin++] = idx_enpassant;
                    }
                }
            }
        }
    }

    // mosse legali cavallo
    if (pezzo == (pezzi::cavallo | turno))
    {
        int differenza_riga[8] = {2, 2, 1, 1, -1, -1, -2, -2};
        int differenza_colonna[8] = {1, -1, 2, -2, 2, -2, 1, -1};

        for (int i = 0; i < 8; i++)
        {
            nuova_colonna = col + differenza_colonna[i];
            nuova_riga = riga + differenza_riga[i];

            // controlli i limiti
            if (nuova_colonna >= 0 && nuova_colonna < 8 &&
                nuova_riga >= 0 && nuova_riga < 8)
            {
                int idxC = nuova_riga * 8 + nuova_colonna;

                // accedi all'array
                if (!(b.casa[idxC] & turno))
                {
                    mossa_possibile_pin[mosse_possibili_pin] = idxC;
                    mosse_possibili_pin++;
                }
            }
        }
    }

    // mosse legali alfiere
    if (pezzo == (pezzi::alfiere | turno))
    {
        int differenza_riga[4] = {1, 1, -1, -1};
        int differenza_colonna[4] = {1, -1, 1, -1};

        for (int i = 0; i < 4; i++)
        {
            for (int c = 1; c < 8; c++)
            {
                nuova_colonna = col + differenza_colonna[i] * c;
                nuova_riga = riga + differenza_riga[i] * c;

                // controlli se sei dentro la scacchiera
                if (nuova_colonna < 0 || nuova_colonna >= 8 ||
                    nuova_riga < 0 || nuova_riga >= 8)
                {
                    break;
                }

                int idxA = nuova_riga * 8 + nuova_colonna;

                // se c'è un tuo pezzo blocca
                if (b.casa[idxA] & turno)
                {
                    break;
                }

                // mossa valida
                mossa_possibile_pin[mosse_possibili_pin++] = idxA;

                // se c'è un pezzo avversario puoi catturare ma poi ti fermi
                if (b.casa[idxA] & avversario)
                {
                    break;
                }
            }
        }
    }

    // mosse legali torre
    if (pezzo == (pezzi::torre | turno))
    {
        int differenza_riga[4] = {1, -1, 0, 0};
        int differenza_colonna[4] = {0, 0, 1, -1};

        for (int i = 0; i < 4; i++)
        {
            for (int c = 1; c < 8; c++)
            {
                nuova_colonna = col + differenza_colonna[i] * c;
                nuova_riga = riga + differenza_riga[i] * c;

                // controllo limiti
                if (nuova_colonna < 0 || nuova_colonna >= 8 ||
                    nuova_riga < 0 || nuova_riga >= 8)
                {
                    break;
                }

                int idxT = nuova_riga * 8 + nuova_colonna;

                // se c'è un tuo pezzo blocca
                if (b.casa[idxT] & turno)
                {
                    break;
                }

                // mossa valida
                mossa_possibile_pin[mosse_possibili_pin++] = idxT;

                // se c'è un pezzo avversario cattura e stop
                if (b.casa[idxT] & avversario)
                {
                    break;
                }
            }
        }
    }

    // mosse legali regina
    if (pezzo == (pezzi::regina | turno))
    {
        // =parte diagonale
        int diff_riga_diag[4] = {1, 1, -1, -1};
        int diff_col_diag[4] = {1, -1, 1, -1};

        for (int i = 0; i < 4; i++)
        {
            for (int c = 1; c < 8; c++)
            {
                nuova_colonna = col + diff_col_diag[i] * c;
                nuova_riga = riga + diff_riga_diag[i] * c;

                // controllo limiti
                if (nuova_colonna < 0 || nuova_colonna >= 8 ||
                    nuova_riga < 0 || nuova_riga >= 8)
                    break;

                int idx = nuova_riga * 8 + nuova_colonna;

                // tuo pezzo blocca
                if (b.casa[idx] & turno)
                    break;

                // mossa valida
                mossa_possibile_pin[mosse_possibili_pin++] = idx;

                // pezzo avversario cattura e stop
                if (b.casa[idx] & avversario)
                    break;
            }
        }

        // parte dritta
        int diff_riga_dir[4] = {1, -1, 0, 0};
        int diff_col_dir[4] = {0, 0, 1, -1};

        for (int i = 0; i < 4; i++)
        {
            for (int c = 1; c < 8; c++)
            {
                nuova_colonna = col + diff_col_dir[i] * c;
                nuova_riga = riga + diff_riga_dir[i] * c;

                //  controllo limiti
                if (nuova_colonna < 0 || nuova_colonna >= 8 ||
                    nuova_riga < 0 || nuova_riga >= 8)
                    break;

                int idx = nuova_riga * 8 + nuova_colonna;

                // tuo pezzo blocca
                if (b.casa[idx] & turno)
                    break;

                // mossa valida
                mossa_possibile_pin[mosse_possibili_pin++] = idx;

                // pezzo avversario cattura e stop
                if (b.casa[idx] & avversario)
                    break;
            }
        }
    }

    // mosse legali re
    if (pezzo == (pezzi::re | turno))
    {
        int differenza_riga[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int differenza_colonna[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

        for (int i = 0; i < 8; i++)
        {
            nuova_colonna = col + differenza_colonna[i];
            nuova_riga = riga + differenza_riga[i];

            // controllo limiti
            if (nuova_colonna < 0 || nuova_colonna >= 8 ||
                nuova_riga < 0 || nuova_riga >= 8)
                continue;

            int idxR = nuova_riga * 8 + nuova_colonna;

            // se non è un tuo pezzo mossa valida
            if (!(b.casa[idxR] & turno))
            {
                mossa_possibile_pin[mosse_possibili_pin++] = idxR;
            }
        }

        //  ARROCCO
        if (pezzo == (pezzi::re | pezzi::bianco))
        {
            // corto
            if (re_e1 && torre_h1 &&
                b.casa[61] == pezzi::vuoto &&
                b.casa[62] == pezzi::vuoto)
            {
                mossa_possibile_pin[mosse_possibili_pin++] = 62;
            }

            // lungo
            if (re_e1 && torre_a1 &&
                b.casa[57] == pezzi::vuoto &&
                b.casa[58] == pezzi::vuoto &&
                b.casa[59] == pezzi::vuoto)
            {
                mossa_possibile_pin[mosse_possibili_pin++] = 58;
            }
        }
        else if (pezzo == (pezzi::re | pezzi::nero))
        {
            // corto
            if (re_e8 && torre_h8 &&
                b.casa[5] == pezzi::vuoto &&
                b.casa[6] == pezzi::vuoto)
            {
                mossa_possibile_pin[mosse_possibili_pin++] = 6;
            }

            // lungo
            if (re_e8 && torre_a8 &&
                b.casa[1] == pezzi::vuoto &&
                b.casa[2] == pezzi::vuoto &&
                b.casa[3] == pezzi::vuoto)
            {
                mossa_possibile_pin[mosse_possibili_pin++] = 2;
            }
        }
    }
    for (int i = 0; i < mosse_possibili_pin; i++)
    {
        if (mossa_possibile_pin[i] != -1)
            mossa_possibile[mosse_possibili++] = mossa_possibile_pin[i];
    }
}
void mosse_pseudoLegali(scacchiera b, int &riga, int &col, int idx, int &pezzo, int mossa_possibile[], int &mosse_possibili, int &turno, int &avversario, bool &enpassant, int &idx_enpassant, bool re_e1, bool re_e8, bool torre_a1, bool torre_a8, bool torre_h1, bool torre_h8, int casa_re)
{
    b.updateBitboards();
    const uint64_t FILE_A = 0x0101010101010101ULL;
    const uint64_t FILE_H = 0x8080808080808080ULL;
    int colorePezzi = (turno == pezzi::bianco) ? 0 : 1;
    mosse_possibili = 0;
    int mossa_possibile_pin[64];
    int mosse_possibili_pin = 0;
    int nuova_riga, nuova_colonna;
    for (int i = 0; i < 64; i++)
    {
        mossa_possibile_pin[i] = -1;
    }
    // mosse legali pedone
    if (pezzo == (pezzi::pedone | turno))
    {
        if (turno == pezzi::bianco)
        // mossa avanti di 1
        {

            uint64_t avanti = (1ULL << idx) >> 8; // estrae il bit del pedone (mettendo ul uint64 a 1 e lo shifta all'idx) e sposta avanti di 1
            avanti &= ~b.occupancies[2];          // fa un and tra il bit del pedone avanti e l'inverso delle case occupate (per vedere se è libero)
            if (avanti)                           // se avanti è possibile (cioè se c'è un bit a 1) prende la posizione del bit a 1 (cioè la casella di destinazione) e la aggiunge alle mosse possibili
            {
                int dest = __builtin_ctzll(avanti);
                mossa_possibile_pin[mosse_possibili_pin++] = dest;
            }

            // mossa avanti di 2
            uint64_t doppio = 0;
            if (avanti && riga == 6)
            {
                doppio = (1ULL << idx) >> 16;
                doppio &= ~b.occupancies[2];
            }
            if (doppio) // se doppio è possibile (cioè se c'è un bit a 1) prende la posizione del bit a 1 (cioè la casella di destinazione) e la aggiunge alle mosse possibili
            {
                int dest = __builtin_ctzll(doppio);
                mossa_possibile_pin[mosse_possibili_pin++] = dest;
            }

            // cattura a sinistra
            uint64_t sinistra = ((1ULL << idx) & ~FILE_A) >> 9; // estrae il bit del pedone (mettendo ul uint64 a 1 e lo shifta all'idx) e sposta avanti di 1 e 1 a sinistra (per la cattura a sinistra) e guarda che non sia file a per non andare a catturare da l lato opposto della scacchiera
            sinistra &= b.occupancies[1];                       // fa un and tra il bit del pedone avanti e l'inverso delle case occupate (per vedere se è libero)
            if (sinistra)                                       // se avanti è possibile (cioè se c'è un bit a 1) prende la posizione del bit a 1 (cioè la casella di destinazione) e la aggiunge alle mosse possibili
            {
                int dest = __builtin_ctzll(sinistra);
                mossa_possibile_pin[mosse_possibili_pin++] = dest;
            }

            uint64_t destra = ((1ULL << idx) & ~FILE_H) >> 7; // estrae il bit del pedone (mettendo ul uint64 a 1 e lo shifta all'idx) e sposta avanti di 1
            destra &= b.occupancies[1];                       // fa un and tra il bit del pedone avanti e l'inverso delle case occupate (per vedere se è libero)
            if (destra)                                       // se avanti è possibile (cioè se c'è un bit a 1) prende la posizione del bit a 1 (cioè la casella di destinazione) e la aggiunge alle mosse possibili
            {
                int dest = __builtin_ctzll(destra);
                mossa_possibile_pin[mosse_possibili_pin++] = dest;
            }
            // en passant bianco
            if (idx_enpassant != -1)
            {
                // pedone bianco
                if (turno == pezzi::bianco)
                {
                    if (riga == 3)
                    {
                        if (col > 0 && idx - 9 == idx_enpassant)
                        {
                            mossa_possibile_pin[mosse_possibili_pin++] = idx_enpassant;
                        }
                        if (col < 7 && idx - 7 == idx_enpassant)
                        {
                            mossa_possibile_pin[mosse_possibili_pin++] = idx_enpassant;
                        }
                    }
                }
            }
        }
        if (turno == pezzi::nero)
        // mossa avanti di 1
        {
            uint64_t avanti = (1ULL << idx) << 8; // estrae il bit del pedone (mettendo ul uint64 a 1 e lo shifta all'idx) e sposta avanti di 1
            avanti &= ~b.occupancies[2];          // fa un and tra il bit del pedone avanti e l'inverso delle case occupate (per vedere se è libero)
            if (avanti)                           // se avanti è possibile (cioè se c'è un bit a 1) prende la posizione del bit a 1 (cioè la casella di destinazione) e la aggiunge alle mosse possibili
            {
                int dest = __builtin_ctzll(avanti);
                mossa_possibile_pin[mosse_possibili_pin++] = dest;
            }

            // mossa avanti di 2
            uint64_t doppio = 0;
            if (avanti && riga == 1)
            {
                doppio = (1ULL << idx) << 16;
                doppio &= ~b.occupancies[2];
                if (doppio) // se doppio è possibile (cioè se c'è un bit a 1) prende la posizione del bit a 1 (cioè la casella di destinazione) e la aggiunge alle mosse possibili
                {
                    int dest = __builtin_ctzll(doppio);
                    mossa_possibile_pin[mosse_possibili_pin++] = dest;
                }
            }

            // cattura a sinistra
            uint64_t sinistra = ((1ULL << idx) & ~FILE_H) << 9; // estrae il bit del pedone (mettendo ul uint64 a 1 e lo shifta all'idx) e sposta avanti di 1 e 1 a sinistra (per la cattura a sinistra) e guarda che non sia file a per non andare a catturare da l lato opposto della scacchiera
            sinistra &= b.occupancies[0];                       // fa un and tra il bit del pedone avanti e l'inverso delle case occupate (per vedere se è libero)
            if (sinistra)                                       // se avanti è possibile (cioè se c'è un bit a 1) prende la posizione del bit a 1 (cioè la casella di destinazione) e la aggiunge alle mosse possibili
            {
                int dest = __builtin_ctzll(sinistra);
                mossa_possibile_pin[mosse_possibili_pin++] = dest;
            }

            uint64_t destra = ((1ULL << idx) & ~FILE_A) << 7; // estrae il bit del pedone (mettendo ul uint64 a 1 e lo shifta all'idx) e sposta avanti di 1
            destra &= b.occupancies[0];                       // fa un and tra il bit del pedone avanti e l'inverso delle case occupate (per vedere se è libero)
            if (destra)                                       // se avanti è possibile (cioè se c'è un bit a 1) prende la posizione del bit a 1 (cioè la casella di destinazione) e la aggiunge alle mosse possibili
            {
                int dest = __builtin_ctzll(destra);
                mossa_possibile_pin[mosse_possibili_pin++] = dest;
            }

            // pedone nero en passant
            {
                if (idx_enpassant != -1 && riga == 4)
                {
                    if (col > 0 && idx + 7 == idx_enpassant)
                    {
                        mossa_possibile_pin[mosse_possibili_pin++] = idx_enpassant;
                    }
                    if (col < 7 && idx + 9 == idx_enpassant)
                    {
                        mossa_possibile_pin[mosse_possibili_pin++] = idx_enpassant;
                    }
                }
            }
        }
    }

    // mosse legali cavallo
    if (pezzo == (pezzi::cavallo | turno))
    {
        uint64_t destinazioni = mosse_cavallo[idx] & ~b.occupancies[colorePezzi];
        while (destinazioni)
        {
            int dest = __builtin_ctzll(destinazioni);
            destinazioni &= destinazioni - 1;
            mossa_possibile_pin[mosse_possibili_pin++] = dest;
        }
    }

    // mosse legali alfiere
    if (pezzo == (pezzi::alfiere | turno))
    {
        uint64_t mosse = mosse_alfiere_magic(idx, b.occupancies[2]);
        mosse &= ~b.occupancies[colorePezzi];
        while (mosse)
        {
            int dest = __builtin_ctzll(mosse);
            mosse &= mosse - 1;
            mossa_possibile_pin[mosse_possibili_pin++] = dest;
        }
    }

    // mosse legali torre
    if (pezzo == (pezzi::torre | turno))
    {
        uint64_t mosse = mosse_torre_magic(idx, b.occupancies[2]);
        mosse &= ~b.occupancies[colorePezzi];
        while (mosse)
        {
            int dest = __builtin_ctzll(mosse);
            mosse &= mosse - 1;
            mossa_possibile_pin[mosse_possibili_pin++] = dest;
        }
    }

    // mosse legali regina
    if (pezzo == (pezzi::regina | turno))
    {
        uint64_t mosse = mosse_torre_magic(idx, b.occupancies[2]) | mosse_alfiere_magic(idx, b.occupancies[2]);
        mosse &= ~b.occupancies[colorePezzi];
        while (mosse)
        {
            int dest = __builtin_ctzll(mosse);
            mosse &= mosse - 1;
            mossa_possibile_pin[mosse_possibili_pin++] = dest;
        }
    }

    // mosse legali re
    if (pezzo == (pezzi::re | turno))
    {
        int differenza_riga[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int differenza_colonna[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

        for (int i = 0; i < 8; i++)
        {
            nuova_colonna = col + differenza_colonna[i];
            nuova_riga = riga + differenza_riga[i];

            // controllo limiti
            if (nuova_colonna < 0 || nuova_colonna >= 8 ||
                nuova_riga < 0 || nuova_riga >= 8)
                continue;

            int idxR = nuova_riga * 8 + nuova_colonna;

            // se non è un tuo pezzo mossa valida
            if (!(b.casa[idxR] & turno))
            {
                mossa_possibile_pin[mosse_possibili_pin++] = idxR;
            }
        }

        //  ARROCCO

        if (!scacco_al_re(b, turno, avversario, casa_re, enpassant, idx_enpassant, re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8))
        {
            if (pezzo == (pezzi::re | pezzi::bianco))
            {
                // corto
                if (re_e1 && torre_h1 &&
                    b.casa[61] == pezzi::vuoto &&
                    b.casa[62] == pezzi::vuoto &&
                    !arrocco_si(b, turno, avversario, 61, enpassant, idx_enpassant, re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8))
                {
                    mossa_possibile_pin[mosse_possibili_pin++] = 62;
                }

                // lungo
                if (re_e1 && torre_a1 &&
                    b.casa[57] == pezzi::vuoto &&
                    b.casa[58] == pezzi::vuoto &&
                    b.casa[59] == pezzi::vuoto &&
                    !arrocco_si(b, turno, avversario, 59, enpassant, idx_enpassant, re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8))
                {
                    mossa_possibile_pin[mosse_possibili_pin++] = 58;
                }
            }
            else if (pezzo == (pezzi::re | pezzi::nero))
            {
                // corto
                if (re_e8 && torre_h8 &&
                    b.casa[5] == pezzi::vuoto &&
                    b.casa[6] == pezzi::vuoto &&
                    !arrocco_si(b, turno, avversario, 5, enpassant, idx_enpassant, re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8))
                {
                    mossa_possibile_pin[mosse_possibili_pin++] = 6;
                }

                // lungo
                if (re_e8 && torre_a8 &&
                    b.casa[1] == pezzi::vuoto &&
                    b.casa[2] == pezzi::vuoto &&
                    b.casa[3] == pezzi::vuoto &&
                    !arrocco_si(b, turno, avversario, 3, enpassant, idx_enpassant, re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8))
                {
                    mossa_possibile_pin[mosse_possibili_pin++] = 2;
                }
            }
        }
    }
    for (int i = 0; i < 64; i++)
    {
        if (b.casa[i] == (pezzi::re | turno))
        {
            casa_re = i;
            break;
        }
    }
    for (int i = 0; i < mosse_possibili_pin; i++)
    {
        int dest = mossa_possibile_pin[i];
        int pezzo_dest = b.casa[dest];
        int pedone_ep_idx = -1;
        int pedone_ep_val = pezzi::vuoto;

        // ── MAKE ──────────────────────────────────────────
        b.casa[dest] = pezzo;
        b.casa[idx] = pezzi::vuoto;

        // en passant
        if ((pezzo & 7) == pezzi::pedone && dest == idx_enpassant && idx_enpassant != -1)
        {
            pedone_ep_idx = (turno == pezzi::bianco) ? dest + 8 : dest - 8;
            pedone_ep_val = b.casa[pedone_ep_idx];
            b.casa[pedone_ep_idx] = pezzi::vuoto;
        }

        // aggiorna bitboard incrementalmente
        int ip = scacchiera::pieceIndex(pezzo);
        int id = scacchiera::pieceIndex(pezzo_dest);
        b.bitboard_pieces[ip] &= ~(1ULL << idx);
        b.bitboard_pieces[ip] |= (1ULL << dest);
        if (id >= 0)
            b.bitboard_pieces[id] &= ~(1ULL << dest);
        if (pedone_ep_idx >= 0)
        {
            int iep = scacchiera::pieceIndex(pedone_ep_val);
            if (iep >= 0)
                b.bitboard_pieces[iep] &= ~(1ULL << pedone_ep_idx);
        }
        b.occupancies[0] = b.occupancies[1] = 0;
        for (int k = 0; k < 6; k++)
            b.occupancies[0] |= b.bitboard_pieces[k];
        for (int k = 6; k < 12; k++)
            b.occupancies[1] |= b.bitboard_pieces[k];
        b.occupancies[2] = b.occupancies[0] | b.occupancies[1];

        int nuova_casa_re = (pezzo == (pezzi::re | turno)) ? dest : casa_re;

        bool in_scacco = scacco_al_re(b, turno, avversario, nuova_casa_re,
                                      enpassant, idx_enpassant,
                                      re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8);

        // ── UNMAKE ────────────────────────────────────────
        b.casa[idx] = pezzo;
        b.casa[dest] = pezzo_dest;
        if (pedone_ep_idx >= 0)
            b.casa[pedone_ep_idx] = pedone_ep_val;

        // ripristina bitboard
        b.bitboard_pieces[ip] |= (1ULL << idx);
        b.bitboard_pieces[ip] &= ~(1ULL << dest);
        if (id >= 0)
            b.bitboard_pieces[id] |= (1ULL << dest);
        if (pedone_ep_idx >= 0)
        {
            int iep = scacchiera::pieceIndex(pedone_ep_val);
            if (iep >= 0)
                b.bitboard_pieces[iep] |= (1ULL << pedone_ep_idx);
        }
        b.occupancies[0] = b.occupancies[1] = 0;
        for (int k = 0; k < 6; k++)
            b.occupancies[0] |= b.bitboard_pieces[k];
        for (int k = 6; k < 12; k++)
            b.occupancies[1] |= b.bitboard_pieces[k];
        b.occupancies[2] = b.occupancies[0] | b.occupancies[1];
        // ──────────────────────────────────────────────────

        if (!in_scacco)
            mossa_possibile[mosse_possibili++] = dest;
    }
}
static bool casa_attaccata_da(const scacchiera &b, int casella, int colore_attaccante)
{
    // pedoni
    if (colore_attaccante == pezzi::bianco)
    {
        // il bianco attacca verso l'alto (riga decresce = indice decresce di 7 o 9)
        // quindi la casella 'casella' è attaccata da un pedone bianco in casella+7 o casella+9
        if (casella >= 8 && casella <= 55 && (casella % 8) > 0 && b.casa[casella + 7] == (pezzi::pedone | pezzi::bianco))
            return true;
        if (casella >= 8 && casella <= 54 && (casella % 8) < 7 && b.casa[casella + 9] == (pezzi::pedone | pezzi::bianco))
            return true;
    }
    else
    {
        // il nero attacca verso il basso (riga cresce = indice cresce di 7 o 9)
        // quindi la casella 'casella' è attaccata da un pedone nero in casella-7 o casella-9
        if (casella < 56 && (casella % 8) > 0 && b.casa[casella - 9] == (pezzi::pedone | pezzi::nero))
            return true;
        if (casella < 56 && (casella % 8) < 7 && b.casa[casella - 7] == (pezzi::pedone | pezzi::nero))
            return true;
    }

    // cavalli
    uint64_t cav_bb = b.bitboard_pieces[(colore_attaccante == pezzi::bianco) ? 1 : 7];
    if (mosse_cavallo[casella] & cav_bb)
        return true;

    // re
    uint64_t re_bb = b.bitboard_pieces[(colore_attaccante == pezzi::bianco) ? 5 : 11];
    int r = casella / 8, c = casella % 8;
    static const int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    static const int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};
    for (int i = 0; i < 8; i++)
    {
        int rr = r + dr[i], cc = c + dc[i];
        if (rr >= 0 && rr < 8 && cc >= 0 && cc < 8)
            if (re_bb & (1ULL << (rr * 8 + cc)))
                return true;
    }

    // alfiere + regina diagonale
    uint64_t alf_bb = b.bitboard_pieces[(colore_attaccante == pezzi::bianco) ? 2 : 8];
    uint64_t reg_bb = b.bitboard_pieces[(colore_attaccante == pezzi::bianco) ? 4 : 10];
    uint64_t diag = mosse_alfiere_magic(casella, b.occupancies[2]);
    if (diag & (alf_bb | reg_bb))
        return true;

    // torre + regina dritta
    uint64_t tor_bb = b.bitboard_pieces[(colore_attaccante == pezzi::bianco) ? 3 : 9];
    uint64_t retta = mosse_torre_magic(casella, b.occupancies[2]);
    if (retta & (tor_bb | reg_bb))
        return true;

    return false;
}

bool scacco_al_re(const scacchiera &b, int turno, int avversario, int &casa_re, bool &enpassant, int &idx_enpassant, bool re_e1, bool re_e8, bool torre_a1, bool torre_a8, bool torre_h1, bool torre_h8)
{
    (void)enpassant;
    (void)idx_enpassant;
    (void)re_e1;
    (void)re_e8;
    (void)torre_a1;
    (void)torre_a8;
    (void)torre_h1;
    (void)torre_h8;
    for (int i = 0; i < 64; i++)
    {
        if (b.casa[i] == (pezzi::re | turno))
        {
            casa_re = i;
            break;
        }
    }
    return casa_attaccata_da(b, casa_re, avversario);
}
void esci_da_scacco(scacchiera b, int &casa_re, int avversario, int turno, int mossa_possibile[], int &mosse_possibili, int riga, int col, int idx, int pezzo, bool &matto, bool &enpassant, int &idx_enpassant, bool re_e1, bool re_e8, bool torre_a1, bool torre_a8, bool torre_h1, bool torre_h8)
{
    int mossa_possibile_scacco[64];
    for (int i = 0; i < 64; i++)
    {
        mossa_possibile_scacco[i] = -1;
    }
    mosse_possibili = 0;
    int mosse_possibili_scacco = 0;
    mosse_pseudoLegali(b, riga, col, idx, pezzo, mossa_possibile_scacco, mosse_possibili_scacco, turno, avversario, enpassant, idx_enpassant, re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8, casa_re);

    for (int i = 0; i < mosse_possibili_scacco; i++)
    {
        int dest = mossa_possibile_scacco[i];
        int pezzo_dest = b.casa[dest];
        int pedone_ep_idx = -1;
        int pedone_ep_val = pezzi::vuoto;

        // ── MAKE ──────────────────────────────────────────
        b.casa[dest] = pezzo;
        b.casa[idx] = pezzi::vuoto;

        // en passant
        if ((pezzo & 7) == pezzi::pedone && dest == idx_enpassant && idx_enpassant != -1)
        {
            pedone_ep_idx = (turno == pezzi::bianco) ? dest + 8 : dest - 8;
            pedone_ep_val = b.casa[pedone_ep_idx];
            b.casa[pedone_ep_idx] = pezzi::vuoto;
        }

        // aggiorna bitboard incrementalmente
        int ip = scacchiera::pieceIndex(pezzo);
        int id = scacchiera::pieceIndex(pezzo_dest);
        b.bitboard_pieces[ip] &= ~(1ULL << idx);
        b.bitboard_pieces[ip] |= (1ULL << dest);
        if (id >= 0)
            b.bitboard_pieces[id] &= ~(1ULL << dest);
        if (pedone_ep_idx >= 0)
        {
            int iep = scacchiera::pieceIndex(pedone_ep_val);
            if (iep >= 0)
                b.bitboard_pieces[iep] &= ~(1ULL << pedone_ep_idx);
        }
        b.occupancies[0] = b.occupancies[1] = 0;
        for (int k = 0; k < 6; k++)
            b.occupancies[0] |= b.bitboard_pieces[k];
        for (int k = 6; k < 12; k++)
            b.occupancies[1] |= b.bitboard_pieces[k];
        b.occupancies[2] = b.occupancies[0] | b.occupancies[1];

        int nuova_casa_re = (pezzo == (pezzi::re | turno)) ? dest : casa_re;

        bool in_scacco = scacco_al_re(b, turno, avversario, nuova_casa_re,
                                      enpassant, idx_enpassant,
                                      re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8);

        // ── UNMAKE ────────────────────────────────────────
        b.casa[idx] = pezzo;
        b.casa[dest] = pezzo_dest;
        if (pedone_ep_idx >= 0)
            b.casa[pedone_ep_idx] = pedone_ep_val;

        // ripristina bitboard
        b.bitboard_pieces[ip] |= (1ULL << idx);
        b.bitboard_pieces[ip] &= ~(1ULL << dest);
        if (id >= 0)
            b.bitboard_pieces[id] |= (1ULL << dest);
        if (pedone_ep_idx >= 0)
        {
            int iep = scacchiera::pieceIndex(pedone_ep_val);
            if (iep >= 0)
                b.bitboard_pieces[iep] |= (1ULL << pedone_ep_idx);
        }
        b.occupancies[0] = b.occupancies[1] = 0;
        for (int k = 0; k < 6; k++)
            b.occupancies[0] |= b.bitboard_pieces[k];
        for (int k = 6; k < 12; k++)
            b.occupancies[1] |= b.bitboard_pieces[k];
        b.occupancies[2] = b.occupancies[0] | b.occupancies[1];
        // ──────────────────────────────────────────────────

        if (!in_scacco)
            mossa_possibile[mosse_possibili++] = dest;
    }
}
void mosse_legali(scacchiera b, int &casa_re, int avversario, int turno, int mossa_possibile[], int &mosse_possibili, int riga, int col, int idx, int pezzo, bool &matto, bool &enpassant, int &idx_enpassant, bool re_e1, bool re_e8, bool torre_a1, bool torre_a8, bool torre_h1, bool torre_h8)
{
    b.updateBitboards();
    if (!scacco_al_re(b, turno, avversario, casa_re, enpassant, idx_enpassant, re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8))
    {
        mosse_pseudoLegali(b, riga, col, idx, pezzo, mossa_possibile, mosse_possibili, turno, avversario, enpassant, idx_enpassant, re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8, casa_re);
    }
    else
    {
        esci_da_scacco(b, casa_re, avversario, turno, mossa_possibile, mosse_possibili, riga, col, idx, pezzo, matto, enpassant, idx_enpassant, re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8);
        // setta matto solo in UI, non durante la ricerca del bot
        if (!motore_in_ricerca && mosse_possibili == 0 && scacco_matto(turno, avversario, b))
            matto = true;
    }
}
bool esegui_mossa(scacchiera &b, int idx, int idx2, bool &matto)
{
    if (scacco_al_re(b, turno, avversario, casa_re, enpassant, idx_enpassant, re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8) && scacco_matto(turno, avversario, b))
    {
        matto = true;
    }
    else if ((b.casa[idx] & 7) != pezzi::pedone || b.casa[idx2] != 0)
    {
        fifty_move++;
    }
    else
    {
        fifty_move = 0;
    }
    int pezzo = b.casa[idx];

    // Salva stato per annulla_mossa
    StatoMossa stato;
    stato.idx = idx;
    stato.idx2 = idx2;
    stato.pezzo = pezzo;
    stato.catturato = b.casa[idx2];
    stato.idx_enpassant_prec = idx_enpassant;
    stato.pedone_ep_idx = -1;
    stato.pedone_ep_valore = pezzi::vuoto;
    stato.torre_da = -1;
    stato.torre_a = -1;
    stato.torre_valore = pezzi::vuoto;
    stato.re_e1_prec = re_e1;
    stato.re_e8_prec = re_e8;
    stato.torre_a1_prec = torre_a1;
    stato.torre_a8_prec = torre_a8;
    stato.torre_h1_prec = torre_h1;
    stato.torre_h8_prec = torre_h8;
    stato.fifty_move_prec = fifty_move;
    stato.turno_prec = turno;
    stato.era_promozione = false;

    // ARROCCO
    if (pezzo == (pezzi::re | turno))
    {
        if (idx == 60 && idx2 == 62)
        {
            stato.torre_da = 63;
            stato.torre_a = 61;
            stato.torre_valore = pezzi::torre | pezzi::bianco;
            b.casa[61] = pezzi::torre | pezzi::bianco;
            b.casa[63] = pezzi::vuoto;
        }
        if (idx == 60 && idx2 == 58)
        {
            stato.torre_da = 56;
            stato.torre_a = 59;
            stato.torre_valore = pezzi::torre | pezzi::bianco;
            b.casa[59] = pezzi::torre | pezzi::bianco;
            b.casa[56] = pezzi::vuoto;
        }
        if (idx == 4 && idx2 == 6)
        {
            stato.torre_da = 7;
            stato.torre_a = 5;
            stato.torre_valore = pezzi::torre | pezzi::nero;
            b.casa[5] = pezzi::torre | pezzi::nero;
            b.casa[7] = pezzi::vuoto;
        }
        if (idx == 4 && idx2 == 2)
        {
            stato.torre_da = 0;
            stato.torre_a = 3;
            stato.torre_valore = pezzi::torre | pezzi::nero;
            b.casa[3] = pezzi::torre | pezzi::nero;
            b.casa[0] = pezzi::vuoto;
        }
    }

    // MODIFICA EN PASSANT
    if (pezzo == (pezzi::pedone | turno))
    {
        // cattura en passant
        if (idx2 == idx_enpassant)
        {
            int pedone_catturato = (turno == pezzi::bianco) ? idx2 + 8 : idx2 - 8;
            stato.pedone_ep_idx = pedone_catturato;
            stato.pedone_ep_valore = b.casa[pedone_catturato];
            b.casa[pedone_catturato] = pezzi::vuoto;
        }

        // aggiorna idx_enpassant solo se il pedone fa doppio passo
        if (abs(idx2 - idx) == 16)
        {
            idx_enpassant = (idx + idx2) / 2;
        }
        else
        {
            idx_enpassant = -1;
        }
    }

    // rileva tipo di mossa per audio
    bool era_cattura = (stato.catturato != pezzi::vuoto) || (stato.pedone_ep_idx != -1);
    bool era_arrocco = (pezzo == (pezzi::re | turno)) && (stato.torre_da != -1);
    int riga2_promo = idx2 / 8;
    bool era_promozione_audio = (pezzo == (pezzi::pedone | turno)) && (riga2_promo == 0 || riga2_promo == 7);

    // muovi pezzo
    b.casa[idx2] = pezzo;
    b.casa[idx] = pezzi::vuoto;

    // aggiorna sempre le bitboard (anche durante la ricerca del bot)
    b.updateBitboards();

    // se muove il re
    if (pezzo == (pezzi::re | pezzi::bianco))
    {
        re_e1 = false;
        casa_re = idx2; // aggiorna il globale
    }
    if (pezzo == (pezzi::re | pezzi::nero))
    {
        re_e8 = false;
        casa_re = idx2; // aggiorna il globale
    }

    // se muove una torre
    if (pezzo == (pezzi::torre | pezzi::bianco))
    {
        if (idx == 56)
            torre_a1 = false;
        if (idx == 63)
            torre_h1 = false;
    }
    if (pezzo == (pezzi::torre | pezzi::nero))
    {
        if (idx == 0)
            torre_a8 = false;
        if (idx == 7)
            torre_h8 = false;
    }

    if (idx2 == 56)
        torre_a1 = false; // torre bianca a1 catturata
    if (idx2 == 63)
        torre_h1 = false; // torre bianca h1 catturata
    if (idx2 == 0)
        torre_a8 = false; // torre nera  a8 catturata
    if (idx2 == 7)
        torre_h8 = false; // torre nera  h8 catturata

    // promozione
    int riga2 = idx2 / 8;
    if (pezzo == (pezzi::pedone | turno) && (riga2 == 0 || riga2 == 7))
    {
        promozione = true;
        idx_promozione = idx2;
        stato.era_promozione = true;
    }

    if (!motore_in_ricerca)
    {
        mossaC = idx % 8;
        mossaR = idx / 8;
        mossaC_a = idx2 % 8;
        mossaR_a = idx2 / 8;
    }
    // cambio turno
    if (!promozione)
    {
        turno = (turno == pezzi::bianco) ? pezzi::nero : pezzi::bianco;
    }
    mossa = false;
    if (!motore_in_ricerca)
    {
        uint64_t hashPosizione = calcolaHash(b, turno);
        history.push_back(hashPosizione);

        // riproduci suono (dopo cambio turno per rilevare scacco)
        int avv_audio = (turno == pezzi::bianco) ? pezzi::nero : pezzi::bianco;
        bool scacco_audio = scacco_al_re(b, turno, avv_audio, casa_re, enpassant, idx_enpassant,
                                         re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8);
        if (era_arrocco)
            PlaySound(suono_arrocco);
        else if (scacco_audio)
            PlaySound(suono_scacco);
        else if (era_promozione_audio)
            PlaySound(suono_promozione);
        else if (era_cattura)
            PlaySound(suono_capture);
        else
            PlaySound(suono_move);
    }

    storia_mosse.push_back(stato);

    return true;
}
void annulla_mossa(scacchiera &b)
{
    if (storia_mosse.empty())
        return;

    StatoMossa stato = storia_mosse.back();
    storia_mosse.pop_back();

    // Ripristina il pezzo mosso e la casa di arrivo
    b.casa[stato.idx] = stato.pezzo;
    b.casa[stato.idx2] = stato.catturato;

    // Annulla arrocco: rimetti la torre dove era
    if (stato.torre_da != -1)
    {
        b.casa[stato.torre_da] = stato.torre_valore;
        b.casa[stato.torre_a] = pezzi::vuoto;
    }

    // Annulla en passant: rimetti il pedone catturato
    if (stato.pedone_ep_idx != -1)
        b.casa[stato.pedone_ep_idx] = stato.pedone_ep_valore;

    // aggiorna sempre le bitboard (anche durante la ricerca del bot)
    b.updateBitboards();

    // Ripristina tutti i flag
    re_e1 = stato.re_e1_prec;
    re_e8 = stato.re_e8_prec;
    torre_a1 = stato.torre_a1_prec;
    torre_a8 = stato.torre_a8_prec;
    torre_h1 = stato.torre_h1_prec;
    torre_h8 = stato.torre_h8_prec;

    idx_enpassant = stato.idx_enpassant_prec;
    fifty_move = stato.fifty_move_prec;
    turno = stato.turno_prec;
    avversario = (turno == pezzi::bianco) ? pezzi::nero : pezzi::bianco;

    // Aggiorna casa_re
    for (int i = 0; i < 64; i++)
        if (b.casa[i] == (pezzi::re | turno))
        {
            casa_re = i;
            break;
        }

    // Annulla promozione in corso
    promozione = false;
    idx_promozione = -1;

    if (!motore_in_ricerca)
    {
        if (!history.empty())
            history.pop_back();
        mossa_fatta = false;
        selezione = false;
        mosse_possibili = 0;
        matto = false;
        draw = false;
        mossa = true;
    }
}
bool arrocco_si(const scacchiera &b, int turno, int avversario, int casa_re, bool &enpassant, int &idx_enpassant, bool re_e1, bool re_e8, bool torre_a1, bool torre_a8, bool torre_h1, bool torre_h8)
{
    (void)turno;
    (void)enpassant;
    (void)idx_enpassant;
    (void)re_e1;
    (void)re_e8;
    (void)torre_a1;
    (void)torre_a8;
    (void)torre_h1;
    (void)torre_h8;
    return casa_attaccata_da(b, casa_re, avversario);
}
int notazione_idx(int j)
{
    int riga;
    int colonna;
    string notazione = string(1, stringa_fen[j]) + string(1, stringa_fen[j + 1]);
    colonna = notazione[0] - 'a';
    riga = 8 - (notazione[1] - '0');
    int indice = riga * 8 + colonna;
    return indice;
}
bool scacco_matto(int turno, int avversario, scacchiera board_sm)
{
    if (scacco_al_re(board_sm, turno, avversario, casa_re, enpassant, idx_enpassant, re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8))
    {
        for (int i = 0; i < 64; i++)
        {
            if (board_sm.casa[i] & turno)
            {
                int riga_i = i / 8;
                int col_i = i % 8;
                int pezzo_i = b.casa[i];
                int mosse_tmp = 0;
                int mossa_tmp[64];
                for (int t = 0; t < 64; t++)
                    mossa_tmp[t] = -1;
                esci_da_scacco(board_sm, casa_re, avversario, turno, mossa_tmp, mosse_tmp, riga_i, col_i, i, pezzo_i, matto, enpassant, idx_enpassant, re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8);
                if (mosse_tmp > 0)
                    return false;
            }
        }
        return true;
    }
    return false;
}
bool stelmate()
{
    if (scacco_al_re(b, turno, avversario, casa_re, enpassant, idx_enpassant, re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8))
        return false;
    for (int i = 0; i < 64; i++)
    {
        if (b.casa[i] & turno)
        {
            int riga_i = i / 8;
            int col_i = i % 8;
            int pezzo_i = b.casa[i];
            int mosse_tmp = 0;
            int mossa_tmp[64];
            for (int t = 0; t < 64; t++)
                mossa_tmp[t] = -1;

            mosse_legali(b, casa_re, avversario, turno, mossa_tmp, mosse_tmp, riga_i, col_i, i, pezzo_i, matto, enpassant, idx_enpassant, re_e1, re_e8, torre_a1, torre_a8, torre_h1, torre_h8);

            if (mosse_tmp > 0)
                return false;
        }
    }
    return true;
}
bool materiale_insufficente()
{
    int altri = 0;
    int cavallo = 0;
    int alfiereLight_bianco = 0;
    int alfiereLight_nero = 0;
    int alfiereDark_bianco = 0;
    int alfiereDark_nero = 0;
    int alfiere = 0;
    int cavallo_nero = 0;
    int cavallo_bianco = 0;

    for (int i = 0; i < 64; i++)
    {
        int p = b.casa[i] & 7;
        if (p == pezzi::regina || p == pezzi::pedone || p == pezzi::torre)
        {
            return false;
        }
        if (p == pezzi::alfiere)
        {
            alfiere++;
            if ((b.casa[i] & 24) == pezzi::bianco)
            {
                if ((i / 8 + i % 8) % 2 == 0)
                {
                    alfiereDark_bianco++;
                }
                else
                {
                    alfiereLight_bianco++;
                }
            }
            else
            {
                if ((i / 8 + i % 8) % 2 == 0)
                {
                    alfiereDark_nero++;
                }
                else
                {
                    alfiereLight_nero++;
                }
            }
        }
        if (p == pezzi::cavallo)
        {
            cavallo++;
            if ((b.casa[i] & 24) == pezzi::bianco)
            {
                cavallo_bianco++;
            }
            else
            {
                cavallo_nero++;
            }
        }
    }

    if (alfiere == 0 && cavallo == 0)
    {
        return true;
    }
    if (alfiere == 1 && cavallo == 0)
    {
        return true;
    }
    if (alfiere == 0 && cavallo == 1)
    {
        return true;
    }
    if (alfiereLight_bianco == 1 && alfiereLight_nero == 1 && alfiereDark_bianco == 0 && alfiereDark_nero == 0)
    {
        return true;
    }
    if (alfiereLight_bianco == 0 && alfiereLight_nero == 0 && alfiereDark_bianco == 1 && alfiereDark_nero == 1)
    {
        return true;
    }
    if (cavallo_bianco == 1 && cavallo_nero == 1)
    {
        return true;
    }
    return false;
}
bool pareggio()
{
    if (stelmate() || materiale_insufficente() || ripetizione(b, turno))
    { //|| (fifty_move>=100)
        return true;
    }
    else
    {
        return false;
    }
}
bool ripetizione(scacchiera b, int turno)
{
    uint64_t hashPosizione = calcolaHash(b, turno);
    int count = 0;

    // scorri la history dall'ultima posizione
    for (int i = history.size() - 1; i >= 0; i--)
    {
        if (history[i] == hashPosizione)
            count++;
        if (count == 3) // stessa posizione apparsa 3 volte
            return true;
    }

    return false;
}
void risultato_partita()
{

    if (mossa_fatta && !promozione)
    {
        avversario = (avversario == pezzi::bianco) ? pezzi::nero : pezzi::bianco;
        matto = scacco_matto(turno, avversario, b);
        draw = pareggio();
    }

    mossa_fatta = false;
}

// per la 50 move rule (memorizza le posizioni in un cert modo dentro a un vettore (che è un array senza dimensione massima))
uint64_t calcolaHash(scacchiera &b, int turno)
{
    uint64_t hash = 0;

    for (int i = 0; i < 64; i++)
    {
        int pezzo = b.casa[i];
        if (pezzo != pezzi::vuoto)
        {
            hash ^= ((uint64_t)pezzo << (i % 64));
        }
    }

    // combina anche il turno
    if (turno == pezzi::nero)
    {
        hash ^= 0xF0F0F0F0F0F0F0F0ULL;
    }

    return hash;
}
