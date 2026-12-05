#include "lists.h"

/**
 * add_node_end - adds a node at the end
 * @head: address of the head pointer
 * @str: string to duplicate
 *
 * Return: new node or NULL
 */
list_t *add_node_end(list_t **head, const char *str)
{
	list_t *new, *current;
	unsigned int len = 0;

	if (head == NULL || str == NULL)
		return (NULL);

	new = malloc(sizeof(list_t));
	if (new == NULL)
		return (NULL);

	new->str = strdup(str);
	if (new->str == NULL)
	{
		free(new);
		return (NULL);
	}

	while (str[len] != '\0')
		len++;

	new->len = len;
	new->next = NULL;

	if (*head == NULL)
	{
		*head = new;
		return (new);
	}

	current = *head;
	while (current->next != NULL)
		current = current->next;

	current->next = new;

	return (new);
}
