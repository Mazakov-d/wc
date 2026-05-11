
NAME = wc
SRC = src/main.c
OBJ = .obj/main.o
INC = -I src/include
CC = gcc
CFLAGS = -Wall -Wextra -Werror $(INC)
RM = rm -rf

all: $(NAME)

$(OBJ): $(SRC)
	@mkdir -p .obj
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)
	$(RM) .obj

re: fclean all

.PHONY: all clean fclean re
