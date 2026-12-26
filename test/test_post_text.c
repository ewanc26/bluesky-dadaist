#include "post_text.h"
#include "test.h"

#include <wolfram/richtext.h>

#include <string.h>

/* Repeats unit, space-separated, count times. */
static void words(char *buf, const char *unit, int count)
{
    buf[0] = '\0';
    for (int i = 0; i < count; i++) {
        if (i)
            strcat(buf, " ");
        strcat(buf, unit);
    }
}

static void test_short_post_is_unchanged(void)
{
    char out[DADA_POST_CAP];
    TEST_CHECK(dada_compose_post(out, sizeof(out), "oracle:\n", "crème brûlée"));
    TEST_CHECK(strcmp(out, "oracle:\ncrème brûlée") == 0);
}

static void test_long_post_drops_whole_words(void)
{
    char body[8192], out[DADA_POST_CAP];
    words(body, "h\xc3\xa9\xc3\xa9", 200); /* "héé" */

    TEST_CHECK(dada_compose_post(out, sizeof(out), "ab:\n", body));
    /* 4 for the prefix, then "héé " repeated: 74 words make 295 + 4 = 299. */
    TEST_CHECK(wf_richtext_grapheme_len(out, strlen(out)) == 299);
    TEST_CHECK(strcmp(out + strlen(out) - 5, "h\xc3\xa9\xc3\xa9") == 0);
}

static void test_nothing_is_posted_when_no_word_fits(void)
{
    char body[1024], out[DADA_POST_CAP];
    memset(body, 'a', 400);
    body[400] = '\0';
    TEST_CHECK(!dada_compose_post(out, sizeof(out), "ab:\n", body));
}

int main(void)
{
    test_short_post_is_unchanged();
    test_long_post_drops_whole_words();
    test_nothing_is_posted_when_no_word_fits();

    TEST_SUMMARY();
}
