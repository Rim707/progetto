# makefile semplice per compilare il progetto alfred

# cartelle
INC = ../include
SRC = .
OUT = alfred

# compilatore e flag
CC = gcc
CFLAGS = -Wall -Wextra -I $(INC)

# file oggetto
OBJS = main.o watcher.o reporter.o event_parser.o

# regola principale
all: $(OUT)

# link finale
$(OUT): $(OBJS)
	$(CC) $(OBJS) -o $(OUT)

# regole di compilazione
main.o: main.c $(INC)/watcher.h $(INC)/reporter.h $(INC)/event_parser.h
	$(CC) $(CFLAGS) -c main.c

watcher.o: watcher.c $(INC)/watcher.h $(INC)/reporter.h
	$(CC) $(CFLAGS) -c watcher.c

reporter.o: reporter.c $(INC)/reporter.h
	$(CC) $(CFLAGS) -c reporter.c

event_parser.o: event_parser.c $(INC)/event_parser.h
	$(CC) $(CFLAGS) -c event_parser.c

# pulizia
clean:
	rm -f *.o $(OUT)

# pulizia totale
clean_all:
	rm -f *.o $(OUT) ../report.txt ../areport.txt

