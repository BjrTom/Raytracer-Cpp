##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Compiles
##

CXX			=	g++

CXXFLAGS	+=  -std=c++20 -Wall -Wextra -Werror

CPPFLAGS	+=	-iquote include

RM			?=	rm -f

NAME		=	raytracer

SRC			=	Main.cpp Sphere3D.cpp IAObject.cpp

SRC			:=	$(addprefix src/, $(SRC))

OBJ			=	$(SRC:.cpp=.o)


all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) -o $@ $^

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

run: $(NAME)
	./$(NAME) $(args)

debug: CXXFLAGS += -g3
debug: re run


.PHONY: all clean fclean re run debug