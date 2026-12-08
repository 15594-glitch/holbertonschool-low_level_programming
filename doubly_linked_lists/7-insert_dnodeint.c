#include "lists.h"

/**
 * insert_dnodeint_at_index - inserts a new node at a given position
 * @h: double pointer to the head of the list
 * @idx: index of the position to insert the new node
 * @n: value of the new node
 *
 * Return: the address of the new node, or NULL if it failed
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *current;
	dlistint_t *new_node;
	unsigned int i;

	if (idx == 0)
	{
		return (add_dnodeint(h, n));
	}
	if (h == NULL || *h == NULL)
	{
		return (NULL);
	}
	current = *h;
	for (i = 0; i < (idx - 1) && current != NULL; i++)
	{
		current = current->next;
	}
	if (current == NULL)
	{
		return (NULL);
	}
	new_node = add_dnodeint_end(h, n);
		if (new_node == NULL)
		return (NULL);

	return (new_node);
}
