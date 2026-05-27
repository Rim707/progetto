#ifndef REPORTER_H
#define REPORTER_H

#include "types.h"

// inizializza file di log
int reporter_init(const char *nome_file);

// scrive evento
void reporter_scrivi(const evento_t *evento);

// chiude file
void reporter_chiudi(void);

#endif