#include <stdio.h>
#include "watcher.h"
#include "reporter.h"

// variabile globale che serve per sapere qual è la cartella principale
// la usiamo nel watcher per ricostruire i percorsi quando creiamo sottocartelle
char *cartella_base = NULL;

int main(int argc, char **argv)
{
    // se l'utente non passa la cartella da monitorare, il programma si ferma
    if (argc < 2) {
        printf("uso: %s dir...\n", argv[0]);
        return 1;
    }

    // salviamo la cartella passata dall'utente 
    cartella_base = argv[1];

    // inizializziamo il file di log e se fallisce, usciamo per evitare crash successivi
    if (reporter_init("report.txt") != 0) {
        printf("errore file log\n");
        return 1;
    }

    // inizializziamo inotify nel kernel di linux
    if (watcher_init() != 0) {
        printf("errore watcher\n");
        return 1;
    }

    // aggiungiamo la prima watch sulla cartella passata come argomento
    for (int i = 1; i < argc; i++) {
        watcher_aggiungi(argv[i]);
    }

    // da qui in poi il programma risponde agli eventi
    watcher_loop();

    // codice di pulizia 
    watcher_chiudi();
    reporter_chiudi();
    return 0;
}