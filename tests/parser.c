#define BWH_SPEECH_IMPLEMENTATION
#include "../bwh_speech.h"

int main(void)
{
    int stress;

    stress = -1;
    if (bwh_speech_arpabet_id("AH0", &stress) != BWH_SPEECH_PH_AH || stress != 0) {
        return 1;
    }
    if (bwh_speech_arpabet_id("ow1", &stress) != BWH_SPEECH_PH_OW || stress != 1) {
        return 2;
    }
    if (bwh_speech_arpabet_id("AX", &stress) != BWH_SPEECH_PH_AH) {
        return 3;
    }
    if (bwh_speech_arpabet_id("AXR", &stress) != BWH_SPEECH_PH_ER) {
        return 4;
    }
    if (bwh_speech_arpabet_id("IX", &stress) != BWH_SPEECH_PH_IH) {
        return 5;
    }
    if (bwh_speech_arpabet_id("UX", &stress) != BWH_SPEECH_PH_UW) {
        return 6;
    }
    if (bwh_speech_arpabet_id("DX", &stress) != BWH_SPEECH_PH_D) {
        return 7;
    }
    if (bwh_speech_arpabet_id("NX", &stress) != BWH_SPEECH_PH_N) {
        return 8;
    }
    if (bwh_speech_arpabet_id("EL", &stress) != BWH_SPEECH_PH_L) {
        return 9;
    }
    if (bwh_speech_arpabet_id("EM", &stress) != BWH_SPEECH_PH_M) {
        return 10;
    }
    if (bwh_speech_arpabet_id("EN", &stress) != BWH_SPEECH_PH_N) {
        return 11;
    }
    if (bwh_speech_arpabet_id("H", &stress) != BWH_SPEECH_PH_HH) {
        return 12;
    }
    if (bwh_speech_arpabet_id("WH", &stress) != BWH_SPEECH_PH_W) {
        return 13;
    }
    if (bwh_speech_arpabet_id("Q", &stress) != BWH_SPEECH_PH_SIL) {
        return 14;
    }
    if (bwh_speech_arpabet_id("ZZZ", &stress) != -1) {
        return 15;
    }
    if (bwh_speech_arpabet_name(BWH_SPEECH_PH_SH)[0] != 'S') {
        return 16;
    }
    return 0;
}
