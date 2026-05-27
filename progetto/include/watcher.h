#ifndef WATCHER_H
#define WATCHER_H

// inizializza inotify
int watcher_init(void);

// aggiunge una directory da monitorare
int watcher_aggiungi(const char *percorso);

// loop principale di ascolto eventi
void watcher_loop(void);

// chiude e libera risorse
void watcher_chiudi(void);

#endif