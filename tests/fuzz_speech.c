#include <stddef.h>
#include <string.h>

#define BWH_SPEECH_IMPLEMENTATION
#include "../bwh_speech.h"

#ifdef BWH_SPEECH_FUZZ_STANDALONE
#include <stdio.h>
#include <stdlib.h>
#endif

int LLVMFuzzerTestOneInput(unsigned char const *data, size_t size);

int LLVMFuzzerTestOneInput(unsigned char const *data, size_t size)
{
    char arpa[512];
    bwh_speech_state st;
    bwh_speech_voice voice;
    short pcm[64];
    size_t i;
    size_t n;
    unsigned int guard;

    if (data == 0) {
        return 0;
    }

    n = size;
    if (n >= sizeof(arpa)) {
        n = sizeof(arpa) - 1U;
    }
    for (i = 0U; i < n; ++i) {
        arpa[i] = (char)(32U + ((unsigned int)data[i] % 95U));
    }
    arpa[n] = 0;

    if (!bwh_speech_init(&st, 8000 + (int)(size % 40000U))) {
        return 0;
    }
    bwh_speech_get_voice(&st, &voice);
    if (size > 0U) {
        voice.pitch_hz = 45 + (int)(data[0] % 220U);
    }
    if (size > 1U) {
        voice.speed_q8 = 64 + (int)(data[1] % 512U);
    }
    if (size > 2U) {
        voice.formant_q8 = 128 + (int)(data[2] % 256U);
    }
    bwh_speech_set_voice(&st, &voice);

    (void)bwh_speech_say_arpabet(&st, arpa);
    if (size > 3U) {
        (void)bwh_speech_queue_arpabet(&st, arpa);
    }
    for (guard = 0U; guard < 64U && bwh_speech_busy(&st); ++guard) {
        (void)bwh_speech_render_i16(&st, pcm, 64U);
    }
    bwh_speech_reset(&st);
    return 0;
}

#ifdef BWH_SPEECH_FUZZ_STANDALONE
static unsigned char *read_file(char const *path, size_t *len)
{
    FILE *f;
    long size;
    unsigned char *data;
    size_t got;

    f = fopen(path, "rb");
    if (f == 0) {
        return 0;
    }
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return 0;
    }
    size = ftell(f);
    if (size < 0L) {
        fclose(f);
        return 0;
    }
    if (fseek(f, 0, SEEK_SET) != 0) {
        fclose(f);
        return 0;
    }
    data = (unsigned char *)malloc((size_t)size + 1U);
    if (data == 0) {
        fclose(f);
        return 0;
    }
    got = fread(data, 1U, (size_t)size, f);
    fclose(f);
    if (got != (size_t)size) {
        free(data);
        return 0;
    }
    *len = (size_t)size;
    return data;
}

int main(int argc, char **argv)
{
    unsigned char *data;
    size_t len;
    int i;

    if (argc <= 1) {
        static unsigned char seed[] = "HH AH0 L OW1 | W ER1 L D";
        return LLVMFuzzerTestOneInput(seed, sizeof(seed) - 1U);
    }

    for (i = 1; i < argc; ++i) {
        len = 0U;
        data = read_file(argv[i], &len);
        if (data == 0) {
            return 1;
        }
        (void)LLVMFuzzerTestOneInput(data, len);
        free(data);
    }
    return 0;
}
#endif
