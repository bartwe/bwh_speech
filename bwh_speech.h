/*
   bwh_speech.h - small cleanroom ARPABET formant speech synthesizer

   BSD 3-Clause License

   Copyright (c) 2026, bwh_speech contributors
   All rights reserved.

   Redistribution and use in source and binary forms, with or without
   modification, are permitted provided that the following conditions are met:

   1. Redistributions of source code must retain the above copyright notice,
      this list of conditions and the following disclaimer.

   2. Redistributions in binary form must reproduce the above copyright notice,
      this list of conditions and the following disclaimer in the documentation
      and/or other materials provided with the distribution.

   3. Neither the name of the copyright holder nor the names of its
      contributors may be used to endorse or promote products derived from this
      software without specific prior written permission.

   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
   AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
   IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
   DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
   FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
   DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
   SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
   CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
   OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
   OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

   Usage:

      #define BWH_SPEECH_IMPLEMENTATION
      #include "bwh_speech.h"

      bwh_speech_state st;
      short pcm[256];

      bwh_speech_init(&st, 16000);
      bwh_speech_say_arpabet(&st, "HH AH0 L OW1 | W ER1 L D.");

      while (bwh_speech_busy(&st)) {
          bwh_speech_render_i16(&st, pcm, 256);
          ... send pcm to DAC, I2S, Bluetooth, or a WAV writer ...
      }

   This is a compact, old-style formant synthesizer. It is intentionally not a
   clone of any historical product or source code. It accepts ARPABET-like
   phoneme text and generates signed 16-bit mono PCM incrementally into buffers
   supplied by the caller. English text conversion is intentionally outside this
   header; use a companion converter such as bwh_arpabet.h before calling bwh_speech.h.
*/

#ifndef BWH_SPEECH_H_INCLUDED
#define BWH_SPEECH_H_INCLUDED

#include <stddef.h>

#ifndef BWH_SPEECH_API
# ifdef BWH_SPEECH_STATIC
#  define BWH_SPEECH_API static
# else
#  define BWH_SPEECH_API extern
# endif
#endif

#ifndef BWH_SPEECH_CALL
#define BWH_SPEECH_CALL
#endif

#ifndef BWH_SPEECH_QUEUE_CAP
#define BWH_SPEECH_QUEUE_CAP 96
#endif

#ifndef BWH_SPEECH_INPUT_QUEUE_CAP
#define BWH_SPEECH_INPUT_QUEUE_CAP 8
#endif

#define BWH_SPEECH_VERSION_MAJOR 0
#define BWH_SPEECH_VERSION_MINOR 1
#define BWH_SPEECH_VERSION_PATCH 0

#define BWH_SPEECH_Q8_ONE 256

enum {
    BWH_SPEECH_PH_SIL = 0,
    BWH_SPEECH_PH_AA,
    BWH_SPEECH_PH_AE,
    BWH_SPEECH_PH_AH,
    BWH_SPEECH_PH_AO,
    BWH_SPEECH_PH_AW,
    BWH_SPEECH_PH_AY,
    BWH_SPEECH_PH_EH,
    BWH_SPEECH_PH_ER,
    BWH_SPEECH_PH_EY,
    BWH_SPEECH_PH_IH,
    BWH_SPEECH_PH_IY,
    BWH_SPEECH_PH_OW,
    BWH_SPEECH_PH_OY,
    BWH_SPEECH_PH_UH,
    BWH_SPEECH_PH_UW,
    BWH_SPEECH_PH_B,
    BWH_SPEECH_PH_CH,
    BWH_SPEECH_PH_D,
    BWH_SPEECH_PH_DH,
    BWH_SPEECH_PH_F,
    BWH_SPEECH_PH_G,
    BWH_SPEECH_PH_HH,
    BWH_SPEECH_PH_JH,
    BWH_SPEECH_PH_K,
    BWH_SPEECH_PH_L,
    BWH_SPEECH_PH_M,
    BWH_SPEECH_PH_N,
    BWH_SPEECH_PH_NG,
    BWH_SPEECH_PH_P,
    BWH_SPEECH_PH_R,
    BWH_SPEECH_PH_S,
    BWH_SPEECH_PH_SH,
    BWH_SPEECH_PH_T,
    BWH_SPEECH_PH_TH,
    BWH_SPEECH_PH_V,
    BWH_SPEECH_PH_W,
    BWH_SPEECH_PH_Y,
    BWH_SPEECH_PH_Z,
    BWH_SPEECH_PH_ZH,
    BWH_SPEECH_PH_COUNT
};

typedef struct bwh_speech_voice {
    int pitch_hz;       /* Base glottal pitch. 70-260 is the useful range. */
    int speed_q8;       /* 256 is normal, higher is faster. */
    int formant_q8;     /* 256 is normal, lower sounds larger, higher smaller. */
    int volume_q8;      /* 256 is normal. */
    int pitch_range_q8; /* Stress pitch movement. 256 is moderate. */
    int breath_q8;      /* Extra noise mixed into voiced sounds. */
} bwh_speech_voice;

typedef struct bwh_speech_state {
    int sample_rate;
    int source_done;
    const char *source;
    bwh_speech_voice voice;

    const char *input_queue[BWH_SPEECH_INPUT_QUEUE_CAP];
    unsigned int input_head;
    unsigned int input_count;

    unsigned char queue_ph[BWH_SPEECH_QUEUE_CAP];
    unsigned char queue_stress[BWH_SPEECH_QUEUE_CAP];
    unsigned int queue_head;
    unsigned int queue_count;

    int current_ph;
    int current_stress;
    long samples_left;
    long samples_total;

    int cur_amp[3];
    int cur_noise;
    int cur_voiced;
    int cur_pitch_hz;
    int cur_volume_q8;
    double coef_a1[3];
    double coef_a2[3];
    double y1[3];
    double y2[3];

    unsigned int pitch_phase;
    unsigned int pitch_step;
    unsigned long noise_seed;
} bwh_speech_state;

#ifdef __cplusplus
extern "C" {
#endif

BWH_SPEECH_API unsigned int BWH_SPEECH_CALL bwh_speech_state_size(void);
BWH_SPEECH_API void BWH_SPEECH_CALL bwh_speech_default_voice(bwh_speech_voice *voice);
BWH_SPEECH_API int BWH_SPEECH_CALL bwh_speech_init(bwh_speech_state *st, int sample_rate);
BWH_SPEECH_API void BWH_SPEECH_CALL bwh_speech_reset(bwh_speech_state *st);
BWH_SPEECH_API void BWH_SPEECH_CALL bwh_speech_set_voice(bwh_speech_state *st, const bwh_speech_voice *voice);
BWH_SPEECH_API void BWH_SPEECH_CALL bwh_speech_get_voice(const bwh_speech_state *st, bwh_speech_voice *voice);
BWH_SPEECH_API int BWH_SPEECH_CALL bwh_speech_say_arpabet(bwh_speech_state *st, const char *arpabet);
BWH_SPEECH_API int BWH_SPEECH_CALL bwh_speech_queue_arpabet(bwh_speech_state *st, const char *arpabet);
BWH_SPEECH_API unsigned int BWH_SPEECH_CALL bwh_speech_input_queue_count(const bwh_speech_state *st);
BWH_SPEECH_API unsigned int BWH_SPEECH_CALL bwh_speech_phoneme_queue_count(const bwh_speech_state *st);
BWH_SPEECH_API int BWH_SPEECH_CALL bwh_speech_render_i16(bwh_speech_state *st, short *pcm, unsigned int frames);
BWH_SPEECH_API int BWH_SPEECH_CALL bwh_speech_busy(const bwh_speech_state *st);
BWH_SPEECH_API int BWH_SPEECH_CALL bwh_speech_arpabet_id(const char *token, int *stress);
BWH_SPEECH_API const char *BWH_SPEECH_CALL bwh_speech_arpabet_name(int phoneme_id);

#ifdef __cplusplus
}
#endif

#ifdef BWH_SPEECH_IMPLEMENTATION

#include <string.h>

#define BWH_SPEECH_FLAG_VOICED 1
#define BWH_SPEECH_FLAG_VOWEL 2
#define BWH_SPEECH_FLAG_NOISE 4
#define BWH_SPEECH_FLAG_STOP 8

typedef struct bwh_speech_phoneme_def {
    const char *name;
    int f1;
    int f2;
    int f3;
    int a1;
    int a2;
    int a3;
    int noise;
    int flags;
    int dur_ms;
} bwh_speech_phoneme_def;

static const bwh_speech_phoneme_def bwh_speech__phonemes[BWH_SPEECH_PH_COUNT] = {
    { "SIL", 0,    0,    0,    0,   0,   0,   0,   0,                                      90  },
    { "AA",  730,  1090, 2440, 255, 155, 90,  0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 150 },
    { "AE",  660,  1720, 2410, 255, 170, 95,  0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 135 },
    { "AH",  520,  1190, 2390, 230, 145, 80,  0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 115 },
    { "AO",  570,  840,  2410, 245, 140, 80,  0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 145 },
    { "AW",  650,  1150, 2350, 250, 150, 75,  0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 165 },
    { "AY",  600,  1650, 2550, 250, 165, 85,  0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 165 },
    { "EH",  530,  1840, 2480, 240, 175, 95,  0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 125 },
    { "ER",  490,  1350, 1690, 230, 150, 120, 0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 145 },
    { "EY",  430,  2100, 2600, 235, 175, 95,  0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 150 },
    { "IH",  390,  1990, 2550, 225, 170, 90,  0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 105 },
    { "IY",  270,  2290, 3010, 210, 185, 100, 0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 135 },
    { "OW",  520,  900,  2410, 240, 140, 80,  0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 155 },
    { "OY",  570,  1180, 2550, 245, 155, 90,  0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 165 },
    { "UH",  440,  1020, 2240, 220, 130, 80,  0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 115 },
    { "UW",  300,  870,  2240, 210, 130, 80,  0,   BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_VOWEL, 140 },
    { "B",   300,  1100, 2400, 110, 80,  35,  35,  BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_STOP,  55  },
    { "CH",  500,  2100, 3300, 60,  150, 210, 210, BWH_SPEECH_FLAG_NOISE | BWH_SPEECH_FLAG_STOP,   95  },
    { "D",   350,  1700, 2600, 100, 100, 45,  45,  BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_STOP,  55  },
    { "DH",  450,  1700, 2600, 90,  110, 85,  95,  BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_NOISE, 70  },
    { "F",   300,  1700, 2600, 30,  110, 130, 190, BWH_SPEECH_FLAG_NOISE,                      80  },
    { "G",   330,  1300, 2500, 110, 90,  40,  35,  BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_STOP,  60  },
    { "HH",  600,  1600, 2600, 55,  80,  65,  120, BWH_SPEECH_FLAG_NOISE,                      65  },
    { "JH",  500,  2100, 3300, 70,  150, 200, 170, BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_NOISE | BWH_SPEECH_FLAG_STOP, 95 },
    { "K",   350,  1600, 3000, 50,  130, 160, 170, BWH_SPEECH_FLAG_NOISE | BWH_SPEECH_FLAG_STOP,   65  },
    { "L",   380,  1200, 2600, 170, 120, 60,  0,   BWH_SPEECH_FLAG_VOICED,                     80  },
    { "M",   250,  1050, 2200, 200, 85,  45,  0,   BWH_SPEECH_FLAG_VOICED,                     85  },
    { "N",   280,  1400, 2400, 180, 95,  50,  0,   BWH_SPEECH_FLAG_VOICED,                     75  },
    { "NG",  300,  1700, 2500, 175, 100, 55,  0,   BWH_SPEECH_FLAG_VOICED,                     90  },
    { "P",   300,  1200, 2600, 45,  100, 125, 160, BWH_SPEECH_FLAG_NOISE | BWH_SPEECH_FLAG_STOP,   60  },
    { "R",   420,  1250, 1650, 180, 120, 110, 0,   BWH_SPEECH_FLAG_VOICED,                     90  },
    { "S",   0,    4200, 5200, 0,   175, 245, 255, BWH_SPEECH_FLAG_NOISE,                      90  },
    { "SH",  0,    2300, 3400, 0,   190, 230, 240, BWH_SPEECH_FLAG_NOISE,                      95  },
    { "T",   400,  1800, 3000, 45,  130, 170, 180, BWH_SPEECH_FLAG_NOISE | BWH_SPEECH_FLAG_STOP,   55  },
    { "TH",  450,  1700, 2600, 35,  120, 130, 185, BWH_SPEECH_FLAG_NOISE,                      80  },
    { "V",   300,  1700, 2600, 55,  105, 110, 135, BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_NOISE, 80  },
    { "W",   300,  800,  2200, 180, 115, 55,  0,   BWH_SPEECH_FLAG_VOICED,                     90  },
    { "Y",   280,  2200, 3000, 155, 155, 75,  0,   BWH_SPEECH_FLAG_VOICED,                     80  },
    { "Z",   0,    4200, 5200, 0,   165, 215, 170, BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_NOISE, 90  },
    { "ZH",  0,    2300, 3400, 0,   170, 210, 155, BWH_SPEECH_FLAG_VOICED | BWH_SPEECH_FLAG_NOISE, 95  }
};

static int bwh_speech__clamp_int(int v, int lo, int hi)
{
    if (v < lo) {
        return lo;
    }
    if (v > hi) {
        return hi;
    }
    return v;
}

static double bwh_speech__clamp_double(double v, double lo, double hi)
{
    if (v < lo) {
        return lo;
    }
    if (v > hi) {
        return hi;
    }
    return v;
}

static int bwh_speech__ascii_lower(int c)
{
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

static int bwh_speech__ascii_upper(int c)
{
    if (c >= 'a' && c <= 'z') {
        return c - ('a' - 'A');
    }
    return c;
}

static int bwh_speech__is_alpha(int c)
{
    c = bwh_speech__ascii_lower(c);
    return c >= 'a' && c <= 'z';
}

static int bwh_speech__is_digit(int c)
{
    return c >= '0' && c <= '9';
}

static int bwh_speech__is_space(int c)
{
    return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' || c == '\v';
}

static int bwh_speech__is_delim(int c)
{
    return bwh_speech__is_space(c) || c == 0 || c == ',' || c == '.' || c == ';' ||
           c == ':' || c == '!' || c == '?' || c == '(' || c == ')' ||
           c == '[' || c == ']' || c == '{' || c == '}' || c == '|' ||
           c == '/' || c == '-';
}

static int bwh_speech__streq(const char *a, const char *b)
{
    while (*a != 0 && *b != 0) {
        if (*a != *b) {
            return 0;
        }
        ++a;
        ++b;
    }
    return *a == 0 && *b == 0;
}

static int bwh_speech__sine16(unsigned int phase)
{
    unsigned int q;
    unsigned int x;
    long y;

    phase &= 65535U;
    q = (phase >> 14) & 3U;
    x = phase & 16383U;
    if ((q & 1U) != 0U) {
        x = 16384U - x;
    }
    y = ((long)x * (32768L - (long)x)) / 8192L;
    if (y > 32767L) {
        y = 32767L;
    }
    if (q >= 2U) {
        y = -y;
    }
    return (int)y;
}

static void bwh_speech__calc_resonator(int sample_rate, int freq, int radius_q14, double *a1, double *a2)
{
    unsigned int phase;
    int c;
    int nyquist_margin;

    if (freq <= 0 || sample_rate <= 0) {
        *a1 = 0.0;
        *a2 = 0.0;
        return;
    }

    nyquist_margin = (sample_rate / 2) - 120;
    if (nyquist_margin < 40) {
        nyquist_margin = 40;
    }
    if (freq > nyquist_margin) {
        freq = nyquist_margin;
    }
    if (freq < 40) {
        freq = 40;
    }

    phase = (unsigned int)(((long)freq * 65536L) / (long)sample_rate);
    c = bwh_speech__sine16(phase + 16384U);
    *a1 = (2.0 * (double)radius_q14 * (double)c) / (32768.0 * 16384.0);
    *a2 = ((double)radius_q14 * (double)radius_q14) / (16384.0 * 16384.0);
}

static short bwh_speech__clip_i16(long v)
{
    if (v > 32767L) {
        return (short)32767;
    }
    if (v < -32768L) {
        return (short)-32768;
    }
    return (short)v;
}

static int bwh_speech__queue_free(const bwh_speech_state *st)
{
    return (int)((unsigned int)BWH_SPEECH_QUEUE_CAP - st->queue_count);
}

static int bwh_speech__queue_push(bwh_speech_state *st, int ph, int stress)
{
    unsigned int tail;

    if (st->queue_count >= (unsigned int)BWH_SPEECH_QUEUE_CAP) {
        return 0;
    }
    tail = (st->queue_head + st->queue_count) % (unsigned int)BWH_SPEECH_QUEUE_CAP;
    st->queue_ph[tail] = (unsigned char)ph;
    st->queue_stress[tail] = (unsigned char)stress;
    ++st->queue_count;
    return 1;
}

static int bwh_speech__queue_pop(bwh_speech_state *st, int *ph, int *stress)
{
    if (st->queue_count == 0U) {
        return 0;
    }
    *ph = (int)st->queue_ph[st->queue_head];
    *stress = (int)st->queue_stress[st->queue_head];
    st->queue_head = (st->queue_head + 1U) % (unsigned int)BWH_SPEECH_QUEUE_CAP;
    --st->queue_count;
    return 1;
}

static void bwh_speech__clear_phoneme_queue(bwh_speech_state *st)
{
    st->queue_head = 0U;
    st->queue_count = 0U;
}

static void bwh_speech__clear_input_queue(bwh_speech_state *st)
{
    unsigned int i;

    for (i = 0U; i < (unsigned int)BWH_SPEECH_INPUT_QUEUE_CAP; ++i) {
        st->input_queue[i] = 0;
    }
    st->input_head = 0U;
    st->input_count = 0U;
}

static int bwh_speech__input_push(bwh_speech_state *st, const char *arpabet)
{
    unsigned int tail;

    if (arpabet == 0 || *arpabet == 0) {
        return 0;
    }
    if (st->input_count >= (unsigned int)BWH_SPEECH_INPUT_QUEUE_CAP) {
        return 0;
    }
    tail = (st->input_head + st->input_count) % (unsigned int)BWH_SPEECH_INPUT_QUEUE_CAP;
    st->input_queue[tail] = arpabet;
    ++st->input_count;
    return 1;
}

static int bwh_speech__input_pop(bwh_speech_state *st)
{
    if (st->input_count == 0U) {
        return 0;
    }
    st->source = st->input_queue[st->input_head];
    st->input_queue[st->input_head] = 0;
    st->input_head = (st->input_head + 1U) % (unsigned int)BWH_SPEECH_INPUT_QUEUE_CAP;
    --st->input_count;
    st->source_done = (st->source == 0 || *st->source == 0) ? 1 : 0;
    return st->source_done ? 0 : 1;
}

static void bwh_speech__queue_pause(bwh_speech_state *st, int stress)
{
    (void)bwh_speech__queue_push(st, BWH_SPEECH_PH_SIL, stress);
}

static int bwh_speech__read_int(const char **p, const char *end, int *out)
{
    int neg;
    int any;
    int v;

    neg = 0;
    any = 0;
    v = 0;

    while (*p < end && bwh_speech__is_space((unsigned char)**p)) {
        ++(*p);
    }
    if (*p < end && **p == '-') {
        neg = 1;
        ++(*p);
    } else if (*p < end && **p == '+') {
        ++(*p);
    }
    while (*p < end && bwh_speech__is_digit((unsigned char)**p)) {
        any = 1;
        v = (v * 10) + (**p - '0');
        ++(*p);
    }
    if (!any) {
        return 0;
    }
    *out = neg ? -v : v;
    return 1;
}

static int bwh_speech__percent_to_q8(int percent)
{
    return bwh_speech__clamp_int((percent * 256) / 100, 32, 1024);
}

static void bwh_speech__sanitize_voice(bwh_speech_voice *voice)
{
    voice->pitch_hz = bwh_speech__clamp_int(voice->pitch_hz, 45, 360);
    voice->speed_q8 = bwh_speech__clamp_int(voice->speed_q8, 64, 768);
    voice->formant_q8 = bwh_speech__clamp_int(voice->formant_q8, 128, 512);
    voice->volume_q8 = bwh_speech__clamp_int(voice->volume_q8, 0, 768);
    voice->pitch_range_q8 = bwh_speech__clamp_int(voice->pitch_range_q8, 0, 768);
    voice->breath_q8 = bwh_speech__clamp_int(voice->breath_q8, 0, 512);
}

static void bwh_speech__apply_control(bwh_speech_state *st, const char *begin, const char *end)
{
    char key[16];
    unsigned int n;
    int c;
    int value;
    const char *p;

    p = begin;
    while (p < end) {
        while (p < end && (bwh_speech__is_space((unsigned char)*p) || *p == ',' || *p == ';')) {
            ++p;
        }
        n = 0U;
        while (p < end && bwh_speech__is_alpha((unsigned char)*p)) {
            if (n + 1U < sizeof(key)) {
                c = bwh_speech__ascii_lower((unsigned char)*p);
                key[n] = (char)c;
                ++n;
            }
            ++p;
        }
        key[n] = 0;
        while (p < end && bwh_speech__is_space((unsigned char)*p)) {
            ++p;
        }
        if (bwh_speech__streq(key, "reset")) {
            bwh_speech_default_voice(&st->voice);
            continue;
        }
        if (p < end && (*p == '=' || *p == ':')) {
            ++p;
        }
        if (!bwh_speech__read_int(&p, end, &value)) {
            while (p < end && *p != ',' && *p != ';') {
                ++p;
            }
            continue;
        }
        if (bwh_speech__streq(key, "pitch")) {
            st->voice.pitch_hz = value;
        } else if (bwh_speech__streq(key, "speed")) {
            st->voice.speed_q8 = bwh_speech__percent_to_q8(value);
        } else if (bwh_speech__streq(key, "formant")) {
            st->voice.formant_q8 = bwh_speech__percent_to_q8(value);
        } else if (bwh_speech__streq(key, "volume")) {
            st->voice.volume_q8 = bwh_speech__percent_to_q8(value);
        } else if (bwh_speech__streq(key, "range")) {
            st->voice.pitch_range_q8 = bwh_speech__percent_to_q8(value);
        } else if (bwh_speech__streq(key, "breath")) {
            st->voice.breath_q8 = bwh_speech__percent_to_q8(value);
        }
        bwh_speech__sanitize_voice(&st->voice);
    }
}

static void bwh_speech__ensure_source(bwh_speech_state *st)
{
    while ((st->source == 0 || st->source_done) && st->input_count > 0U) {
        (void)bwh_speech__input_pop(st);
        if (st->source != 0 && !st->source_done) {
            return;
        }
    }
}

static void bwh_speech__refill_arpabet(bwh_speech_state *st)
{
    const char *p;
    const char *start;
    char token[12];
    unsigned int n;
    int c;
    int ph;
    int stress;

    bwh_speech__ensure_source(st);
    if (st->source == 0 || st->source_done) {
        return;
    }

    p = st->source;
    while (*p != 0 && bwh_speech__queue_free(st) > 8) {
        c = (unsigned char)*p;
        if (bwh_speech__is_space(c)) {
            ++p;
        } else if (c == '{') {
            start = p + 1;
            ++p;
            while (*p != 0 && *p != '}') {
                ++p;
            }
            bwh_speech__apply_control(st, start, p);
            if (*p == '}') {
                ++p;
            }
        } else if (c == ',' || c == ';' || c == ':') {
            bwh_speech__queue_pause(st, 1);
            ++p;
        } else if (c == '.' || c == '!' || c == '?') {
            bwh_speech__queue_pause(st, 2);
            ++p;
        } else if (c == '|' || c == '-' || c == '/') {
            bwh_speech__queue_pause(st, 0);
            ++p;
        } else if (c == '(' || c == ')' || c == '[' || c == ']') {
            ++p;
        } else {
            n = 0U;
            while (*p != 0 && !bwh_speech__is_delim((unsigned char)*p)) {
                if (n + 1U < sizeof(token)) {
                    token[n] = (char)bwh_speech__ascii_upper((unsigned char)*p);
                    ++n;
                }
                ++p;
            }
            token[n] = 0;
            ph = bwh_speech_arpabet_id(token, &stress);
            if (ph >= 0) {
                (void)bwh_speech__queue_push(st, ph, stress);
            }
        }
    }

    st->source = p;
    if (*p == 0) {
        st->source_done = 1;
        bwh_speech__ensure_source(st);
    }
}

static void bwh_speech__damp_filters(bwh_speech_state *st, int q8)
{
    int i;

    for (i = 0; i < 3; ++i) {
        st->y1[i] = (st->y1[i] * (double)q8) / 256.0;
        st->y2[i] = (st->y2[i] * (double)q8) / 256.0;
    }
}

static int bwh_speech__start_next(bwh_speech_state *st)
{
    const bwh_speech_phoneme_def *def;
    int ph;
    int stress;
    int dur;
    int freq[3];
    int radius[3];
    int i;
    long samples;

    while (st->queue_count == 0U) {
        bwh_speech__refill_arpabet(st);
        if (st->queue_count != 0U) {
            break;
        }
        if ((st->source == 0 || st->source_done) && st->input_count == 0U) {
            return 0;
        }
    }

    if (!bwh_speech__queue_pop(st, &ph, &stress)) {
        return 0;
    }

    if (ph < 0 || ph >= BWH_SPEECH_PH_COUNT) {
        ph = BWH_SPEECH_PH_SIL;
    }
    def = &bwh_speech__phonemes[ph];
    st->current_ph = ph;
    st->current_stress = stress;

    dur = def->dur_ms;
    if (ph == BWH_SPEECH_PH_SIL) {
        if (stress <= 0) {
            dur = 35;
        } else if (stress == 1) {
            dur = 90;
        } else {
            dur = 190;
        }
    } else {
        dur = (dur * 256) / st->voice.speed_q8;
        if ((def->flags & BWH_SPEECH_FLAG_VOWEL) != 0) {
            if (stress == 0) {
                dur = (dur * 82) / 100;
            } else if (stress == 1) {
                dur = (dur * 118) / 100;
            } else if (stress == 2) {
                dur = (dur * 108) / 100;
            }
        }
        if ((def->flags & BWH_SPEECH_FLAG_STOP) != 0) {
            dur = (dur * 85) / 100;
            bwh_speech__damp_filters(st, 64);
        }
    }
    if (dur < 12) {
        dur = 12;
    }

    samples = ((long)st->sample_rate * (long)dur) / 1000L;
    if (samples < 1L) {
        samples = 1L;
    }
    st->samples_total = samples;
    st->samples_left = samples;

    st->cur_amp[0] = def->a1;
    st->cur_amp[1] = def->a2;
    st->cur_amp[2] = def->a3;
    st->cur_noise = def->noise + ((def->flags & BWH_SPEECH_FLAG_VOICED) != 0 ? (st->voice.breath_q8 / 4) : 0);
    st->cur_noise = bwh_speech__clamp_int(st->cur_noise, 0, 255);
    st->cur_voiced = ((def->flags & BWH_SPEECH_FLAG_VOICED) != 0);
    st->cur_pitch_hz = st->voice.pitch_hz;
    st->cur_volume_q8 = st->voice.volume_q8;

    if ((def->flags & BWH_SPEECH_FLAG_VOWEL) != 0) {
        if (stress == 1) {
            st->cur_pitch_hz += (st->cur_pitch_hz * st->voice.pitch_range_q8) / 1024;
            st->cur_volume_q8 = (st->cur_volume_q8 * 112) / 100;
        } else if (stress == 2) {
            st->cur_pitch_hz += (st->cur_pitch_hz * st->voice.pitch_range_q8) / 1600;
        } else {
            st->cur_pitch_hz -= (st->cur_pitch_hz * st->voice.pitch_range_q8) / 1800;
            st->cur_volume_q8 = (st->cur_volume_q8 * 88) / 100;
        }
    }
    st->cur_pitch_hz = bwh_speech__clamp_int(st->cur_pitch_hz, 35, st->sample_rate / 3);
    st->pitch_step = (unsigned int)(((long)st->cur_pitch_hz * 65536L) / (long)st->sample_rate);
    if (st->pitch_step < 1U) {
        st->pitch_step = 1U;
    }

    freq[0] = (def->f1 * st->voice.formant_q8) >> 8;
    freq[1] = (def->f2 * st->voice.formant_q8) >> 8;
    freq[2] = (def->f3 * st->voice.formant_q8) >> 8;
    radius[0] = 15740;
    radius[1] = 15480;
    radius[2] = 15180;

    for (i = 0; i < 3; ++i) {
        bwh_speech__calc_resonator(st->sample_rate, freq[i], radius[i], &st->coef_a1[i], &st->coef_a2[i]);
    }
    if (ph == BWH_SPEECH_PH_SIL) {
        for (i = 0; i < 3; ++i) {
            st->y1[i] = 0.0;
            st->y2[i] = 0.0;
        }
    }
    return 1;
}

static long bwh_speech__sample(bwh_speech_state *st)
{
    unsigned int old_phase;
    unsigned long ns;
    long noise;
    double input;
    double y;
    double out;
    double env;
    long pos;
    long attack;
    long release;
    int i;

    if (st->current_ph == BWH_SPEECH_PH_SIL) {
        --st->samples_left;
        return 0L;
    }

    input = 0.0;
    if (st->cur_voiced) {
        old_phase = st->pitch_phase;
        st->pitch_phase = (st->pitch_phase + st->pitch_step) & 65535U;
        if (st->pitch_phase < old_phase) {
            input += 1200.0 + ((double)st->cur_volume_q8 * 2.0);
        }
    }

    ns = st->noise_seed * 1103515245UL + 12345UL;
    st->noise_seed = ns;
    noise = (long)((ns >> 16) & 65535UL) - 32768L;
    input += ((double)noise * (double)st->cur_noise) / 4096.0;

    out = 0.0;
    for (i = 0; i < 3; ++i) {
        y = input + (st->coef_a1[i] * st->y1[i]) - (st->coef_a2[i] * st->y2[i]);
        y = bwh_speech__clamp_double(y, -262144.0, 262143.0);
        st->y2[i] = st->y1[i];
        st->y1[i] = y;
        out += (y * (double)st->cur_amp[i]) / 256.0;
    }

    pos = st->samples_total - st->samples_left;
    attack = st->samples_total / 8L;
    release = st->samples_total / 6L;
    if (attack < 1L) {
        attack = 1L;
    }
    if (release < 1L) {
        release = 1L;
    }
    env = 1.0;
    if (pos < attack) {
        env = (double)pos / (double)attack;
    }
    if (st->samples_left < release) {
        env = env * ((double)st->samples_left / (double)release);
    }

    out = out * env;
    out = (out * (double)st->cur_volume_q8) / 1024.0;
    --st->samples_left;

    if (out > 32767.0) {
        return 32767L;
    }
    if (out < -32768.0) {
        return -32768L;
    }
    return (long)out;
}

#ifdef __cplusplus
extern "C" {
#endif

BWH_SPEECH_API unsigned int BWH_SPEECH_CALL bwh_speech_state_size(void)
{
    return (unsigned int)sizeof(bwh_speech_state);
}

BWH_SPEECH_API void BWH_SPEECH_CALL bwh_speech_default_voice(bwh_speech_voice *voice)
{
    if (voice == 0) {
        return;
    }
    voice->pitch_hz = 115;
    voice->speed_q8 = 256;
    voice->formant_q8 = 256;
    voice->volume_q8 = 256;
    voice->pitch_range_q8 = 256;
    voice->breath_q8 = 12;
}

BWH_SPEECH_API int BWH_SPEECH_CALL bwh_speech_init(bwh_speech_state *st, int sample_rate)
{
    bwh_speech_voice voice;

    if (st == 0) {
        return 0;
    }
    memset(st, 0, sizeof(*st));
    bwh_speech_default_voice(&voice);
    st->voice = voice;
    if (sample_rate < 8000) {
        sample_rate = 8000;
    }
    if (sample_rate > 48000) {
        sample_rate = 48000;
    }
    st->sample_rate = sample_rate;
    st->noise_seed = 1UL;
    st->current_ph = BWH_SPEECH_PH_SIL;
    st->source_done = 1;
    return 1;
}

BWH_SPEECH_API void BWH_SPEECH_CALL bwh_speech_reset(bwh_speech_state *st)
{
    int i;

    if (st == 0) {
        return;
    }
    st->source = 0;
    st->source_done = 1;
    st->samples_left = 0L;
    st->samples_total = 0L;
    st->current_ph = BWH_SPEECH_PH_SIL;
    st->current_stress = 0;
    bwh_speech__clear_input_queue(st);
    bwh_speech__clear_phoneme_queue(st);
    for (i = 0; i < 3; ++i) {
        st->y1[i] = 0.0;
        st->y2[i] = 0.0;
    }
}

BWH_SPEECH_API void BWH_SPEECH_CALL bwh_speech_set_voice(bwh_speech_state *st, const bwh_speech_voice *voice)
{
    if (st == 0 || voice == 0) {
        return;
    }
    st->voice = *voice;
    bwh_speech__sanitize_voice(&st->voice);
}

BWH_SPEECH_API void BWH_SPEECH_CALL bwh_speech_get_voice(const bwh_speech_state *st, bwh_speech_voice *voice)
{
    if (st == 0 || voice == 0) {
        return;
    }
    *voice = st->voice;
}

BWH_SPEECH_API int BWH_SPEECH_CALL bwh_speech_say_arpabet(bwh_speech_state *st, const char *arpabet)
{
    if (st == 0) {
        return 0;
    }
    bwh_speech_reset(st);
    if (arpabet == 0 || *arpabet == 0) {
        return 0;
    }
    st->source = arpabet;
    st->source_done = 0;
    return 1;
}

BWH_SPEECH_API int BWH_SPEECH_CALL bwh_speech_queue_arpabet(bwh_speech_state *st, const char *arpabet)
{
    if (st == 0 || arpabet == 0 || *arpabet == 0) {
        return 0;
    }
    if (!bwh_speech_busy(st)) {
        st->source = arpabet;
        st->source_done = 0;
        return 1;
    }
    return bwh_speech__input_push(st, arpabet);
}

BWH_SPEECH_API unsigned int BWH_SPEECH_CALL bwh_speech_input_queue_count(const bwh_speech_state *st)
{
    if (st == 0) {
        return 0U;
    }
    return st->input_count;
}

BWH_SPEECH_API unsigned int BWH_SPEECH_CALL bwh_speech_phoneme_queue_count(const bwh_speech_state *st)
{
    if (st == 0) {
        return 0U;
    }
    return st->queue_count;
}

BWH_SPEECH_API int BWH_SPEECH_CALL bwh_speech_render_i16(bwh_speech_state *st, short *pcm, unsigned int frames)
{
    unsigned int i;
    long s;

    if (st == 0 || pcm == 0) {
        return 0;
    }

    for (i = 0U; i < frames; ++i) {
        if (st->samples_left <= 0L) {
            if (!bwh_speech__start_next(st)) {
                pcm[i] = 0;
                continue;
            }
        }
        s = bwh_speech__sample(st);
        pcm[i] = bwh_speech__clip_i16(s);
    }
    return bwh_speech_busy(st);
}

BWH_SPEECH_API int BWH_SPEECH_CALL bwh_speech_busy(const bwh_speech_state *st)
{
    if (st == 0) {
        return 0;
    }
    return st->samples_left > 0L || st->queue_count > 0U ||
           !st->source_done || st->input_count > 0U;
}

BWH_SPEECH_API int BWH_SPEECH_CALL bwh_speech_arpabet_id(const char *token, int *stress)
{
    char base[12];
    unsigned int n;
    unsigned int i;
    int s;

    if (stress != 0) {
        *stress = 1;
    }
    if (token == 0 || *token == 0) {
        return -1;
    }

    n = 0U;
    while (token[n] != 0 && n + 1U < sizeof(base)) {
        base[n] = (char)bwh_speech__ascii_upper((unsigned char)token[n]);
        ++n;
    }
    base[n] = 0;
    if (n > 0U && base[n - 1U] >= '0' && base[n - 1U] <= '2') {
        s = base[n - 1U] - '0';
        base[n - 1U] = 0;
        if (stress != 0) {
            *stress = s;
        }
    }

    if (bwh_speech__streq(base, "PAU") || bwh_speech__streq(base, "SIL") ||
        bwh_speech__streq(base, "_") || bwh_speech__streq(base, "|") ||
        bwh_speech__streq(base, "Q")) {
        return BWH_SPEECH_PH_SIL;
    }
    if (bwh_speech__streq(base, "H")) {
        return BWH_SPEECH_PH_HH;
    }
    if (bwh_speech__streq(base, "WH")) {
        return BWH_SPEECH_PH_W;
    }
    if (bwh_speech__streq(base, "AX")) {
        return BWH_SPEECH_PH_AH;
    }
    if (bwh_speech__streq(base, "AXR")) {
        return BWH_SPEECH_PH_ER;
    }
    if (bwh_speech__streq(base, "IX")) {
        return BWH_SPEECH_PH_IH;
    }
    if (bwh_speech__streq(base, "UX")) {
        return BWH_SPEECH_PH_UW;
    }
    if (bwh_speech__streq(base, "EL")) {
        return BWH_SPEECH_PH_L;
    }
    if (bwh_speech__streq(base, "EM")) {
        return BWH_SPEECH_PH_M;
    }
    if (bwh_speech__streq(base, "EN") || bwh_speech__streq(base, "NX")) {
        return BWH_SPEECH_PH_N;
    }
    if (bwh_speech__streq(base, "DX")) {
        return BWH_SPEECH_PH_D;
    }

    for (i = 0U; i < (unsigned int)BWH_SPEECH_PH_COUNT; ++i) {
        if (bwh_speech__streq(base, bwh_speech__phonemes[i].name)) {
            return (int)i;
        }
    }
    return -1;
}

BWH_SPEECH_API const char *BWH_SPEECH_CALL bwh_speech_arpabet_name(int phoneme_id)
{
    if (phoneme_id < 0 || phoneme_id >= BWH_SPEECH_PH_COUNT) {
        return "";
    }
    return bwh_speech__phonemes[phoneme_id].name;
}

#ifdef __cplusplus
}
#endif

#endif /* BWH_SPEECH_IMPLEMENTATION */
#endif /* BWH_SPEECH_H_INCLUDED */
