/* Gpi_FreeProfileInfo: repetitive free-and-null teardown. The original
 * RELOADS profile->info (at +0xc) before every free/store, so do NOT bind
 * it to a local -- reference profile->info->field each time.
 *   for off in {0,4,8,c,10,14,c8}: free(info->[off]); info->[off]=0
 *   then free(info); profile->info = 0
 */
#include "../game/buddy_service.h"

void Gpi_FreeProfileInfo(GpProfile *profile) {
    if (profile->info == 0) {
        return;
    }

    GsMem_Free(profile->info->nick);
    profile->info->nick = 0;
    GsMem_Free(profile->info->uniqueNick);
    profile->info->uniqueNick = 0;
    GsMem_Free(profile->info->email);
    profile->info->email = 0;
    GsMem_Free(profile->info->firstName);
    profile->info->firstName = 0;
    GsMem_Free(profile->info->lastName);
    profile->info->lastName = 0;
    GsMem_Free(profile->info->homepage);
    profile->info->homepage = 0;
    GsMem_Free(profile->info->aim);
    profile->info->aim = 0;
    GsMem_Free(profile->info);
    profile->info = 0;
}
