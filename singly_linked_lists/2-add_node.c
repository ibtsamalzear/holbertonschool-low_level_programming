
#include "lists.h"
#include <stdlib.h>
#include <string.h>

/**
 * add_node - adds a new node at the beginning of a list
 * @head: pointer to the first node
 * @str: string to duplicate
 *
 * Return: address of the new node, or NULL if it fails
 */
list_t *add_node(list_t **head, const char *str)
{
    list_t *new_node;
    char *copy;
    unsigned int len = 0;

    copy = strdup(str);
    if (copy == NULL)
        return (NULL);

    new_node = malloc(sizeof(list_t));
    if (new_node == NULL)
    {
        free(copy);
        return (NULL);
    }

    while (str[len] != '\0')
        len++;

    new_node->str = copy;
    new_node->len = len;
    new_node->next = *head;
    *head = new_node;

    return (new_node);
}
