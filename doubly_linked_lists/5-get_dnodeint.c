#include "lists.h"

/**
 * get_dnodeint_at_index - gets the nth node of a list
 * @head: head of the list
 * @index: node index
 *
 * Return: node at index, or NULL
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	unsigned int count = 0;

	while (head != NULL)
	{
		if (count == index)
			return (head);
		head = head->next;
		count++;
	}
	return (NULL);
}
