#define BWH_SPEECH_IMPLEMENTATION
#include "../bwh_speech.h"

int main(void)
{
    bwh_speech_state st;
    bwh_speech_voice voice;
    short pcm[32];
    unsigned int i;
    long sum;

    sum = 0L;
    if (bwh_speech_state_size() < sizeof(bwh_speech_state)) {
        return 1;
    }
    if (!bwh_speech_init(&st, 16000)) {
        return 2;
    }
    bwh_speech_default_voice(&voice);
    voice.pitch_hz = 130;
    voice.speed_q8 = BWH_SPEECH_Q8_ONE;
    bwh_speech_set_voice(&st, &voice);
    bwh_speech_get_voice(&st, &voice);
    if (voice.pitch_hz != 130) {
        return 3;
    }
    if (!bwh_speech_say_arpabet(&st, "HH AH0 L OW1")) {
        return 4;
    }
    if (!bwh_speech_queue_arpabet(&st, "W ER1 L D")) {
        return 5;
    }
    while (bwh_speech_busy(&st)) {
        bwh_speech_render_i16(&st, pcm, 32U);
        for (i = 0U; i < 32U; ++i) {
            sum += pcm[i] < 0 ? -(long)pcm[i] : (long)pcm[i];
        }
    }
    if (sum == 0L) {
        return 6;
    }
    bwh_speech_reset(&st);
    return bwh_speech_busy(&st) ? 7 : 0;
}
