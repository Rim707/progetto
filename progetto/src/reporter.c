#include <stdio.h>
#include <time.h>
#include "types.h"
#include "reporter.h"

static FILE *log = NULL; // puntatore al file di testo in cui scriviamo la cronologia

int reporter_init(const char *file) {
    log = fopen(file, "a"); 
    return log ? 0 : -1;
}

// funzione di supporto per generare la stringa con data e ora corrente
static void tempo(char *buf) {
    time_t t = time(NULL);
    struct tm *info = localtime(&t);
    strftime(buf, 64, "%Y-%m-%d %H:%M:%S", info); // formato standard anno-mese-giorno ore:minuti:secondi
}

void reporter_scrivi(const evento_t *ev)
{
    char t[64];
    tempo(t); // prende l'orario corrente

    // converte il tipo numerico dell'enum in testo leggibile 
    const char *tipo_str = "Sconosciuto";
    switch (ev->tipo) {
        case aggiunta_file:         tipo_str = "AGGIUNTO FILE"; break;
        case eliminazione_file:     tipo_str = "RIMOSSO FILE"; break;
        case aggiunta_cartella:     tipo_str = "AGGIUNTA CARTELLA"; break;
        case eliminazione_cartella: tipo_str = "RIMOSSO CARTELLA"; break;
        case spostamento:           tipo_str = "SPOSTATO"; break;
        case rinomina:              tipo_str = "RINOMINATO"; break;
        case relocato:              tipo_str = "RELOCATO"; break; 
        default:                    tipo_str = "NON DEFINITO"; break;
    }

    // scrive l'evento formattato sul terminale 
    printf("[%s] %s: %s %s\n", 
           t, tipo_str, ev->percorso_sorgente, ev->percorso_destinazione);

    // scrive lo stesso identico record all'interno del file report.txt
    fprintf(log, "[%s] %s: %s %s\n", 
            t, tipo_str, ev->percorso_sorgente, ev->percorso_destinazione);

    // forza lo svuotamento del buffer del file che serve per essere sicuri che la riga venga 
    // scritta sul disco immediatamente, così se il pc si spegne il log non si perde
    fflush(log);
}

void reporter_chiudi(void) {
    if (log) fclose(log); // chiude il file 
}