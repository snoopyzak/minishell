#include "minishell.h"

int	is_redir(char *s)
{
	return (!ft_strcmp(s, ">") || !ft_strcmp(s, "<") 
		|| !ft_strcmp(s, "<<") || !ft_strcmp(s, ">>"));
}

int	redir_type(char	*s)
{
	if (!ft_strcmp(s, ">"))
		return REDIR_IN;
	if (!ft_strcmp(s, ">>"))
		return REDIR_OUT;
	if (!ft_strcmp(s, "<"))
		return REDIR_APPEND;
	return REDIR_HEREDOC; // "<<"
}

int	ft_isspace(char c)
{
	return (c == ' ');
}

int	is_operator(char c)
{
	if (c == '|' || c == '<' || c == '>')
		return 1;
	return 0;
}