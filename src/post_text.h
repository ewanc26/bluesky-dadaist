/** post_text.h — assembles the text of a post. */

#ifndef DADA_POST_TEXT_H
#define DADA_POST_TEXT_H

#include <stddef.h>

/* app.bsky.feed.post limits, plus one byte for the terminator. */
#define DADA_POST_MAX_GRAPHEMES 300
#define DADA_POST_CAP 3001

/* Writes prefix followed by body into out. Returns 0 if there is nothing to post. */
int dada_compose_post(char *out, size_t cap, const char *prefix, const char *body);

#endif
