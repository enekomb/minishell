/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngastana <ngastana@student.42urduliz.c     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/26 16:40:54 by ngastana          #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by ngastana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft/libft.h"
# include <stdbool.h>
# include <stddef.h>
# include <sys/types.h>

# define SYNTAX_ERROR 2
# define INTERRUPTED 130
/* No one can type it: it separates the words of a variable. */
# define WORD_END '\001'

typedef enum e_token_type
{
	TOKEN_WORD,
	TOKEN_PIPE,
	TOKEN_INPUT,
	TOKEN_OUTPUT,
	TOKEN_APPEND,
	TOKEN_HEREDOC
}	t_token_type;

/*
** A piece of the line. Only words have text: it stays as it was typed until
** parse() removes the quotes and replaces the variables, and it is NULL if
** nothing is left. `heredoc` is the text typed after <<.
*/
typedef struct s_token
{
	t_token_type	type;
	char			*text;
	char			*heredoc;
	struct s_token	*next;
}	t_token;

/*
** Lists of NAME=value that end with NULL. `environment` is what the commands
** receive and `exported` what "export" shows, which may have names alone.
*/
typedef struct s_shell
{
	t_token	*tokens;
	char	**environment;
	char	**exported;
	bool	is_exiting;
}	t_shell;

/* All of them return the exit status. arguments[0] is the name. */
typedef int	(*t_builtin)(t_shell *shell, char **arguments);

/* The signal handlers need it too, so it cannot be inside t_shell. */
extern int	g_exit_status;

/* shell */
bool		start_shell(t_shell *shell, char **environment);
void		free_shell(t_shell *shell);
int			print_error(const char *where, const char *what, int status);
void		free_list(char **list);
char		*join_and_free(char *first, char *second);
void		listen_to_signals_at_prompt(void);
void		listen_to_signals_in_heredoc(void);

/* lexer */
t_token		*read_tokens(const char *input);
bool		add_token(t_token **tokens, t_token_type type, char *text);
void		free_tokens(t_token **tokens);
bool		is_redirection(const t_token *token);
t_token		*find_next_command(t_token *token);
bool		is_space(char character);
bool		is_quote(char character);
bool		is_separator(const char *input);

/* parser */
bool		parse(t_shell *shell);
bool		check_syntax(const t_token *token);
bool		read_heredocs(t_shell *shell);
bool		expand_words(t_shell *shell);
char		*expand_word(const char *word, char **environment, bool is_split);
char		*expand_variables(const char *text, char **environment);

/* executor */
void		ignore_signals(void);
void		restore_signals(void);
void		execute(t_shell *shell);
pid_t		start_commands(t_shell *shell);
void		run_command(t_shell *shell, char **arguments);
char		**collect_arguments(const t_token *token);
bool		apply_redirections(const t_token *token);
int			open_heredoc(const char *text);
t_builtin	find_builtin(const char *name);

/* builtins */
int			run_cd(t_shell *shell, char **arguments);
int			run_echo(t_shell *shell, char **arguments);
int			run_env(t_shell *shell, char **arguments);
int			run_exit(t_shell *shell, char **arguments);
int			run_export(t_shell *shell, char **arguments);
int			run_pwd(t_shell *shell, char **arguments);
int			run_unset(t_shell *shell, char **arguments);

/* environment */
size_t		get_name_length(const char *variable);
int			find_variable(const char *name, char **variables);
char		*get_value(const char *name, char **variables);
char		**copy_variables(char **variables);
void		set_variable(const char *variable, char ***variables);
void		remove_variable(const char *name, char **variables);
void		set_and_export(t_shell *shell, const char *variable);

#endif
