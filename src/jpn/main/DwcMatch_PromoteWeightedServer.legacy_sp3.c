#include "../game/dwc_search.h"
#include "../game/network_text.h"

/* DwcMatch_PromoteWeightedServer: choose one of the consoles found and put it first in the list, by giving it the
 * best rating. The choice is random, but the front of the list has better chances. */
#include "../game/dwc_session.h"

enum { MAX_CHOICES = 6 };

#define BROWSER (DWC_MATCH->browser)

extern const int gDwcMatchServerPickWeights[];           /* chances by place in the list: 3, 3, 2, 2, 1, 1 */

struct GsServer;

extern int GsBrowser_GetServerCount(struct GsBrowser *browser);
extern struct GsServer *GsBrowser_GetServer(struct GsBrowser *browser, int index);
extern unsigned int Dwc_GetRandomValue(unsigned int limit);
struct GsServer;
extern int GsServer_GetIntField(struct GsServer *server, const unsigned char *name, int fallback);
extern void GsServer_SetIntField(void *server, void *name, int value);
extern void GsBrowser_SortServers(struct GsBrowser *browser, int ascending, char *sortKey,
                                  int mode);

void DwcMatch_PromoteWeightedServer(void) {
    int i;
    unsigned int roll;
    int bestRating;
    int sum;
    int chosen;
    int previous;
    int percent;
    int bounds[MAX_CHOICES];

    bestRating = 0;
    sum = 0;
    if (GsBrowser_GetServerCount(BROWSER) <= 1) {
        return;
    }
    for (i = 0; i < GsBrowser_GetServerCount(BROWSER); i++) {
        int rating = GsServer_GetIntField(GsBrowser_GetServer(BROWSER, i), (unsigned char *)gDwcMatchEvalKeyName, -1);

        if (rating > bestRating) {
            bestRating = rating;
        }
        sum += gDwcMatchServerPickWeights[i];
    }
    roll = Dwc_GetRandomValue(100);
    for (chosen = 0; chosen < GsBrowser_GetServerCount(BROWSER); chosen++) {
        if (chosen == GsBrowser_GetServerCount(BROWSER) - 1) {
            break;
        }
        if (chosen > 0) {
            previous = bounds[chosen - 1];
        } else {
            previous = 0;
        }
        percent = gDwcMatchServerPickWeights[chosen] * 100 / sum;
        bounds[chosen] = percent + previous;
        if (roll < (unsigned int)bounds[chosen]) {
            break;
        }
    }
    if (bestRating < 0x7fffffff) {
        bestRating++;
    }
    GsServer_SetIntField(GsBrowser_GetServer(BROWSER, chosen), (unsigned char *)gDwcMatchEvalKeyName, bestRating);
    GsBrowser_SortServers(BROWSER, 0, (char *)gDwcMatchEvalKeyName, 0);
}
