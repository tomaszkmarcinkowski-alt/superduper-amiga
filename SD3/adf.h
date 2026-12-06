#ifndef SD_ADF_H
#define SD_ADF_H
#define ADF_CYLINDERS 80u
#define ADF_HEADS 2u
#define ADF_TRACKS (ADF_CYLINDERS*ADF_HEADS)
#define ADF_SECTORS 11u
#define ADF_HD_SECTORS 22u
#define ADF_SECTOR_BYTES 512
#define ADF_DD_BYTES 901120L
#define ADF_HD_BYTES 1802240L
unsigned adf_sectors_from_size(long bytes);
/* A callback transfers exactly one sector and returns its byte count. */
typedef long (*AdfTransfer)(void *, unsigned char *, long);
int adf_dd_track(unsigned track, unsigned char *const sectors[],
                 AdfTransfer transfer, void *stream);
int adf_dd_size(long bytes);
#endif
