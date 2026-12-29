#include "../game/runtime_string.h"
#include "../game/server_browser.h"

/* Compares the texts of two items of the table of shared texts. */
int GsServer_CompareSharedStrings(void *a, void *b) {
    return Runtime_CompareIgnoringCase(((GsSharedString *)a)->text,
                                       ((GsSharedString *)b)->text);
}
