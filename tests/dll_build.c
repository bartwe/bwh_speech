#if defined(_MSC_VER)
#define BWH_SPEECH_API __declspec(dllexport)
#define BWH_SPEECH_CALL __stdcall
#endif

#define BWH_SPEECH_IMPLEMENTATION
#include "../bwh_speech.h"

int main(void)
{
    bwh_speech_state st;

    if (!bwh_speech_init(&st, 16000)) {
        return 1;
    }
    return bwh_speech_say_arpabet(&st, "HH AH0 L OW1") ? 0 : 2;
}
