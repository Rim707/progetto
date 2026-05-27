## alfred - file system watcher con inotify 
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
```text
[2026-05-27 07:25:58] AGGIUNTA CARTELLA: cartella_test 
[2026-05-27 07:26:06] AGGIUNTO FILE: file_prova.txt 
[2026-05-27 07:26:11] RIMOSSO FILE: file_prova.txt 
[2026-05-27 07:26:21] RIMOSSO CARTELLA: cartella_test 
[2026-05-27 07:26:54] AGGIUNTO FILE: nome 
[2026-05-27 07:27:02] RINOMINATO: nome nuovo_nome 
[2026-05-27 07:27:17] AGGIUNTA CARTELLA: dest 
[2026-05-27 07:27:24] SPOSTATO: nuovo_nome nuovo_nome 
[2026-05-27 07:27:40] RELOCATO: test.txt segreto.txt
```
## sequenza di test rapido
per verificare subito il funzionamento, apri un secondo terminale, entra nella cartella monitorata con il comando cd /tmp e digita questa sequenza:

1. mkdir cartella_test (genera l'evento aggiunta cartella)
2. touch file_prova.txt (genera l'evento aggiunto file)
3. rm file_prova.txt (genera l'evento rimosso file)
4. rmdir cartella_test (genera l'evento rimosso cartella)
5. touch nome (crea il file iniziale per la rinomina)
6. mv nome nuovo_nome (genera l'evento rinominato)
7. mkdir dest (crea la cartella di destinazione per lo spostamento)
8. mv nuovo_nome dest/ (genera l'evento spostato)
9. touch test.txt (crea il file iniziale per la relocation)
10. mv test.txt dest/segreto.txt (genera l'evento relocato con cambio di nome e cartella)
