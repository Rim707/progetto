alfred - file system watcher con inotify
questo progetto è un applicativo in linguaggio c sviluppato per sistemi linux che monitora in tempo reale le modifiche apportate all'interno di una cartella e delle sue sotto-cartelle. utilizza le api di sistema inotify del kernel linux per intercettare gli eventi e organizzarli in un registro strutturato.

## architettura del progetto
il codice è diviso in moduli separati per seguire il principio di responsabilità singola:

include/types.h: definisce l'enumerazione dei tipi di evento (tipo_evento_t) e la struttura dati centrale del programma (evento_t).

include/event_parser.h / src/event_parser.c: l'analizzatore logico. prende gli eventi grezzi inviati dal kernel e, tramite l'uso di cookie e watch descriptor (wd), capisce se un file è stato aggiunto, rimosso, rinominato, spostato o relocato.

include/watcher.h / src/watcher.c: gestisce l'interfaccia a basso livello con inotify. implementa il ciclo continuo di lettura e la ricorsività dinamica per agganciare automaticamente le nuove sotto-cartelle create.

include/reporter.h / src/reporter.c: si occupa di formattare l'output con data e ora corrente, stampando gli eventi sia a schermo che nel file di log report.txt.

src/main.c: il punto di ingresso del programma che unisce e inizializza tutti i moduli.

## classificazione degli eventi
sotto viene mostrato un esempio di come viene strutturato il file di report ed i relativi log generati da alfred:

[2026-05-27 07:25:58] AGGIUNTA CARTELLA: cartella_test
[2026-05-27 07:26:06] AGGIUNTO FILE: file_prova.txt
[2026-05-27 07:26:11] RIMOSSO FILE: file_prova.txt
[2026-05-27 07:26:21] RIMOSSO CARTELLA: cartella_test
[2026-05-27 07:26:54] AGGIUNTO FILE: nome
[2026-05-27 07:27:02] RINOMINATO: nome nuovo_nome
[2026-05-27 07:27:17] AGGIUNTA CARTELLA: dest
[2026-05-27 07:27:24] SPOSTATO: nuovo_nome nuovo_nome
[2026-05-27 07:27:40] RELOCATO: test.txt segreto.txt

## sequenza di test rapido
per verificare subito il funzionamento, apri un secondo terminale, entra nella cartella monitorata con il comando cd /tmp e digita questa sequenza:

mkdir dest (crea la cartella e attiva la watch dinamica)

touch r.txt (crea un file)

mv r.txt rinominato.txt (genera evento rinominato)

touch s.txt (crea un secondo file)

mv s.txt dest/ (genera evento spostato nella sotto-cartella)

touch x.txt (crea un terzo file)

mv x.txt dest/y.txt (genera evento relocato con cambio di nome e cartella)

rm -f rinominato.txt (rimuove il file rimasto fuori)

rm -rf dest (rimuove la cartella e tutto ciò che contiene)