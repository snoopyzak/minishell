#include "xd.h"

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

char	**argv_add(char **argv, char *word)
{
	int	i = 0;
	while (argv && argv[i])
		i++;
	char	**new_argv = malloc(sizeof(char *) * (i + 2));
	int	j = 0;
	while (j < i)
	{
		new_argv[j] = argv[j];
		j++;
	}
	new_argv[i] = word;
	new_argv[i + 1] = NULL;
	free(argv);
	return (new_argv);
}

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

t_command	*parse_tokens(t_token *tokens)
{
	t_command	*cmds = NULL;
	t_command	*cur = NULL;

	while (tokens)
	{
		t_command	*cmd = calloc(1, sizeof(t_command));

		while (tokens && strcmp(tokens->value, "|") != 0)
		{
			if (is_redir(tokens->value))
			{
				int	type = redir_type(tokens->value);
				tokens = tokens->next;
				if (!tokens)
					break ;
				cmd->redirects = add_redir(cmd->redirects, tokens->value, type);
			}
			else
				cmd->argv = argv_add(cmd->argv, tokens->value);
			tokens = tokens->next;
		}
		cmds = add_command(cmds, cmd);
		if (tokens)
			tokens = tokens->next; // skip '|'
	}
	return (cmds);
}