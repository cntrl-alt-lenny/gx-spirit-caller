#include "../game/buddy_profiles.h"
#include <runtime/string_compare.h>
#include "../game/buddy_service.h"
#include "game/types.h"

typedef struct {
    char *nick;
    char *email;
    GpProfile **out;
    int isFound;
} NickSearch;

/* A GpProfileVisitor: returns 0, which ends the visit, for the profile with the nick and e-mail
 * address of the NickSearch. */
int Gpi_MatchProfileByNickEmail(GpConnection **connection, GpProfile *profile, void *arg) {
    NickSearch *search = arg;
    GpProfileInfo *info = profile->info;

    if (info != 0 && strcmp((u8 *)search->nick, (u8 *)info->nick) == 0
        && strcmp((u8 *)search->email, (u8 *)info->email) == 0) {
        *search->out = profile;
        search->isFound = 1;
        return 0;
    }
    return 1;
}
