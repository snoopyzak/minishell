#include "xd.h"

int	is_redir(char *s)
{
	return (!ft_strcmp(s, ">") || !ft_strcmp(s, "<") 
		|| !ft_strcmp(s, "<<") || !ft_strcmp(s, ">>"));
}

int	redir_type(char	*s)
{
	if (!ft_strcmp(s, ">"))
		return 0;
	if (!ft_strcmp(s, ">>"))
		return 1;
	if (!ft_strcmp(s, "<"))
		return 2;
	return 3; // "<<"
}

int	isspace(char c)
{
	return (c == ' ');
}

int	is_operator(char c)
{
	if (c == '|' || c == '<' || c == '>')
		return 1;
	return 0;
}