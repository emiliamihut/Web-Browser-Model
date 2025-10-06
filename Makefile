CC = gcc
CFLAGS = -Wall -Wextra
LDFLAGS = -lm
SOURCES = $(wildcard *.c)
OBJECTS = $(SOURCES:.c=.o)
EXEC = tema1

build: clean $(EXEC)

$(EXEC): $(OBJECTS)
	@$(CC) $(OBJECTS) -o $(EXEC) $(LDFLAGS)
	@echo "++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++"
	@echo "Done compiling, created executable: $(EXEC)"
	@echo "------------------------------------------------------------"

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@

run: $(EXEC)
	@./$(EXEC)

clean:
	rm -f $(OBJECTS) $(EXEC)
	@echo "Cleaned up object files and executable"

