#include "post_text.h"

#include <wolfram/richtext.h>

#include <stdio.h>
#include <string.h>

int dada_compose_post(char *out, size_t cap, const char *prefix, const char *body)
{
    size_t len = strlen(body);

    /* Drop whole words until the post fits, so no character is ever split. */
    while (len > 0) {
        int n = snprintf(out, cap, "%s%.*s", prefix, (int)len, body);
        if (n > 0 && (size_t)n < cap &&
            wf_richtext_grapheme_len(out, (size_t)n) <= DADA_POST_MAX_GRAPHEMES)
            return 1;

        do {
            len--;
        } while (len > 0 && body[len] != ' ');
    }
    return 0;
}
