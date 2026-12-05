
#include <stdlib.h>
#include "lists.h"

/**
 * free_list - Frees all nodes of a list_t list
 * @head: Pointer to the first node
 */
void free_list(list_t *head)
{
	list_t *temp;

	while (head != NULL)
	{
		temp = head->next;
		free(head->str);
		free(head);
		head = temp;
	}
}

