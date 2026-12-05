#include "lists.h"

/**
 * free_list - frees a list_t linked list
 * @head: pointer to the first node of the list
 *
 * Description: Iterates through each node starting from @head,
 * saves the pointer to the next node before freeing the current one,
 * and stops safely when reaching NULL.
 */
void free_list(list_t *head)
{
	list_t *current = head;
	list_t *next_node;

	while (current != NULL)
	{
		next_node = current->next;
		free(current->str);
		free(current);
		current = next_node;
	}

}
