
#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * store_init - Initializes a store
 * @st: Pointer to the store
 */
void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

/**
 * node_create - Creates a new store node
 * @s: Pointer to the session
 *
 * Return: New node, or NULL on failure
 */
static node_t *node_create(session_t *s)
{
	node_t *n;

	n = malloc(sizeof(*n));
	if (!n)
		return (NULL);

	n->sess = s;
	n->next = NULL;
	return (n);
}

/**
 * store_add - Adds a session to the store
 * @st: Pointer to the store
 * @s: Session to add
 *
 * Return: 1 on success, 0 on failure
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	if (!s)
		return (0);

	if (!st || !s->id)
	{
		session_destroy(s);
		return (0);
	}

	cur = st->head;
	while (cur)
	{
		if (cur->sess == s)
			return (0);

		if (cur->sess && cur->sess->id &&
		    strcmp(cur->sess->id, s->id) == 0)
		{
			session_destroy(s);
			return (0);
		}
		cur = cur->next;
	}

	n = node_create(s);
	if (!n)
	{
		session_destroy(s);
		return (0);
	}

	n->next = st->head;
	st->head = n;
	return (1);
}

/**
 * store_get - Finds a session by ID
 * @st: Pointer to the store
 * @id: Session identifier
 *
 * Return: Session pointer, or NULL if not found
 */
session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (!st || !id)
		return (NULL);

	cur = st->head;
	while (cur)
	{
		if (cur->sess && cur->sess->id &&
		    strcmp(cur->sess->id, id) == 0)
			return (cur->sess);
		cur = cur->next;
	}
	return (NULL);
}

/**
 * store_delete - Removes a session from the store
 * @st: Pointer to the store
 * @id: Identifier of the session to delete
 * @out: Receives the removed session if not NULL
 *
 * Return: 1 on success, 0 if not found
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;

	if (!st || !id)
		return (0);

	prev = NULL;
	cur = st->head;

	while (cur)
	{
		if (cur->sess && cur->sess->id &&
		    strcmp(cur->sess->id, id) == 0)
		{
			if (prev)
				prev->next = cur->next;
			else
				st->head = cur->next;

			if (out)
				*out = cur->sess;
			else
				session_destroy(cur->sess);

			free(cur);
			return (1);
		}
		prev = cur;
		cur = cur->next;
	}
	return (0);
}

/**
 * store_destroy - Frees all nodes and sessions in a store
 * @st: Pointer to the store
 */
void store_destroy(store_t *st)
{
	node_t *cur;

	if (st == NULL)
		return;

	while (st->head != NULL)
	{
		cur = st->head;
		st->head = cur->next;

		if (cur->sess != NULL)
			session_destroy(cur->sess);

		free(cur);
	}
}

