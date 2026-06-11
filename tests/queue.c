#define BWH_SPEECH_INPUT_QUEUE_CAP 3
#define BWH_SPEECH_IMPLEMENTATION
#include "../bwh_speech.h"

static int drain(bwh_speech_state *st)
{
    short pcm[64];
    unsigned int guard;

    for (guard = 0U; guard < 1000U && bwh_speech_busy(st); ++guard) {
        bwh_speech_render_i16(st, pcm, 64U);
    }
    return bwh_speech_busy(st) ? 0 : 1;
}

int main(void)
{
    bwh_speech_state st;
    short pcm[64];

    if (!bwh_speech_init(&st, 16000)) {
        return 1;
    }
    if (!bwh_speech_queue_arpabet(&st, "HH AH0 L OW1")) {
        return 2;
    }
    if (bwh_speech_input_queue_count(&st) != 0U) {
        return 3;
    }
    if (!bwh_speech_queue_arpabet(&st, "W ER1 L D")) {
        return 4;
    }
    if (!bwh_speech_queue_arpabet(&st, "S P IY1 CH")) {
        return 5;
    }
    if (bwh_speech_input_queue_count(&st) != 2U) {
        return 6;
    }
    if (!bwh_speech_queue_arpabet(&st, "T EH1 S T")) {
        return 7;
    }
    if (bwh_speech_queue_arpabet(&st, "F UH1 L")) {
        return 8;
    }
    bwh_speech_render_i16(&st, pcm, 64U);
    if (bwh_speech_phoneme_queue_count(&st) == 0U) {
        return 9;
    }
    if (!drain(&st)) {
        return 10;
    }
    if (bwh_speech_input_queue_count(&st) != 0U || bwh_speech_phoneme_queue_count(&st) != 0U) {
        return 11;
    }

    if (!bwh_speech_say_arpabet(&st, "AA1")) {
        return 12;
    }
    if (!bwh_speech_queue_arpabet(&st, "B IY1")) {
        return 13;
    }
    if (!bwh_speech_say_arpabet(&st, "K AE1 T")) {
        return 14;
    }
    if (bwh_speech_input_queue_count(&st) != 0U) {
        return 15;
    }
    bwh_speech_reset(&st);
    if (bwh_speech_busy(&st)) {
        return 16;
    }
    if (bwh_speech_queue_arpabet(&st, 0) || bwh_speech_queue_arpabet(&st, "")) {
        return 17;
    }
    return 0;
}
