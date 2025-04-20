#include "xd.h"

// yes yes yes you know what time it is bruv
char	*expand_var(char *word)
{
	if (!word || word[0] != '$')
		return word;

	char *val = getenv(word + 1);
	if (!val)
		return "";
	// dup so you can safely use in argv
	return ft_strdup(val);
}

char	*create_here_doc(char *delimiter)
{
	char	*filename = ft_strdup("/tmp/here_doc_12345.tmp");
	int		fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if (fd < 0)
		return (NULL);
	char	*line;
	while (1)
	{
		write(1, "> ", 2);
		line = get_next_line(0);
		if (!line)
			break;
		if (!ft_strncmp(line, delimiter, ft_strlen(delimiter)) && line[ft_strlen(delimiter)] == '\n')
		{
			free(line);
			break;
		}
		write(fd, line, ft_strlen(line));
		free(line);
	}
	close(fd);
	return (filename);
}