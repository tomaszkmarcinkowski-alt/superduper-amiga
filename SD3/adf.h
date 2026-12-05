#ifndef SD_ADF_H
#define SD_ADF_H
#define ADF_SECTORS 11
#define ADF_SECTOR_BYTES 512
#define ADF_DD_BYTES 901120L
/* A callback transfers exactly one sector and returns its byte count. */
typedef long (*AdfTransfer)(void *, unsigned char *, long);
int adf_dd_track(unsigned track, unsigned char *const sectors[],
                 AdfTransfer transfer, void *stream);
int adf_dd_size(long bytes);
#endif
