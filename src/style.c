#include <stdlib.h>
#include <strings.h>

#include "style.h"

static inline int bsearch_compar(const void *a, const void *b)
{
    return strcasecmp((char *)a, *(char **)b);
}

int style_to_ansi_code(const char *style)
{
    static const struct {
        char *name;
        int code;
    } styles[] = {
        // pre-sorted for binary search
        {"bold", 1},
        {"faint", 2},
        {"italic", 3},
        {"overline", 53},
        {"strike", 9},
        {"underline", 4},
    };
    typeof(*styles) *match =
        bsearch(style, styles, sizeof(styles) / sizeof(*styles), sizeof(*styles), bsearch_compar);

    if (match)
        return match->code;

    return -1;
}
