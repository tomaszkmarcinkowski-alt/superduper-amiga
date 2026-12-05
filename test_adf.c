#include "adf.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static long get(void *fp, unsigned char *data, long size)
{
    return (long)fread(data, 1, (size_t)size, (FILE *)fp);
}
static long put(void *fp, unsigned char *data, long size)
{
    return (long)fwrite(data, 1, (size_t)size, (FILE *)fp);
}
static unsigned char sample(unsigned long offset)
{
    return (unsigned char)(offset ^ (offset >> 8) ^ (offset >> 16));
}
int main(void)
{
    FILE *file = tmpfile();
    unsigned char blocks[11][512], *sectors[11];
    unsigned t, s, b;
    unsigned long offset = 0;
    int value;
    assert(file);
    for (s = 0; s < 11; ++s)
        sectors[s] = blocks[10-s];
    for (t = 0; t < 160; ++t) {
        for (s = 0; s < 11; ++s)
            for (b = 0; b < 512; ++b)
                sectors[s][b] = sample(offset++);
        assert(adf_dd_track(t, sectors, put, file));
    }
    assert(adf_dd_size(ftell(file)));
    rewind(file);
    for (offset = 0; offset < 901120UL; ++offset) {
        value = fgetc(file);
        assert(value == sample(offset));
    }
    assert(fgetc(file) == EOF);
    rewind(file);
    offset = 0;
    for (t = 0; t < 160; ++t) {
        memset(blocks, 0, sizeof blocks);
        assert(adf_dd_track(t, sectors, get, file));
        for (s = 0; s < 11; ++s)
            for (b = 0; b < 512; ++b)
                assert(sectors[s][b] == sample(offset++));
    }
    assert(fseek(file, -511L, SEEK_END) == 0);
    assert(!adf_dd_track(159, sectors, get, file));
    assert(!adf_dd_track(160, sectors, put, file));
    assert(!adf_dd_size(901119L) && !adf_dd_size(901121L));
    assert(!adf_dd_size(1802240L));
    return fclose(file) != 0;
}
