// Synthesis filter of the MPEG Layer III decoder Morrowind uses for MP3 files
// (0x0045a910-0x0045c8bd). Turns 32 subband samples into 32 samples of sound: a
// fast cosine transform writes them into one of two rings of 16 columns, and a
// window over 16 columns adds them up. The class follows maplay's SynthesisFilter.
#include <mw/common.h>

typedef float real;

// Where the samples go: 1,152 of them, over and over.
class Obuffer {
public:
    Obuffer();
    void append(short value) {
        buffer[position++] = value;
        position %= 1152;
    }

    int position;               // +0x00: in samples
    short* buffer;              // +0x04
};

// cosN_M is 1 / (2 * cos(PI * N / M)).
extern const real cos1_64, cos3_64, cos5_64, cos7_64;
extern const real cos9_64, cos11_64, cos13_64, cos15_64;
extern const real cos17_64, cos19_64, cos21_64, cos23_64;
extern const real cos25_64, cos27_64, cos29_64, cos31_64;
extern const real cos1_32, cos3_32, cos5_32, cos7_32;
extern const real cos9_32, cos11_32, cos13_32, cos15_32;
extern const real cos1_16, cos3_16, cos5_16, cos7_16;
extern const real cos1_8, cos3_8, cos1_4;

extern const real synthesis_window[512];   // 0x00746cdc: the standard's table D

class SynthesisFilter {
public:
    SynthesisFilter(real factor);
    void calculate_pcm_samples(Obuffer* buffer);

private:
    void compute_new_v();
    void compute_pcm_samples(Obuffer* buffer);

    real v1[512];               // +0x0000: a ring of 16 columns with 32 rows
    real v2[512];               // +0x0800: the other one
    real* actual_v;             // +0x1000: v1 or v2
    int actual_write_pos;       // +0x1004: column, 0-15
    real samples[32];           // +0x1008: one for each subband
    int unused;                 // +0x1088
    real scalefactor;           // +0x108C
};
MW_ASSERT_SIZE(SynthesisFilter, 0x1090);

Obuffer::Obuffer() {   // 0x0045c8c0
    buffer = new short[1152];
    position = 0;
}

SynthesisFilter::SynthesisFilter(real factor) {   // 0x0045a910
    scalefactor = factor;
    real* p1;
    real* p2;
    for (p1 = v1 + 512, p2 = v2 + 512; p1 > v1;) *--p1 = *--p2 = 0.0f;
    for (p1 = samples + 32; p1 > samples;) *--p1 = 0.0f;
    actual_v = v1;
    actual_write_pos = 15;
}

void SynthesisFilter::compute_new_v() {   // 0x0045a980
    real p[16];
    real pp[16];
    real new_v[32];
    real tmp1;
    real tmp2;

    // The even outputs, from the sums of opposite samples.
    const real* s = samples;
    p[0] = s[0] + s[31];
    p[1] = s[1] + s[30];
    p[2] = s[2] + s[29];
    p[3] = s[3] + s[28];
    p[4] = s[4] + s[27];
    p[5] = s[5] + s[26];
    p[6] = s[6] + s[25];
    p[7] = s[7] + s[24];
    p[8] = s[8] + s[23];
    p[9] = s[9] + s[22];
    p[10] = s[10] + s[21];
    p[11] = s[11] + s[20];
    p[12] = s[12] + s[19];
    p[13] = s[13] + s[18];
    p[14] = s[14] + s[17];
    p[15] = s[15] + s[16];
    pp[0] = p[0] + p[15];
    pp[1] = p[1] + p[14];
    pp[2] = p[2] + p[13];
    pp[3] = p[3] + p[12];
    pp[4] = p[4] + p[11];
    pp[5] = p[5] + p[10];
    pp[6] = p[6] + p[9];
    pp[7] = p[7] + p[8];
    pp[8] = (p[0] - p[15]) * cos1_32;
    pp[9] = (p[1] - p[14]) * cos3_32;
    pp[10] = (p[2] - p[13]) * cos5_32;
    pp[11] = (p[3] - p[12]) * cos7_32;
    pp[12] = (p[4] - p[11]) * cos9_32;
    pp[13] = (p[5] - p[10]) * cos11_32;
    pp[14] = (p[6] - p[9]) * cos13_32;
    pp[15] = (p[7] - p[8]) * cos15_32;
    p[0] = pp[0] + pp[7];
    p[1] = pp[1] + pp[6];
    p[2] = pp[2] + pp[5];
    p[3] = pp[3] + pp[4];
    p[4] = (pp[0] - pp[7]) * cos1_16;
    p[5] = (pp[1] - pp[6]) * cos3_16;
    p[6] = (pp[2] - pp[5]) * cos5_16;
    p[7] = (pp[3] - pp[4]) * cos7_16;
    p[8] = pp[8] + pp[15];
    p[9] = pp[9] + pp[14];
    p[10] = pp[10] + pp[13];
    p[11] = pp[11] + pp[12];
    p[12] = (pp[8] - pp[15]) * cos1_16;
    p[13] = (pp[9] - pp[14]) * cos3_16;
    p[14] = (pp[10] - pp[13]) * cos5_16;
    p[15] = (pp[11] - pp[12]) * cos7_16;
    pp[0] = p[0] + p[3];
    pp[1] = p[1] + p[2];
    pp[2] = (p[0] - p[3]) * cos1_8;
    pp[3] = (p[1] - p[2]) * cos3_8;
    pp[4] = p[4] + p[7];
    pp[5] = p[5] + p[6];
    pp[6] = (p[4] - p[7]) * cos1_8;
    pp[7] = (p[5] - p[6]) * cos3_8;
    pp[8] = p[8] + p[11];
    pp[9] = p[9] + p[10];
    pp[10] = (p[8] - p[11]) * cos1_8;
    pp[11] = (p[9] - p[10]) * cos3_8;
    pp[12] = p[12] + p[15];
    pp[13] = p[13] + p[14];
    pp[14] = (p[12] - p[15]) * cos1_8;
    pp[15] = (p[13] - p[14]) * cos3_8;
    p[0] = pp[0] + pp[1];
    p[1] = (pp[0] - pp[1]) * cos1_4;
    p[2] = pp[2] + pp[3];
    p[3] = (pp[2] - pp[3]) * cos1_4;
    p[4] = pp[4] + pp[5];
    p[5] = (pp[4] - pp[5]) * cos1_4;
    p[6] = pp[6] + pp[7];
    p[7] = (pp[6] - pp[7]) * cos1_4;
    p[8] = pp[8] + pp[9];
    p[9] = (pp[8] - pp[9]) * cos1_4;
    p[10] = pp[10] + pp[11];
    p[11] = (pp[10] - pp[11]) * cos1_4;
    p[12] = pp[12] + pp[13];
    p[13] = (pp[12] - pp[13]) * cos1_4;
    p[14] = pp[14] + pp[15];
    p[15] = (pp[14] - pp[15]) * cos1_4;
    new_v[19] = -(new_v[4] = (new_v[12] = p[7]) + p[5]) - p[6];
    new_v[27] = -p[6] - p[7] - p[4];
    new_v[6] = (new_v[10] = (new_v[14] = p[15]) + p[11]) + p[13];
    new_v[17] = -(new_v[2] = p[15] + p[13] + p[9]) - p[14];
    new_v[21] = (tmp1 = -p[14] - p[15] - p[10] - p[11]) - p[13];
    new_v[29] = -p[14] - p[15] - p[12] - p[8];
    new_v[25] = tmp1 - p[12];
    new_v[31] = -p[0];
    new_v[0] = p[1];
    new_v[23] = -(new_v[8] = p[3]) - p[2];

    // The same for the odd outputs, from the differences.
    p[0] = (samples[0] - samples[31]) * cos1_64;
    p[1] = (samples[1] - samples[30]) * cos3_64;
    p[2] = (samples[2] - samples[29]) * cos5_64;
    p[3] = (samples[3] - samples[28]) * cos7_64;
    p[4] = (samples[4] - samples[27]) * cos9_64;
    p[5] = (samples[5] - samples[26]) * cos11_64;
    p[6] = (samples[6] - samples[25]) * cos13_64;
    p[7] = (samples[7] - samples[24]) * cos15_64;
    p[8] = (samples[8] - samples[23]) * cos17_64;
    p[9] = (samples[9] - samples[22]) * cos19_64;
    p[10] = (samples[10] - samples[21]) * cos21_64;
    p[11] = (samples[11] - samples[20]) * cos23_64;
    p[12] = (samples[12] - samples[19]) * cos25_64;
    p[13] = (samples[13] - samples[18]) * cos27_64;
    p[14] = (samples[14] - samples[17]) * cos29_64;
    p[15] = (samples[15] - samples[16]) * cos31_64;
    pp[0] = p[0] + p[15];
    pp[1] = p[1] + p[14];
    pp[2] = p[2] + p[13];
    pp[3] = p[3] + p[12];
    pp[4] = p[4] + p[11];
    pp[5] = p[5] + p[10];
    pp[6] = p[6] + p[9];
    pp[7] = p[7] + p[8];
    pp[8] = (p[0] - p[15]) * cos1_32;
    pp[9] = (p[1] - p[14]) * cos3_32;
    pp[10] = (p[2] - p[13]) * cos5_32;
    pp[11] = (p[3] - p[12]) * cos7_32;
    pp[12] = (p[4] - p[11]) * cos9_32;
    pp[13] = (p[5] - p[10]) * cos11_32;
    pp[14] = (p[6] - p[9]) * cos13_32;
    pp[15] = (p[7] - p[8]) * cos15_32;
    p[0] = pp[0] + pp[7];
    p[1] = pp[1] + pp[6];
    p[2] = pp[2] + pp[5];
    p[3] = pp[3] + pp[4];
    p[4] = (pp[0] - pp[7]) * cos1_16;
    p[5] = (pp[1] - pp[6]) * cos3_16;
    p[6] = (pp[2] - pp[5]) * cos5_16;
    p[7] = (pp[3] - pp[4]) * cos7_16;
    p[8] = pp[8] + pp[15];
    p[9] = pp[9] + pp[14];
    p[10] = pp[10] + pp[13];
    p[11] = pp[11] + pp[12];
    p[12] = (pp[8] - pp[15]) * cos1_16;
    p[13] = (pp[9] - pp[14]) * cos3_16;
    p[14] = (pp[10] - pp[13]) * cos5_16;
    p[15] = (pp[11] - pp[12]) * cos7_16;
    pp[0] = p[0] + p[3];
    pp[1] = p[1] + p[2];
    pp[2] = (p[0] - p[3]) * cos1_8;
    pp[3] = (p[1] - p[2]) * cos3_8;
    pp[4] = p[4] + p[7];
    pp[5] = p[5] + p[6];
    pp[6] = (p[4] - p[7]) * cos1_8;
    pp[7] = (p[5] - p[6]) * cos3_8;
    pp[8] = p[8] + p[11];
    pp[9] = p[9] + p[10];
    pp[10] = (p[8] - p[11]) * cos1_8;
    pp[11] = (p[9] - p[10]) * cos3_8;
    pp[12] = p[12] + p[15];
    pp[13] = p[13] + p[14];
    pp[14] = (p[12] - p[15]) * cos1_8;
    pp[15] = (p[13] - p[14]) * cos3_8;
    p[0] = pp[0] + pp[1];
    p[1] = (pp[0] - pp[1]) * cos1_4;
    p[2] = pp[2] + pp[3];
    p[3] = (pp[2] - pp[3]) * cos1_4;
    p[4] = pp[4] + pp[5];
    p[5] = (pp[4] - pp[5]) * cos1_4;
    p[6] = pp[6] + pp[7];
    p[7] = (pp[6] - pp[7]) * cos1_4;
    p[8] = pp[8] + pp[9];
    p[9] = (pp[8] - pp[9]) * cos1_4;
    p[10] = pp[10] + pp[11];
    p[11] = (pp[10] - pp[11]) * cos1_4;
    p[12] = pp[12] + pp[13];
    p[13] = (pp[12] - pp[13]) * cos1_4;
    p[14] = pp[14] + pp[15];
    p[15] = (pp[14] - pp[15]) * cos1_4;
    new_v[5] = (new_v[11] = (new_v[13] = (new_v[15] = p[15]) + p[7]) + p[11]) + p[5] + p[13];
    new_v[7] = (new_v[9] = p[15] + p[11] + p[3]) + p[13];
    new_v[16] = -(new_v[1] = (tmp1 = p[13] + p[15] + p[9]) + p[1]) - p[14];
    new_v[18] = -(new_v[3] = tmp1 + p[5] + p[7]) - p[6] - p[14];
    new_v[22] = (tmp1 = -p[10] - p[11] - p[14] - p[15]) - p[13] - p[2] - p[3];
    new_v[20] = tmp1 - p[13] - p[5] - p[6] - p[7];
    new_v[24] = tmp1 - p[12] - p[2] - p[3];
    new_v[26] = tmp1 - p[12] - (tmp2 = p[4] + p[6] + p[7]);
    new_v[30] = (tmp1 = -p[8] - p[12] - p[14] - p[15]) - p[0];
    new_v[28] = tmp1 - tmp2;

    // The transform's 32 values stand for 64, which the window reads from both rings.
    real* x = actual_v + actual_write_pos;
    x[0] = new_v[0];
    x[1 * 16] = new_v[1];
    x[2 * 16] = new_v[2];
    x[3 * 16] = new_v[3];
    x[4 * 16] = new_v[4];
    x[5 * 16] = new_v[5];
    x[6 * 16] = new_v[6];
    x[7 * 16] = new_v[7];
    x[8 * 16] = new_v[8];
    x[9 * 16] = new_v[9];
    x[10 * 16] = new_v[10];
    x[11 * 16] = new_v[11];
    x[12 * 16] = new_v[12];
    x[13 * 16] = new_v[13];
    x[14 * 16] = new_v[14];
    x[15 * 16] = new_v[15];
    x[16 * 16] = 0.0f;
    x[17 * 16] = -new_v[15];
    x[18 * 16] = -new_v[14];
    x[19 * 16] = -new_v[13];
    x[20 * 16] = -new_v[12];
    x[21 * 16] = -new_v[11];
    x[22 * 16] = -new_v[10];
    x[23 * 16] = -new_v[9];
    x[24 * 16] = -new_v[8];
    x[25 * 16] = -new_v[7];
    x[26 * 16] = -new_v[6];
    x[27 * 16] = -new_v[5];
    x[28 * 16] = -new_v[4];
    x[29 * 16] = -new_v[3];
    x[30 * 16] = -new_v[2];
    x[31 * 16] = -new_v[1];

    x = (actual_v == v1 ? v2 : v1) + actual_write_pos;
    x[0] = -new_v[0];
    x[1 * 16] = new_v[16];
    x[2 * 16] = new_v[17];
    x[3 * 16] = new_v[18];
    x[4 * 16] = new_v[19];
    x[5 * 16] = new_v[20];
    x[6 * 16] = new_v[21];
    x[7 * 16] = new_v[22];
    x[8 * 16] = new_v[23];
    x[9 * 16] = new_v[24];
    x[10 * 16] = new_v[25];
    x[11 * 16] = new_v[26];
    x[12 * 16] = new_v[27];
    x[13 * 16] = new_v[28];
    x[14 * 16] = new_v[29];
    x[15 * 16] = new_v[30];
    x[16 * 16] = new_v[31];
    x[17 * 16] = new_v[30];
    x[18 * 16] = new_v[29];
    x[19 * 16] = new_v[28];
    x[20 * 16] = new_v[27];
    x[21 * 16] = new_v[26];
    x[22 * 16] = new_v[25];
    x[23 * 16] = new_v[24];
    x[24 * 16] = new_v[23];
    x[25 * 16] = new_v[22];
    x[26 * 16] = new_v[21];
    x[27 * 16] = new_v[20];
    x[28 * 16] = new_v[19];
    x[29 * 16] = new_v[18];
    x[30 * 16] = new_v[17];
    x[31 * 16] = new_v[16];
}

static inline short clip(real sample) {
    return (sample > 32767.0f) ? 32767 : (sample < -32768.0f) ? -32768 : (short)sample;
}

// The window's rows start at another column of the ring for each write position.
// Written out 16 times, this needs no index that wraps around.
void SynthesisFilter::compute_pcm_samples(Obuffer* buffer) {   // 0x0045b860
    const real* vp = actual_v;
    switch (actual_write_pos) {
    case 0: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[0] * dp[0] + vp[15] * dp[1] + vp[14] * dp[2] + vp[13] * dp[3]
                + vp[12] * dp[4] + vp[11] * dp[5] + vp[10] * dp[6] + vp[9] * dp[7]
                + vp[8] * dp[8] + vp[7] * dp[9] + vp[6] * dp[10] + vp[5] * dp[11]
                + vp[4] * dp[12] + vp[3] * dp[13] + vp[2] * dp[14] + vp[1] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 1: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[1] * dp[0] + vp[0] * dp[1] + vp[15] * dp[2] + vp[14] * dp[3]
                + vp[13] * dp[4] + vp[12] * dp[5] + vp[11] * dp[6] + vp[10] * dp[7]
                + vp[9] * dp[8] + vp[8] * dp[9] + vp[7] * dp[10] + vp[6] * dp[11]
                + vp[5] * dp[12] + vp[4] * dp[13] + vp[3] * dp[14] + vp[2] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 2: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[2] * dp[0] + vp[1] * dp[1] + vp[0] * dp[2] + vp[15] * dp[3]
                + vp[14] * dp[4] + vp[13] * dp[5] + vp[12] * dp[6] + vp[11] * dp[7]
                + vp[10] * dp[8] + vp[9] * dp[9] + vp[8] * dp[10] + vp[7] * dp[11]
                + vp[6] * dp[12] + vp[5] * dp[13] + vp[4] * dp[14] + vp[3] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 3: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[3] * dp[0] + vp[2] * dp[1] + vp[1] * dp[2] + vp[0] * dp[3]
                + vp[15] * dp[4] + vp[14] * dp[5] + vp[13] * dp[6] + vp[12] * dp[7]
                + vp[11] * dp[8] + vp[10] * dp[9] + vp[9] * dp[10] + vp[8] * dp[11]
                + vp[7] * dp[12] + vp[6] * dp[13] + vp[5] * dp[14] + vp[4] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 4: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[4] * dp[0] + vp[3] * dp[1] + vp[2] * dp[2] + vp[1] * dp[3]
                + vp[0] * dp[4] + vp[15] * dp[5] + vp[14] * dp[6] + vp[13] * dp[7]
                + vp[12] * dp[8] + vp[11] * dp[9] + vp[10] * dp[10] + vp[9] * dp[11]
                + vp[8] * dp[12] + vp[7] * dp[13] + vp[6] * dp[14] + vp[5] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 5: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[5] * dp[0] + vp[4] * dp[1] + vp[3] * dp[2] + vp[2] * dp[3]
                + vp[1] * dp[4] + vp[0] * dp[5] + vp[15] * dp[6] + vp[14] * dp[7]
                + vp[13] * dp[8] + vp[12] * dp[9] + vp[11] * dp[10] + vp[10] * dp[11]
                + vp[9] * dp[12] + vp[8] * dp[13] + vp[7] * dp[14] + vp[6] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 6: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[6] * dp[0] + vp[5] * dp[1] + vp[4] * dp[2] + vp[3] * dp[3]
                + vp[2] * dp[4] + vp[1] * dp[5] + vp[0] * dp[6] + vp[15] * dp[7]
                + vp[14] * dp[8] + vp[13] * dp[9] + vp[12] * dp[10] + vp[11] * dp[11]
                + vp[10] * dp[12] + vp[9] * dp[13] + vp[8] * dp[14] + vp[7] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 7: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[7] * dp[0] + vp[6] * dp[1] + vp[5] * dp[2] + vp[4] * dp[3]
                + vp[3] * dp[4] + vp[2] * dp[5] + vp[1] * dp[6] + vp[0] * dp[7]
                + vp[15] * dp[8] + vp[14] * dp[9] + vp[13] * dp[10] + vp[12] * dp[11]
                + vp[11] * dp[12] + vp[10] * dp[13] + vp[9] * dp[14] + vp[8] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 8: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[8] * dp[0] + vp[7] * dp[1] + vp[6] * dp[2] + vp[5] * dp[3]
                + vp[4] * dp[4] + vp[3] * dp[5] + vp[2] * dp[6] + vp[1] * dp[7]
                + vp[0] * dp[8] + vp[15] * dp[9] + vp[14] * dp[10] + vp[13] * dp[11]
                + vp[12] * dp[12] + vp[11] * dp[13] + vp[10] * dp[14] + vp[9] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 9: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[9] * dp[0] + vp[8] * dp[1] + vp[7] * dp[2] + vp[6] * dp[3]
                + vp[5] * dp[4] + vp[4] * dp[5] + vp[3] * dp[6] + vp[2] * dp[7]
                + vp[1] * dp[8] + vp[0] * dp[9] + vp[15] * dp[10] + vp[14] * dp[11]
                + vp[13] * dp[12] + vp[12] * dp[13] + vp[11] * dp[14] + vp[10] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 10: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[10] * dp[0] + vp[9] * dp[1] + vp[8] * dp[2] + vp[7] * dp[3]
                + vp[6] * dp[4] + vp[5] * dp[5] + vp[4] * dp[6] + vp[3] * dp[7]
                + vp[2] * dp[8] + vp[1] * dp[9] + vp[0] * dp[10] + vp[15] * dp[11]
                + vp[14] * dp[12] + vp[13] * dp[13] + vp[12] * dp[14] + vp[11] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 11: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[11] * dp[0] + vp[10] * dp[1] + vp[9] * dp[2] + vp[8] * dp[3]
                + vp[7] * dp[4] + vp[6] * dp[5] + vp[5] * dp[6] + vp[4] * dp[7]
                + vp[3] * dp[8] + vp[2] * dp[9] + vp[1] * dp[10] + vp[0] * dp[11]
                + vp[15] * dp[12] + vp[14] * dp[13] + vp[13] * dp[14] + vp[12] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 12: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[12] * dp[0] + vp[11] * dp[1] + vp[10] * dp[2] + vp[9] * dp[3]
                + vp[8] * dp[4] + vp[7] * dp[5] + vp[6] * dp[6] + vp[5] * dp[7]
                + vp[4] * dp[8] + vp[3] * dp[9] + vp[2] * dp[10] + vp[1] * dp[11]
                + vp[0] * dp[12] + vp[15] * dp[13] + vp[14] * dp[14] + vp[13] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 13: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[13] * dp[0] + vp[12] * dp[1] + vp[11] * dp[2] + vp[10] * dp[3]
                + vp[9] * dp[4] + vp[8] * dp[5] + vp[7] * dp[6] + vp[6] * dp[7]
                + vp[5] * dp[8] + vp[4] * dp[9] + vp[3] * dp[10] + vp[2] * dp[11]
                + vp[1] * dp[12] + vp[0] * dp[13] + vp[15] * dp[14] + vp[14] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 14: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[14] * dp[0] + vp[13] * dp[1] + vp[12] * dp[2] + vp[11] * dp[3]
                + vp[10] * dp[4] + vp[9] * dp[5] + vp[8] * dp[6] + vp[7] * dp[7]
                + vp[6] * dp[8] + vp[5] * dp[9] + vp[4] * dp[10] + vp[3] * dp[11]
                + vp[2] * dp[12] + vp[1] * dp[13] + vp[0] * dp[14] + vp[15] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    case 15: {
        for (const real* dp = synthesis_window; dp < synthesis_window + 512; dp += 16, vp += 16) {
            real sample = (vp[15] * dp[0] + vp[14] * dp[1] + vp[13] * dp[2] + vp[12] * dp[3]
                + vp[11] * dp[4] + vp[10] * dp[5] + vp[9] * dp[6] + vp[8] * dp[7]
                + vp[7] * dp[8] + vp[6] * dp[9] + vp[5] * dp[10] + vp[4] * dp[11]
                + vp[3] * dp[12] + vp[2] * dp[13] + vp[1] * dp[14] + vp[0] * dp[15]) * scalefactor;
            buffer->append(clip(sample));
        }
        break;
    }
    }
}

void SynthesisFilter::calculate_pcm_samples(Obuffer* buffer) {   // 0x0045c860
    compute_new_v();
    compute_pcm_samples(buffer);
    actual_write_pos = (actual_write_pos + 1) & 15;
    actual_v = (actual_v == v1) ? v2 : v1;
    for (real* p = samples + 32; p > samples;) *--p = 0.0f;
}
