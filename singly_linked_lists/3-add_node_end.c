#include "lists.h"

/**
 * add_node_end- ajoute un noeud a la fin de la liste list_t
 * @head: double pointeur vers la tete de liste
 * @str: chaine a dupliquer
 *
 * Return:the address of the new element, or NULL if it failed
 */
list_t *add_node_end(list_t **head, const char *str)
{
	size_t len = 0;
	list_t *new_node;
	list_t *current;

	if (head == NULL || str == NULL )
		return (NULL);

	new_node = malloc(sizeof(list_t));

		if (new_node == NULL)
			return (NULL);
	new_node->str = strdup(str);

	if (new_node->str == NULL)
		{
		free(new_node);
		return (NULL);
		}
	while (*(str + len) != '\0')
	{
		len++;
		new_node->len = len;
	}
	if (*head == NULL)
	{
		*head = new_node;
		return (new_node);
	}
	current = *head;
	while (current->next != NULL)
		current = current->next;

	current->next = new_node;
	return (new_node);
}
