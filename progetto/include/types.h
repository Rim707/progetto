#ifndef TYPES_H
#define TYPES_H

// tipi di eventi semplificati
typedef enum {
    evento_non_definito = 0,
    aggiunta_file,
    eliminazione_file,
    aggiunta_cartella,
    eliminazione_cartella,
    spostamento,
    rinomina,
    relocato
} tipo_evento_t;

// struttura evento interna del programma
typedef struct {
    tipo_evento_t tipo;

    char percorso_sorgente[1024];
    char percorso_destinazione[1024];
    char nome[256];
} evento_t;

#endif