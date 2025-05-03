#include "minishell.h"

void	free_tokens(t_token *tokens)
{
    t_token *tmp;

    while (tokens)
    {
        tmp = tokens->next;
        free(tokens->value);
        free(tokens);
        tokens = tmp;
    }
}

void	free_commands(t_command *cmds)
{
    t_command *tmp;
    int i;

    while (cmds)
    {
        tmp = cmds->next;
        i = 0;
        if (cmds->argv)
        {
            while (cmds->argv[i])
                free(cmds->argv[i++]);
            free(cmds->argv);
        }
        free(cmds);
        cmds = tmp;
    }
}
