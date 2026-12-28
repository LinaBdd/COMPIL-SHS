CC     = gcc
CFLAGS = -Wall -Wextra

FICHIERS = grammar.c first_follow.c table_m.c lexer.c parser.c errors.c main.c

analyseur: $(FICHIERS)
	$(CC) $(CFLAGS) -o analyseur $(FICHIERS)

test_errors: grammar.c errors.c test_errors.c
	$(CC) $(CFLAGS) -o test_errors grammar.c errors.c test_errors.c
	./test_errors

clean:
	rm -f analyseur test_errors