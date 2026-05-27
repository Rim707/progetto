#include <string.h>
#include <stdio.h>
#include <stdint.h>

#include "event_parser.h"

// variabili temporanee per collegare move-from e move-to
static char nome_vecchio[256];
static uint32_t cookie_salvato = 0;
static int wd_salvato = -1; // per tracciare la cartella

int interpreta_evento(struct inotify_event *ev, evento_t *out)
{
    memset(out, 0, sizeof(*out));

    snprintf(out->nome, sizeof(out->nome), "%s", ev->name);
    snprintf(out->percorso_sorgente, sizeof(out->percorso_sorgente), "%s", ev->name);

    // creazione file
    if ((ev->mask & IN_CREATE) && !(ev->mask & IN_ISDIR)) {
        out->tipo = aggiunta_file;
        return 0;
    }

    // eliminazione file
    if ((ev->mask & IN_DELETE) && !(ev->mask & IN_ISDIR)) {
        out->tipo = eliminazione_file;
        return 0;
    }

    // creazione cartella
    if ((ev->mask & IN_CREATE) && (ev->mask & IN_ISDIR)) {
        out->tipo = aggiunta_cartella;
        return 0;
    }

    // eliminazione cartella  
    if ((ev->mask & IN_DELETE) && (ev->mask & IN_ISDIR)) {
        out->tipo = eliminazione_cartella;
        return 0;
    }

    // move-from (prima parte)
    if (ev->mask & IN_MOVED_FROM) {
        cookie_salvato = ev->cookie;
        wd_salvato = ev->wd; // salva la cartwlla di provenzienza
        snprintf(nome_vecchio, sizeof(nome_vecchio), "%s", ev->name);
        return -1; // aspetto la seconda parte
    }

    // move-to (seconda parte)
    if (ev->mask & IN_MOVED_TO) {

        if (ev->cookie == cookie_salvato) {

            if (ev->wd == wd_salvato) {
                out->tipo = rinomina;
            } else {
                if (strcmp(nome_vecchio, ev->name) != 0) {
                    out->tipo = relocato;   
                } else {
                    out->tipo = spostamento;
                }
            }

            snprintf(out->percorso_sorgente, sizeof(out->percorso_sorgente), "%s", nome_vecchio);
            snprintf(out->percorso_destinazione, sizeof(out->percorso_destinazione), "%s", ev->name);

            cookie_salvato = 0; // reset
            wd_salvato = -1;
            return 0;
        }

        // caso fallback
        out->tipo = rinomina;
        snprintf(out->percorso_destinazione, sizeof(out->percorso_destinazione), "%s", ev->name);
        return 0;
    }

    return -1;
}