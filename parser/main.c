#include "minishell.h"

// define global variable
int	g_exit_status = 0;

int	main(void)
{
	char	*line;
	t_token	*tokens;
	t_command *cmds;
	int		has_pipe;

	while (1)
	{
		setup_signals();
		write(1, "minishell$ ", 11);
		line = get_next_line(0); // no readline, works with ctrl-D too
		if (!line)
		{
			write(1, "exit\n", 5);
			break;
		}
		if (line[0] == '\n')
		{
			free(line);
			continue;
		}
		tokens = tokenize(line); // your tokenizer
		cmds = parse_tokens(tokens, &has_pipe); // your parser
		if (cmds && cmds->argv && cmds->argv[0])
		{
			if (ft_strcmp(cmds->argv[0], "echo") == 0 && cmds->argv[1])
			{
				write(1, cmds->argv[1], ft_strlen(cmds->argv[1]));
				write(1, "\n", 1);
				g_exit_status = 0;
			}
			else
			{
				write(2, "Command not found\n", 18);
				g_exit_status = 127;
			}
		}
		else
			g_exit_status = 2;

		// Free everything
		free(line);
		free_tokens(tokens);
		free_commands(cmds);
	}
	return (0);
}
