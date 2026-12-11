#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

#define INP_BFR_SZ 512

#define STATE_QUIT 0
#define STATE_COMMAND 1
#define STATE_INPUT 2

struct ListNode
{
    int dummy;
    struct ListNode *next;
    struct ListNode *prev;
    char data[INP_BFR_SZ];
};

struct Command
{
    char *argv[7];
    int argc;
};

int do_command(struct ListNode **cursor, char *input_buffer)
{

    /* parse out command and arguments */
    int i;
    struct ListNode *current = *cursor;
    struct Command command = {0};

    command.argv[0] = strtok(input_buffer, " ");
    if (command.argv[0] == NULL)
    {
        /* TODO :: fix this edge case */
        return STATE_COMMAND;
    }

    for (i = 1; i < 7; i++)
    {
        command.argv[i] = strtok(NULL, " ");
        if (command.argv[i] != NULL)
        {
            command.argc++;
        }
    }

    /*
    sometimes strtok returns \n terminated strings, these are a hastle
    to deal with for conversions and comparisons, and not relevant to the data
    we want to represent. remove it
    */
    for (i = 0; i < 7; i++)
    {
        if (command.argv[i] == NULL)
        {
            continue;
        }

        if (command.argv[i][strlen(command.argv[i]) - 1] == '\n')
        {
            command.argv[i][strlen(command.argv[i]) - 1] = '\0';
        }
    }

    /*
        Select action based on argv[0], the provided command
    */
    if (strcmp(command.argv[0], "q") == 0)
    {
        printf("QUITTING WITHOUT SAVING\n");
        return STATE_QUIT;
    }

    if (strcmp(command.argv[0], "i") == 0)
    {
        if (*cursor == NULL)
        {
            *cursor = malloc(sizeof(struct ListNode));
            memset(*cursor, 0, sizeof(struct ListNode));
            (*cursor)->dummy = 1;
        }

        while ((*cursor)->next != NULL)
        {
            *cursor = (*cursor)->next;
        }

        return STATE_INPUT;
    }

    if (strcmp(command.argv[0], "p") == 0)
    {
        if (!current)
        {
            /* TODO :: Warn about empty buffer maybe ?? */
            return STATE_COMMAND;
        }

        while (current->prev != NULL)
        {
            current = current->prev;
        }

        while (current != NULL && current->dummy <= 0)
        {
            printf("%s", current->data);
            current = current->next;
        }
    }

    return STATE_COMMAND;
}

int do_input(struct ListNode **cursor, char *input_buffer)
{
    if (*cursor == NULL)
    {
        /* TODO :: handle this in a better way*/
        return STATE_COMMAND;
    }

    if (strcmp(input_buffer, ".\n") == 0)
    {
        return STATE_COMMAND;
    }

    struct ListNode *new = malloc(sizeof(struct ListNode));
    memset(new, 0, sizeof(struct ListNode));
    memcpy(new->data, input_buffer, INP_BFR_SZ);

    struct ListNode *p = (*cursor)->prev;
    struct ListNode *n = *cursor;

    n->prev = new;
    new->next = n;

    if (p)
    {
        p->next = new;
    }
    new->prev = p;

    return STATE_INPUT;
}

int main(int argc, char *argv[])
{
    char input_buffer[INP_BFR_SZ];
    struct ListNode *cursor = NULL;
    int state = STATE_COMMAND;

    while (state > STATE_QUIT)
    {
        if (state == STATE_COMMAND)
        {
            printf(">> ");
            memset(input_buffer, 0, INP_BFR_SZ);
            if (fgets(input_buffer, INP_BFR_SZ, stdin) == NULL)
            {
                /* TODO :: Handle faulty reads ...*/
                return 1;
            }
            state = do_command(&cursor, input_buffer);
        }

        if (state == STATE_INPUT)
        {
            memset(input_buffer, 0, INP_BFR_SZ);
            if (fgets(input_buffer, INP_BFR_SZ, stdin) == NULL)
            {
                /* TODO :: Handle faulty reads ...*/
                return 1;
            }
            state = do_input(&cursor, input_buffer);
        }
    }

    return 0;
}
