#define BWH_SPEECH_IMPLEMENTATION
#include "../bwh_speech.h"

#include <stdio.h>

int main(void)
{
    bwh_speech_state st;
    short pcm[256];
    unsigned int i;
    unsigned int block;
    unsigned long nonzero;
    unsigned long clipped;
    long v;

    nonzero = 0UL;
    clipped = 0UL;

    if (!bwh_speech_init(&st, 16000)) {
        return 1;
    }
    if (!bwh_speech_say_arpabet(&st, "HH AH0 L OW1 | W ER1 L D. B L UW1 T UW2 TH | S P IY1 CH.")) {
        return 2;
    }

    for (block = 0U; block < 500U && bwh_speech_busy(&st); ++block) {
        bwh_speech_render_i16(&st, pcm, 256U);
        for (i = 0U; i < 256U; ++i) {
            v = (long)pcm[i];
            if (v != 0L) {
                ++nonzero;
            }
            if (v == 32767L || v == -32768L) {
                ++clipped;
            }
        }
    }

    if (bwh_speech_busy(&st)) {
        return 3;
    }
    if (nonzero < 1000UL) {
        return 4;
    }
    if (clipped != 0UL) {
        return 5;
    }

    printf("bwh_speech_state=%lu nonzero=%lu clipped=%lu\n",
           (unsigned long)bwh_speech_state_size(), nonzero, clipped);
    return 0;
}
