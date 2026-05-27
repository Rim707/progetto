#include <stdio.h>
#include <unistd.h>
#include <sys/inotify.h>
#include "types.h"
#include "watcher.h"
#include "event_parser.h"
#include "reporter.h"

static int fd = -1; // il file descriptor di inotify generato dal kernel

int watcher_init(void) {
    fd = inotify_init(); 
    return (fd < 0 ? -1 : 0);
}

int watcher_aggiungi(const char *path) {
    // aggiunge una watch specifica su un percorso. impostiamo le maschere per gli eventi che vogliamo
    return inotify_add_watch(fd, path,
        IN_CREATE | IN_DELETE | IN_MOVED_FROM | IN_MOVED_TO | IN_ISDIR);
}

void watcher_loop(void) {
    char buffer[4096]; // buffer di lettura abbastanza capiente per contenere più eventi contemporanei
    extern char *cartella_base; // usiamo la variabile globale del main

    while (1) {
        // lil programma dorme finché non succede qualcosa sul file system
        int letti = read(fd, buffer, sizeof(buffer));
        if (letti <= 0) continue;

        int i = 0;
        // loop interno per scorrere tutti gli eventi contenuti nel buffer 
        while (i < letti) {
            // puntatore alla struttura grezza del kernel linux
            struct inotify_event *ev = (struct inotify_event *)(buffer + i);
            evento_t evento;

            // passiamo l'evento grezzo al nostro parser intelligente
            if (interpreta_evento(ev, &evento) == 0) {
                // se l'evento è pronto, lo passiamo al reporter per la scrittura
                reporter_scrivi(&evento);
                
                // se l'evento intercettato è la creazione di una nuova cartella,
                if (evento.tipo == aggiunta_cartella) {
                    char nuovo_percorso[2048];
                    // componiamo il percorso intero, es: /tmp/nuova_cartella
                    snprintf(nuovo_percorso, sizeof(nuovo_percorso), "%s/%s", cartella_base, evento.nome);
                    
                    printf("[SYSTEM] attivo watch dinamica su: %s\n", nuovo_percorso);
                    watcher_aggiungi(nuovo_percorso); // adesso il programma non è più cieco su questa cartella
                }
            }

            // avanziamo l'indice del buffer alla posizione del prossimo evento
            i += sizeof(struct inotify_event) + ev->len;
        }
    }
}

void watcher_chiudi(void) {
    if (fd >= 0) close(fd); // chiudiamo il canale di comunicazione col kernel
}