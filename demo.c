#define BWH_SPEECH_IMPLEMENTATION
#include "bwh_speech.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void put_u16le(FILE *f, unsigned int v)
{
    fputc((int)(v & 255U), f);
    fputc((int)((v >> 8) & 255U), f);
}

static void put_u32le(FILE *f, unsigned long v)
{
    fputc((int)(v & 255UL), f);
    fputc((int)((v >> 8) & 255UL), f);
    fputc((int)((v >> 16) & 255UL), f);
    fputc((int)((v >> 24) & 255UL), f);
}

static int write_wav(const char *path, short *pcm, unsigned long frames, unsigned int sample_rate)
{
    FILE *f;
    unsigned long data_bytes;
    unsigned long i;

    f = fopen(path, "wb");
    if (f == 0) {
        return 0;
    }
    data_bytes = frames * 2UL;
    fwrite("RIFF", 1, 4, f);
    put_u32le(f, 36UL + data_bytes);
    fwrite("WAVEfmt ", 1, 8, f);
    put_u32le(f, 16UL);
    put_u16le(f, 1U);
    put_u16le(f, 1U);
    put_u32le(f, (unsigned long)sample_rate);
    put_u32le(f, (unsigned long)sample_rate * 2UL);
    put_u16le(f, 2U);
    put_u16le(f, 16U);
    fwrite("data", 1, 4, f);
    put_u32le(f, data_bytes);
    for (i = 0UL; i < frames; ++i) {
        put_u16le(f, (unsigned int)(unsigned short)pcm[i]);
    }
    fclose(f);
    return 1;
}

int main(int argc, char **argv)
{
    bwh_speech_state st;
    short block[256];
    short *all;
    unsigned long frames;
    unsigned long cap;
    unsigned int sample_rate;
    unsigned int i;
    const char *out_path;
    const char *arpa;

    if (argc < 3) {
        fprintf(stderr, "usage: %s out.wav \"HH AH0 L OW1 | W ER1 L D\"\n", argv[0]);
        return 2;
    }

    out_path = argv[1];
    arpa = argv[2];
    sample_rate = 16000U;
    cap = 16000UL * 30UL;
    all = (short *)malloc((size_t)cap * sizeof(short));
    if (all == 0) {
        return 1;
    }

    bwh_speech_init(&st, (int)sample_rate);
    bwh_speech_say_arpabet(&st, arpa);
    frames = 0UL;
    while (bwh_speech_busy(&st) && frames + 256UL <= cap) {
        bwh_speech_render_i16(&st, block, 256U);
        for (i = 0U; i < 256U; ++i) {
            all[frames++] = block[i];
        }
    }

    if (!write_wav(out_path, all, frames, sample_rate)) {
        free(all);
        return 1;
    }
    free(all);
    return 0;
}
