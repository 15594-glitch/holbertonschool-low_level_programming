#include "lists.h"

/**
 * print_dlistint - prints all elements of a doubly linked list
 * @h: pointer to the first node of the list
 *
 * Description: prints the value of each node in the list
 * Return: count of nodes printed
 */
size_t print_dlistint(const dlistint_t *h)
{
	size_t count = 0;

	if (h == NULL)
	return (0);

	while (h != NULL)
	{
		printf("%d\n", h->n);
		printf("Address of next node: %p\n", (void *)h->next);
		printf("Address of previous node: %p\n", (void *)h->prev);
		h = h->next;
		count++;
	}
	return (count);
}
