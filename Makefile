CC=gcc
CFLAGS=-c -Wall -g
LDFLAGS=
SOURCES= Bank_Server.c Bank_Client.c
OBJECTS=$(SOURCES:.c=.o)
SERVER_OBJECTS= Bank_Server.o
CLIENT_OBJECTS= Bank_Client.o
EXECUTABLES= server client

all: $(SOURCES) $(EXECUTABLES)

# pull in dependency info for *existing* .o files
-include $(OBJECTS:.o=.d)

server: $(SERVER_OBJECTS)
	$(CC) $(SERVER_OBJECTS) $(LDFLAGS) -o $@

client: $(CLIENT_OBJECTS)
	$(CC) $(CLIENT_OBJECTS) $(LDFLAGS) -o $@

.c.o:
	$(CC) $(CFLAGS) $< -o $@
	$(CC) -MM $< > $*.d

clean:
	rm -rf $(OBJECTS) $(EXECUTABLES) *.d