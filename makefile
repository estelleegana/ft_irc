#nom de l'executable
NAME = ircserv

#compilateur
CC = c++

#flags
FLAGS = -Wall -Wextra -Werror -std=c++98 -g3

#fichiers sources
SRCS = Channel.cpp \
	Client.cpp \
	Commands.cpp \
	main.cpp \
	Server.cpp \

#creation d'objets a partir des fichiers sources
OBJS = $(SRCS:.cpp=.o)

%.o: %.cpp
	$(CC) $(FLAGS) -c $< -o $@

#compilations
all: $(OBJS)
	$(CC) $(FLAGS) -o $(NAME) $(OBJS)

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -rf $(NAME)

re: fclean all