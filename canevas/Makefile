INCLUDE_DIR = include
OBJ_DIR = obj
SRC_DIR = src

CC = gcc
CFLAGS = -Wall -Wextra -c -I$(INCLUDE_DIR)

PROG = test

_DEPS = util.h
DEPS = $(patsubst %,$(INCLUDE_DIR)/%,$(_DEPS))

_OBJ= util.o
OBJ = $(patsubst %,$(OBJ_DIR)/%,$(_OBJ))

.PHONY: all run clean delete cleanall

all : $(PROG)

run : $(PROG)
	./$(PROG) $(a) $(b)

clean :
	rm -f $(OBJ_DIR)/*.o

delete :
	rm -f $(PROG)

cleanall : clean delete

$(OBJ_DIR)/%.o : $(SRC_DIR)/%.c $(DEP)
	$(CC) $(CFLAGS) -o $@ $<

$(PROG) : $(OBJ) $(OBJ_DIR)/main.o
	$(CC) -o $@ $^ -lm
