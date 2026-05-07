##
## EPITECH PROJECT, 2024
## Makefile Type
## File description:
## Makefile
##

################################ FILES ################################

SRC	=	$(shell find -name "*.c")

OBJ	=	$(SRC:.c=.o)

################################ NAMES ################################

NAME	=	panoramix

CLANG 	= 	epiclang

################################ FLAGS ################################

CFLAGS	=	-W -Wall -Wextra -g3

CPPFLAGS	=	-I ./include

CONCURRENT = -lpthread

############################### COMPILE ###############################

all: $(NAME)

$(NAME): $(OBJ)
	$(CLANG) $(OBJ) -o $(NAME) $(CONCURRENT)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

################################# END #################################
