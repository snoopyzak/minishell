#include "xd.h"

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

t_command *parse_tokens(t_token *tokens, int *has_pipe)
{
    t_command *cmds = NULL;

    if (tokens && ft_strcmp(tokens->value, "|") == 0) // pipe at the beginning
    {
        write(2, "parse error: empty command before pipe\n", 39);
        return (NULL);
    }
    *has_pipe = 0;
    while (tokens)
    {
        t_command *cmd = ft_calloc(1, sizeof(t_command));
        if (!cmd)
            return (NULL);
        while (tokens && ft_strcmp(tokens->value, "|") != 0)
        {
            if (is_redir(tokens->value))
            {
                int type = redir_type(tokens->value);
                tokens = tokens->next;
                if (!tokens || is_redir(tokens->value) || ft_strcmp(tokens->value, "|") == 0)
                {
                    write(2, "parse error: invalid redirection\n", 33);
                    return (NULL);
                }
                if (type == REDIR_HEREDOC)
                {
                    char *tmp_file = create_here_doc(tokens->value);
                    if (!tmp_file)
                    {
                        write(2, "heredoc error\n", 14);
                        return (NULL);
                    }
                    cmd->redirects = add_redir(cmd->redirects, tmp_file, type);
                    free(tmp_file);
                }
                else
                    cmd->redirects = add_redir(cmd->redirects, tokens->value, type);
            }
            else
                cmd->argv = argv_add(cmd->argv, expand_var(tokens->value));
            tokens = tokens->next;
        }
        cmds = add_command(cmds, cmd);
        // pipe at the end or double pipe
        if (tokens && (!tokens->next || ft_strcmp(tokens->next->value, "|") == 0))
        {
            write(2, "parse error: empty command after pipe\n", 38);
            return (NULL);
        }
        if (tokens)
        {
            *has_pipe = 1;
            tokens = tokens->next; // skip '|'
        }
    }
    return (cmds);
}
