#ifndef MINISHELL_H
# define MINISHELL_H

#include "../libft/libft.h"
#include "../get_next_line/get_next_line.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>

#define	REDIR_IN 0
#define	REDIR_OUT 1
#define	REDIR_APPEND 2
#define	REDIR_HEREDOC 3

extern int	g_exit_status;

typedef struct s_token {
	char	*value;
	struct s_token *next;
}	t_token;

typedef struct s_redirect {
	char	*filename;
	int		type; // (0: >, 1: >>, 2: <, 3: <<)
	struct s_redirect	*next;
}	t_redirect;

typedef struct s_command {
	char	**argv; // command
	t_redirect	*redirects; // linked list of redirections
	struct s_command *next; // for pipelines
}	t_command;

char		*expand_var(char *word);
char		*create_here_doc(char *delimiter);
int			is_redir(char *s);
int			redir_type(char	*s);
int			ft_isspace(char c);
int			is_operator(char c);
void		setup_signals(void);
void		handle_sigint(int sig);
t_token     *tokenize(char *line);
t_command   *parse_tokens(t_token *tokens, int *has_pipe);
// void        free_tokens(t_token *tokens);
// void        free_commands(t_command *cmds);

#endif