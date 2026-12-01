#include "lists.h"

/**
 * list_len - renvoie le nombre d'éléments d'une liste chaînée
 * @h: pointeur vers la tête de la liste
 *
 * Return: le nombre d'éléments dans la liste
 */
size_t list_len(const list_t *h)
{
	size_t count = 0;

	while (h != NULL)
	{
		count++;
		h = h->next;
	}

	return (count);
}
