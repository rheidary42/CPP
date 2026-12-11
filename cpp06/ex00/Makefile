CXX			:= c++
CXXDEBUG	:= -g -std=c++11
CXXFLAGS1	:= -Wall -Wextra -Werror -std=c++98

NAME		:= converter

SRCS		:= ScalarConverter.cpp main.cpp utils.cpp
HEADERS 	:= ScalarConverter.hpp utils.hpp

OBJS		:= $(SRCS:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJS) $(HEADERS)
	$(CXX) $(CXXFLAGS1) -o $@ $(OBJS)

debug: $(OBJS) $(HEADERS)
	$(CXX) $(CXXDEBUG) -o $@ $(OBJS)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f converter
	rm -f debug

re: fclean all

.PHONY: all clean fclean re