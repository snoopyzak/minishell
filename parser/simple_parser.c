#include <stdlib.h>
#include <string.h>

typedef struct s_redirect {
	char	*filename;
	int		type; // (0: >, 1: >>, 2: <, 3: <<)
	struct s_redirect	*next;
}	t_redirect;

typedef struct s_command {
	char	**argv;
	t_redirect	*redirects; // linked list of redirections
	struct s_command *next; // for pipelines
}	t_command;

int	is_redir(char *s)
{
	return (!strcmp(s, ">") || !strcmp(s, "<") 
		|| !strcmp(s, "<<") || !strcmp(s, ">>"));
}

int	redir_type(char	*s)
{
	if (!strcmp(s, ">"))
		return 0;
	if (!strcmp(s, ">>"))
		return 1;
	if (!strcmp(s, "<"))
		return 2;
	return 3; // "<<"
}