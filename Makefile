CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -std=c11 -g

SRC     = src/main.c src/grid.c src/rules.c src/display.c src/settings.c
NAME    = gameoflife

TEST_SRC  = tests/test_rules.c src/grid.c src/rules.c src/settings.c
TEST_NAME = test_rules

all: $(NAME)

$(NAME): $(SRC) src/*.h
	$(CC) $(CFLAGS) $(SRC) -o $(NAME)

run: $(NAME)
	./$(NAME)

test: $(TEST_SRC) src/*.h
	$(CC) $(CFLAGS) $(TEST_SRC) -o $(TEST_NAME)
	./$(TEST_NAME)

clean:
	rm -rf $(NAME) $(TEST_NAME) *.dSYM

.PHONY: all run test clean
