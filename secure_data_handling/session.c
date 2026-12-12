
#include <stdlib.h>
#include <string.h>
#include "session.h"

/**
 * session_create - Creates a new session
 * @id: Session identifier
 * @uid: User identifier
 * @data: Session data
 * @data_len: Length of session data
 *
 * Return: Pointer to new session, or NULL on failure
 */
session_t *session_create(const char *id, unsigned int uid,
			 const unsigned char *data, size_t data_len)
{
	session_t *s;

	if (!id || (data_len > 0 && !data))
		return (NULL);

	s = malloc(sizeof(*s));
	if (!s)
		return (NULL);

	s->id = strdup(id);
	if (!s->id)
	{
		free(s);
		return (NULL);
	}

	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;

	if (data_len > 0)
	{
		s->data = malloc(data_len);
		if (!s->data)
		{
			free(s->id);
			free(s);
			return (NULL);
		}
		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	}
	return (s);
}

/**
 * session_set_data - Safely updates session data
 * @s: Pointer to the session
 * @data: New data buffer
 * @data_len: Length of the new data
 *
 * Return: 1 on success, 0 on failure
 */
int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *tmp;

	if (s == NULL)
		return (0);

	if (data_len == 0)
	{
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return (1);
	}

	if (data == NULL)
		return (0);

	tmp = malloc(data_len);
	if (tmp == NULL)
		return (0);

	memcpy(tmp, data, data_len);
	free(s->data);
	s->data = tmp;
	s->data_len = data_len;

	return (1);
}

/**
 * session_destroy - Frees a session and its allocated memory
 * @s: Pointer to the session
 */
void session_destroy(session_t *s)
{
	if (!s)
		return;

	free(s->id);
	free(s->data);
	free(s);
}

