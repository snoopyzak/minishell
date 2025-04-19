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

t_redirect	*add_redir(t_redirect *list, char *filename, int type)
{
	t_redirect	*new = malloc(sizeof(t_redirect));
	new->filename = filename;
	new->type = type;
	new->next = NULL;
	if (!list)
		return new;
	t_redirect	*tmp = list;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
	return (list);
}

char	**argv_add(char **argv, char *word){};

t_command	*add_command(t_command *list, t_command *new)
{
	if (!list)
		return new;
	t_command *tmp = list;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
	return (list);
}

t_command	*parse_tokens(t_token *tokens){};