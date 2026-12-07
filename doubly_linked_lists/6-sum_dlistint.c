#include "lists.h"

/**
 * sum_dlistint - sums all data (n) in a dlistint_t list
 * @head: pointer to the head of the list
 *
 * Return: sum of all n values, or 0 if list is empty
 */
int sum_dlistint(dlistint_t *head)
{
	int sum = 0;
	dlistint_t *current = head;

	while (current != NULL)
	{
		sum += current->n;
		current = current->next;
	}

	return (sum);
}
