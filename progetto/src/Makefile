# cartelle
INC = ../include
OUT = alfred

# compilatore e flag
CC = gcc
CFLAGS = -Wall -Wextra -I$(INC)

# file oggetto
OBJS = main.o watcher.o reporter.o event_parser.o

# regola principale
all: $(OUT)

# link finale
$(OUT): $(OBJS)
	$(CC) $(OBJS) -o $(OUT)

# regole di compilazione
main.o: main.c $(INC)/watcher.h $(INC)/reporter.h $(INC)/event_parser.h
	$(CC) $(CFLAGS) -c main.c -o main.o

watcher.o: watcher.c $(INC)/watcher.h $(INC)/reporter.h
	$(CC) $(CFLAGS) -c watcher.c -o watcher.o

reporter.o: reporter.c $(INC)/reporter.h
	$(CC) $(CFLAGS) -c reporter.c -o reporter.o

event_parser.o: event_parser.c $(INC)/event_parser.h
	$(CC) $(CFLAGS) -c event_parser.c -o event_parser.o

# pulizia
clean:
	rm -f *.o $(OUT)

# pulizia totale
clean_all:
	rm -f *.o $(OUT) ../report.txt ../areport.txt
