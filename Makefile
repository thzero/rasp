#----------------------------------------------------------------------------
# RASP - Rocket Altitude Simulation Program
#----------------------------------------------------------------------------
CC = gcc  

# OpSys = { MSDOS, UNIX, VMS }

OpSys = UNIX

INCLUDES = rasp.h n.h units.h

CCFLAGS = -Wimplicit-int -Wimplicit-function-declaration
CFLAGS = 

.c.o:
	$(CC) $(CCFLAGS) -D$(OpSys) -c $*.c

all:  rasp raspinfo

rasp: rasp.o n.o units.o pathproc.o parse.o $(INCLUDES)
	$(CC) $(CFLAGS) -D$(OpSys) -o rasp rasp.o n.o units.o pathproc.o parse.o -lm
	strip rasp
 
ntst: n.o units.o parse.o $(INCLUDES)
	$(CC) $(CFLAGS) -D$(OpSys) -o ntst n.o units.o parse.o -lm
	strip ntst

raspinfo: raspinfo.o
	$(CC) $(CFLAGS) -D$(OpSys) -o raspinfo raspinfo.o -lm
	strip raspinfo

rasp.o:  rasp.c rasp.h n.h units.h pathproc.h parse.h
n.o:     n.c    rasp.h n.h units.h pathproc.h parse.h
units.o: units.c units.h parse.h
pathproc.o: pathproc.c pathproc.h parse.h
parse.o: parse.c parse.h

clean:	
	rm -f *.o rasp ntst raspinfo

