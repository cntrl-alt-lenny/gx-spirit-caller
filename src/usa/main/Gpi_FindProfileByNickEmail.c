#include "../game/buddy_service.h"

typedef struct {
    char *nick;
    char *email;
    GpProfile **out;
    int isFound;
} NickSearch;

extern int Gpi_MatchProfileByNickEmail(GpConnection **connection, GpProfile *profile, void *arg);

/* Writes the stored profile with this nick and e-mail address to `out`, or null. */
int Gpi_FindProfileByNickEmail(GpConnection **connection, char *nick, char *email, GpProfile **out) {
    NickSearch search;

    search.nick = nick;
    search.email = email;
    search.isFound = 0;
    search.out = out;
    Gpi_VisitProfiles(connection, Gpi_MatchProfileByNickEmail, &search);
    if (search.isFound == 0) {
        *out = 0;
    }
    return 0;
}
