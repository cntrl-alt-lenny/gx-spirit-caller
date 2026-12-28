#include "../game/buddy_service.h"

int Gpi_RemoveProfile(GpConnection **connection, GpProfile *profile) {
    return GsHash_DeleteItem((*connection)->profileList.table, profile);
}
