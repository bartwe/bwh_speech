#define BWH_SPEECH_IMPLEMENTATION
#include "../bwh_speech.h"

#include <cstdio>

int main()
{
    bwh_speech_state st;
    bwh_speech_voice voice;
    short pcm[128];
    unsigned int i;
    unsigned long sum;

    sum = 0UL;
    if (!bwh_speech_init(&st, 22050)) {
        return 1;
    }

    bwh_speech_get_voice(&st, &voice);
    voice.pitch_hz = 150;
    voice.formant_q8 = 280;
    bwh_speech_set_voice(&st, &voice);

    if (!bwh_speech_say_arpabet(&st, "{speed=105 breath=15} HH AH0 L OW1, W ER1 L D.")) {
        return 2;
    }
    if (!bwh_speech_queue_arpabet(&st, "S P IY1 CH.")) {
        return 3;
    }

    while (bwh_speech_busy(&st)) {
        bwh_speech_render_i16(&st, pcm, 128U);
        for (i = 0U; i < 128U; ++i) {
            sum += pcm[i] < 0 ? (unsigned long)(-pcm[i]) : (unsigned long)pcm[i];
        }
    }

    if (bwh_speech_state_size() < sizeof(bwh_speech_state)) {
        return 4;
    }
    if (sum == 0UL) {
        return 5;
    }

    std::printf("cpp_sum=%lu\n", sum);
    return 0;
}
