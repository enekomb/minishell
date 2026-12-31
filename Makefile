# **************************************************************************** #
#                                                                              #
#                                                          :::      ::::::::   #
#   Makefile                                             :+:      :+:    :+:   #
#                                                      +:+ +:+         +:+     #
#   By: ngastana <ngastana@student.42urduliz.c       +#+  +:+       +#+        #
#                                                  +#+#+#+#+#+   +#+           #
#   Created: 2024/04/03 14:58:43 by ngastana            #+#    #+#             #
#   Updated: 2026/12/30 15:00:00 by ngastana           ###   ########.fr       #
#                                                                              #
# **************************************************************************** #

NAME		= minishell
CC			= cc
CFLAGS		= -Wall -Wextra -Werror
LIBFT		= libft/libft.a
BUILD		= build
SOURCES		= main.c \
			  builtins/cd.c \
			  builtins/echo.c \
			  builtins/env.c \
			  builtins/exit.c \
			  builtins/export.c \
			  builtins/pwd.c \
			  builtins/unset.c \
			  environment/change_variables.c \
			  environment/read_variables.c \
			  executor/arguments.c \
			  executor/command_signals.c \
			  executor/execute.c \
			  executor/find_builtin.c \
			  executor/open_heredoc.c \
			  executor/redirections.c \
			  executor/run_command.c \
			  executor/start_commands.c \
			  lexer/characters.c \
			  lexer/read_tokens.c \
			  lexer/tokens.c \
			  parser/check_syntax.c \
			  parser/expand_variables.c \
			  parser/expand_word.c \
			  parser/expand_words.c \
			  parser/parse.c \
			  parser/read_heredocs.c \
			  shell/shell.c \
			  shell/signals.c \
			  shell/utils.c
OBJECTS		= $(SOURCES:%.c=$(BUILD)/%.o)

# On a Mac, readline comes from Homebrew: make READLINE=$(brew --prefix readline)
ifdef READLINE
CFLAGS		+= -I$(READLINE)/include
LINK_FLAGS	= -L$(READLINE)/lib
endif

all: $(NAME)

$(NAME): $(OBJECTS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJECTS) $(LIBFT) $(LINK_FLAGS) -lreadline -o $@

$(BUILD)/%.o: %.c minishell.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	$(MAKE) -C libft

test: $(NAME)
	python3 test/test_minishell.py

clean:
	rm -rf $(BUILD)
	$(MAKE) -C libft clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C libft fclean

re: fclean
	$(MAKE) all

.PHONY: all test clean fclean re
