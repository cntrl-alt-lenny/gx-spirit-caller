#include "../game/buddy_service.h"

int Gpi_StoreProfileInfo(GpConnection **connection, GpProfile *profile, GpProfileInfo *info) {
    GpProfileInfo *copy;
    if ((*connection)->keepProfiles == 0) {
        return 1;
    }
    Gpi_FreeProfileInfo(profile);
    profile->info = (GpProfileInfo *)GsMem_Alloc(sizeof(GpProfileInfo));
    copy = profile->info;
    if (copy != 0) {
        *copy = *info;
        profile->info->nick = Gs_DuplicateString(info->nick);
        profile->info->uniqueNick = Gs_DuplicateString(info->uniqueNick);
        profile->info->email = Gs_DuplicateString(info->email);
        profile->info->firstName = Gs_DuplicateString(info->firstName);
        profile->info->lastName = Gs_DuplicateString(info->lastName);
        profile->info->homepage = Gs_DuplicateString(info->homepage);
        profile->info->aim = Gs_DuplicateString(info->aim);
    }
    return profile->info != 0;
}
