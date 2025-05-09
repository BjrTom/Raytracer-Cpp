##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Compiles
##

CXX			=	g++

CXXFLAGS	+=  -std=c++20 -Wall -Wextra

CPPFLAGS	+=	-iquote include

LDFLAGS		=	-lconfig++

RM			?=	rm -f

NAME		=	raytracer

SRC			=	Main.cpp Sphere3D.cpp IAObject.cpp RayConfig.cpp

SRC			:=	$(addprefix src/, $(SRC))

OBJ			=	$(SRC:.cpp=.o)


all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) -o $@ $^ $(LDFLAGS)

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
