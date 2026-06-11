#define ARPABET_IMPLEMENTATION
#include "bwh_arpabet.h"

#define BWH_SPEECH_IMPLEMENTATION
#include "../bwh_speech.h"

int main(void)
{
    char arpa[256];
    bwh_speech_state st;
    short pcm[64];
    unsigned int guard;
    unsigned long sum;

    sum = 0UL;
    if (arpabet_from_english("hello world", arpa, (int)sizeof(arpa)) >= (int)sizeof(arpa)) {
        return 1;
    }
    if (!bwh_speech_init(&st, 16000)) {
        return 2;
    }
    if (!bwh_speech_say_arpabet(&st, arpa)) {
        return 3;
    }
    for (guard = 0U; guard < 1000U && bwh_speech_busy(&st); ++guard) {
        unsigned int i;
        bwh_speech_render_i16(&st, pcm, 64U);
        for (i = 0U; i < 64U; ++i) {
            sum += pcm[i] < 0 ? (unsigned long)(-pcm[i]) : (unsigned long)pcm[i];
        }
    }
    if (bwh_speech_busy(&st)) {
        return 4;
    }
    return sum == 0UL ? 5 : 0;
}
