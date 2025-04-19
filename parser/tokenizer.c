#include <stdlib.h>

typedef struct s_token {
	char	*value;
	struct s_token *next;
}	t_token;

int	is_operator(char c)
{
	if (c == '|' || c == '<' || c == '>')
		return 1;
	return 0;
}

char	*ft_substr(const char *src, int start, int len)
{
	char	*substring;

	substring = (char *)malloc(sizeof(char) * (len+1));
	if (!substring)
		return NULL;
	ft_strncpy(substring, src + start, len);
	substring[len] = '\0';
	return (substring);
}

t_token	*add_token(t_token *last, char *value)
{
	t_token *new = malloc(sizeof(t_token));
	new->value = value;
	new->next = NULL;
	if (last)
		last->next = new;
	return new;
}

int	isspace(char c)
{
	return (c == ' ');
}

t_token	*tokenize(const char *input)
{
	int		i = 0;
	t_token	*head = NULL;
	t_token	*last = NULL;

	while (input[i])
	{
		while (isspace(input[i]))
			i++;
		if (input[i] == '\'' || input[i] == '"')
		{
			char	quote = input[i++];
			int		start = i;
			while (input[i] && input[i] != quote)
				i++;
			char	*val = ft_substr(input, start, i - start);
			last = add_token(last, val);
			if (!head)
				head = last;
			if (input[i])
				i++;
		}
		else if (is_operator(input[i]))
		{
			int	start = i;
			if ((input[i] == '>' || input[i] == '<') && input[i] == input[i+1])
				i += 2;
			else
				i++;
			char	*val = ft_substr(input, start, i - start);
			last = add_token(last, val);
			if (!head)
				head = last;
		}
		else if (input[i])
		{
			int	start = i;
			while (input[i] && !isspace(input[i]) && !is_operator(input[i]) 
				&& input[i] != '\'' && input[i] != '"')
					i++;
			char	*val = ft_substr(input, start, i - start);
			last = add_token(last, val);
			if (!head)
				head = last;
		}
	}
	return (head);
}