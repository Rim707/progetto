#ifndef EVENT_PARSER_H
#define EVENT_PARSER_H

#include <sys/inotify.h>
#include "types.h"

// converte evento inotify in evento semplificato
int interpreta_evento(struct inotify_event *iev, evento_t *out);

#endif