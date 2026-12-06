#include "adf.h"

unsigned adf_sectors_from_size(long bytes)
{
    if (bytes==ADF_DD_BYTES) return ADF_SECTORS;
    if (bytes==ADF_HD_BYTES) return ADF_HD_SECTORS;
    return 0;
}

int adf_dd_size(long bytes)
{
    return bytes == ADF_DD_BYTES;
}

/* Caller positions the stream at track * 5632L or streams tracks 0..159. */
int adf_dd_track(unsigned track, unsigned char *const sectors[],
                 AdfTransfer transfer, void *stream)
{
    unsigned sector;
    if (track >= ADF_TRACKS || !sectors || !transfer)
        return 0;
    for (sector = 0; sector < ADF_SECTORS; ++sector)
        if (!sectors[sector])
            return 0;
    for (sector = 0; sector < ADF_SECTORS; ++sector)
        if (transfer(stream, sectors[sector], ADF_SECTOR_BYTES) != ADF_SECTOR_BYTES)
            return 0;
    return 1;
}
