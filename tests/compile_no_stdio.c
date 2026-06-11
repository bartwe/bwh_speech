#define BWH_SPEECH_IMPLEMENTATION
#include "../bwh_speech.h"

int main(void)
{
    bwh_speech_state st;
    short pcm[8];

    if (!bwh_speech_init(&st, 8000)) {
        return 1;
    }
    if (!bwh_speech_say_arpabet(&st, "S IH1 L")) {
        return 2;
    }
    bwh_speech_render_i16(&st, pcm, 8U);
    return 0;
}
