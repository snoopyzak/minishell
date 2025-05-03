#include "minishell.h"

// yes yes yes you know what time it is bruv
char	*expand_var(char *word)
{
	char	*inner;
	char	*val;
	int		len;

	if (!word)
		return (NULL);
	if (word[0] == '$' && word[1] == '?')
		return (ft_itoa(g_exit_status)); // TODO! free result since itoa allocated mem!
	len = ft_strlen(word);
	if (word[0] == '\'' && word[len - 1] == '\'')
	{
		// single quotes: no expansion, strip quotes
		return (ft_strndup(word + 1, len - 2));
	}
	else if (word[0] == '"' && word[len - 1] == '"')
	{
		// double quotes: strip quotes and expand if starts with $
		inner = ft_strndup(word + 1, len - 2);
		if (inner && ft_strncmp(inner, "$?", 2) == 0 && inner[2] == '\0')
		{
			free(inner);
			return (ft_itoa(g_exit_status));
		}
		if (inner && inner[0] == '$')
		{
			val = getenv(inner + 1);
			free(inner);
			if (val)
				return (ft_strdup(val));
			else
				return (ft_strdup(""));
		}
		// no variable to expand, return as is
		return (inner);
	}
	else if (word[0] == '$')
	{
		// unquoted variable
		val = getenv(word + 1);
		if (val)
			return (ft_strdup(val));
		else
			return (ft_strdup(""));
	}
	// not a variable, return a copy of the word
	return (ft_strdup(word));
}
