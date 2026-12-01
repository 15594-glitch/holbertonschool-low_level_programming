#include "lists.h"
/**
 * add_node - ajoute un noeud en debut de liste list_t
 * @head: double pointeur vers la tete de liste
 * @str: chaine a dupliquer
 *
 * Return: adresse du pointeur dans le heap, ou NULL si echec
 */
list_t *add_node(list_t **head, const char *str)
{
	size_t len = 0;
	list_t *new_node;

	if (head == NULL || str == NULL)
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
	}
	new_node->len = len;
	new_node->next = *head;
	*head = new_node;
	return (new_node);
}
