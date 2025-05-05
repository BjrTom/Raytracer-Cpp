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

SRC			=	Main.cpp Point3D.cpp Vector3D.cpp Sphere.cpp Rectangle3D.cpp \

SRC			:=	$(addprefix src/, $(SRC))

OBJ			=	$(SRC:.cpp=.o)

all: $(NAME) $(GAMES) $(GRAPHICALS)

$(NAME): $(OBJ)
	$(CXX) -o $@ $^ $(LDFLAGS)
clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

debug: CXXFLAGS += -g3
debug: $(NAME)
	./$(NAME) $(args)

.PHONY: all clean fclean re
