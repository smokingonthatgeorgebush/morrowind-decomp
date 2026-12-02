// 0x00431170
class F00431170 {
public:
    int Get();
    int m_i;
};
int F00431170::Get() { return m_i; }
// 0x00459c70
class F00459c70 {
public:
    bool Get();
};
bool F00459c70::Get() { return false; }
// 0x004ee8b0
class F004ee8b0 {
public:
    int Get();
    int m_i;
};
int F004ee8b0::Get() { return m_i; }
// 0x0050f440
class F0050f440 {
public:
    F0050f440* Get();
};
F0050f440* F0050f440::Get() { return this; }
// 0x00582b40
class F00582b40 {
public:
    void Set(int, int);
};
void F00582b40::Set(int, int) {}
// 0x0058d230
class F0058d230 {
public:
    void Set(int, int);
};
void F0058d230::Set(int, int) {}
// 0x006675ed
class F006675ed {
public:
    F006675ed* Get();
};
F006675ed* F006675ed::Get() { return this; }
// 0x00671bb7
class F00671bb7 {
public:
    void Set(int, int, int);
};
void F00671bb7::Set(int, int, int) {}
// 0x0040d3b0
class F0040d3b0 {
public:
    float Get();
    char m_pad[0x8];
    float m_f;
};
float F0040d3b0::Get() { return m_f; }
// 0x004195d0
class F004195d0 {
public:
    int Get();
    char m_pad[0xc];
    int m_i;
};
int F004195d0::Get() { return m_i; }
// 0x004396a0
class F004396a0 {
public:
    int Get();
    char m_pad[0x8];
    int m_i;
};
int F004396a0::Get() { return m_i; }
// 0x0045e5c0
class F0045e5c0 {
public:
    char* Get();
    char m_ac[0x29]; // the object extends at least this far
};
char* F0045e5c0::Get() { return m_ac + 0x28; }
// 0x00467350
class F00467350 {
public:
    int Get();
    char m_pad[0x14];
    int m_i;
};
int F00467350::Get() { return m_i; }
// 0x004957e0
class F004957e0 {
public:
    char* Get();
    char m_ac[0x41]; // the object extends at least this far
};
char* F004957e0::Get() { return m_ac + 0x40; }
// 0x0049c0b0
class F0049c0b0 {
public:
    int Get();
    char m_pad[0x78];
    int m_i;
};
int F0049c0b0::Get() { return m_i; }
// 0x004adec0
class F004adec0 {
public:
    float Get();
    char m_pad[0x78];
    float m_f;
};
float F004adec0::Get() { return m_f; }
// 0x004adf90
class F004adf90 {
public:
    int Get();
    char m_pad[0x68];
    int m_i;
};
int F004adf90::Get() { return m_i; }
// 0x004ae050
class F004ae050 {
public:
    char* Get();
    char m_ac[0x69]; // the object extends at least this far
};
char* F004ae050::Get() { return m_ac + 0x68; }
// 0x004ae070
class F004ae070 {
public:
    int Get();
    char m_pad[0x58];
    int m_i;
};
int F004ae070::Get() { return m_i; }
// 0x004ae0c0
class F004ae0c0 {
public:
    int Get();
    char m_pad[0x64];
    int m_i;
};
int F004ae0c0::Get() { return m_i; }
// 0x004ae520
class F004ae520 {
public:
    float Get();
    char m_pad[0x54];
    float m_f;
};
float F004ae520::Get() { return m_f; }
// 0x004ae570
class F004ae570 {
public:
    int Get();
    char m_pad[0x48];
    int m_i;
};
int F004ae570::Get() { return m_i; }
// 0x004c9560
class F004c9560 {
public:
    char* Get();
    char m_ac[0x11]; // the object extends at least this far
};
char* F004c9560::Get() { return m_ac + 0x10; }
// 0x004d3ee0
class F004d3ee0 {
public:
    int Get();
    char m_pad[0x70];
    int m_i;
};
int F004d3ee0::Get() { return m_i; }
// 0x004d3ef0
class F004d3ef0 {
public:
    float Get();
    char m_pad[0x58];
    float m_f;
};
float F004d3ef0::Get() { return m_f; }
// 0x004d3f00
class F004d3f00 {
public:
    int Get();
    char m_pad[0x5c];
    int m_i;
};
int F004d3f00::Get() { return m_i; }
// 0x004d3f10
class F004d3f10 {
public:
    char* Get();
    char m_ac[0x35]; // the object extends at least this far
};
char* F004d3f10::Get() { return m_ac + 0x34; }
// 0x004d3f20
class F004d3f20 {
public:
    int Get();
    char m_pad[0x4c];
    int m_i;
};
int F004d3f20::Get() { return m_i; }
// 0x004daec0
class F004daec0 {
public:
    int Get();
    char m_pad[0x6c];
    int m_i;
};
int F004daec0::Get() { return m_i; }
// 0x004db0d0
class F004db0d0 {
public:
    int Get();
    char m_pad[0x74];
    int m_i;
};
int F004db0d0::Get() { return m_i; }
// 0x004de060
class F004de060 {
public:
    char* Get();
    char m_ac[0x59]; // the object extends at least this far
};
char* F004de060::Get() { return m_ac + 0x58; }
// 0x004f0fb0
class F004f0fb0 {
public:
    int Get();
    char m_pad[0x14];
    int m_i;
};
int F004f0fb0::Get() { return m_i; }
// 0x004f1ac0
class F004f1ac0 {
public:
    int Get();
    char m_pad[0x8];
    int m_i;
};
int F004f1ac0::Get() { return m_i; }
// 0x0050e030
class F0050e030 {
public:
    int Get();
    char m_pad[0x2c];
    int m_i;
};
int F0050e030::Get() { return m_i; }
// 0x0050e590
class F0050e590 {
public:
    int Get();
    char m_pad[0x18];
    int m_i;
};
int F0050e590::Get() { return m_i; }
// 0x0050f570
class F0050f570 {
public:
    float Get();
    char m_pad[0x34];
    float m_f;
};
float F0050f570::Get() { return m_f; }
// 0x0050f580
class F0050f580 {
public:
    int Get();
    char m_pad[0x28];
    int m_i;
};
int F0050f580::Get() { return m_i; }
// 0x0050f590
class F0050f590 {
public:
    float Get();
    char m_pad[0x2c];
    float m_f;
};
float F0050f590::Get() { return m_f; }
// 0x0050f620
class F0050f620 {
public:
    char* Get();
    char m_ac[0x3d]; // the object extends at least this far
};
char* F0050f620::Get() { return m_ac + 0x3c; }
// 0x0050f630
class F0050f630 {
public:
    int Get();
    char m_pad[0x20];
    int m_i;
};
int F0050f630::Get() { return m_i; }
// 0x0050f910
class F0050f910 {
public:
    char* Get();
    char m_ac[0x5]; // the object extends at least this far
};
char* F0050f910::Get() { return m_ac + 0x4; }
// 0x0050f920
class F0050f920 {
public:
    int Get();
    char m_pad[0x24];
    int m_i;
};
int F0050f920::Get() { return m_i; }
// 0x0050f930
class F0050f930 {
public:
    char* Get();
    char m_ac[0x7d]; // the object extends at least this far
};
char* F0050f930::Get() { return m_ac + 0x7c; }
// 0x0050fb90
class F0050fb90 {
public:
    int Get();
    char m_pad[0x10];
    int m_i;
};
int F0050fb90::Get() { return m_i; }
// 0x0050fba0
class F0050fba0 {
public:
    int Get();
    char m_pad[0x4];
    int m_i;
};
int F0050fba0::Get() { return m_i; }
// 0x0050fcc0
class F0050fcc0 {
public:
    char* Get();
    char m_ac[0x55]; // the object extends at least this far
};
char* F0050fcc0::Get() { return m_ac + 0x54; }
// 0x0050fcd0
class F0050fcd0 {
public:
    char* Get();
    char m_ac[0x41]; // the object extends at least this far
};
char* F0050fcd0::Get() { return m_ac + 0x40; }
// 0x00412840
class F00412840 {
public:
    int Get();
    char m_pad[0x9c];
    int m_i;
};
int F00412840::Get() { return m_i; }
// 0x00475850
class F00475850 {
public:
    int Get();
    char m_pad[0x128];
    int m_i;
};
int F00475850::Get() { return m_i; }
// 0x0048e350
class F0048e350 {
public:
    int Get();
    char m_pad[0xb540];
    int m_i;
};
int F0048e350::Get() { return m_i; }
// 0x00494370
class F00494370 {
public:
    int Get();
    char m_pad[0x13c];
    int m_i;
};
int F00494370::Get() { return m_i; }
// 0x0049f8c0
class F0049f8c0 {
public:
    int Get();
    char m_pad[0x80];
    int m_i;
};
int F0049f8c0::Get() { return m_i; }
// 0x0049f8d0
class F0049f8d0 {
public:
    int Get();
    char m_pad[0xa4];
    int m_i;
};
int F0049f8d0::Get() { return m_i; }
// 0x0049f8f0
class F0049f8f0 {
public:
    int Get();
    char m_pad[0xd8];
    int m_i;
};
int F0049f8f0::Get() { return m_i; }
// 0x0049f910
class F0049f910 {
public:
    int Get();
    char m_pad[0xe4];
    int m_i;
};
int F0049f910::Get() { return m_i; }
// 0x0049f920
class F0049f920 {
public:
    int Get();
    char m_pad[0xe0];
    int m_i;
};
int F0049f920::Get() { return m_i; }
// 0x0049f960
class F0049f960 {
public:
    int Get();
    char m_pad[0x88];
    int m_i;
};
int F0049f960::Get() { return m_i; }
// 0x004a9ec0
class F004a9ec0 {
public:
    int Get();
    char m_pad[0xdc];
    int m_i;
};
int F004a9ec0::Get() { return m_i; }
// 0x004a9ed0
class F004a9ed0 {
public:
    int Get();
    char m_pad[0xe0];
    int m_i;
};
int F004a9ed0::Get() { return m_i; }
// 0x004a9ee0
class F004a9ee0 {
public:
    int Get();
    char m_pad[0xe4];
    int m_i;
};
int F004a9ee0::Get() { return m_i; }
// 0x004a9ef0
class F004a9ef0 {
public:
    int Get();
    char m_pad[0xe8];
    int m_i;
};
int F004a9ef0::Get() { return m_i; }
// 0x004adf20
class F004adf20 {
public:
    float Get();
    char m_pad[0xac];
    float m_f;
};
float F004adf20::Get() { return m_f; }
// 0x004adf70
class F004adf70 {
public:
    int Get();
    char m_pad[0xc0];
    int m_i;
};
int F004adf70::Get() { return m_i; }
// 0x004ae060
class F004ae060 {
public:
    float Get();
    char m_pad[0xa8];
    float m_f;
};
float F004ae060::Get() { return m_f; }
// 0x004ae0f0
class F004ae0f0 {
public:
    float Get();
    char m_pad[0xb4];
    float m_f;
};
float F004ae0f0::Get() { return m_f; }
// 0x004d5ed0
class F004d5ed0 {
public:
    char* Get();
    char m_ac[0xc9]; // the object extends at least this far
};
char* F004d5ed0::Get() { return m_ac + 0xc8; }
// 0x004dad70
class F004dad70 {
public:
    int Get();
    char m_pad[0xb0];
    int m_i;
};
int F004dad70::Get() { return m_i; }
// 0x004dad90
class F004dad90 {
public:
    int Get();
    char m_pad[0xb8];
    int m_i;
};
int F004dad90::Get() { return m_i; }
// 0x004dae60
class F004dae60 {
public:
    int Get();
    char m_pad[0xac];
    int m_i;
};
int F004dae60::Get() { return m_i; }
// 0x004daea0
class F004daea0 {
public:
    char* Get();
    char m_ac[0xe1]; // the object extends at least this far
};
char* F004daea0::Get() { return m_ac + 0xe0; }
// 0x004daeb0
class F004daeb0 {
public:
    int Get();
    char m_pad[0xdc];
    int m_i;
};
int F004daeb0::Get() { return m_i; }
// 0x004e2850
class F004e2850 {
public:
    int Get();
    char m_pad[0x8c];
    int m_i;
};
int F004e2850::Get() { return m_i; }
// 0x0050f560
class F0050f560 {
public:
    float Get();
    char m_pad[0x2ec];
    float m_f;
};
float F0050f560::Get() { return m_f; }
// 0x0050f6c0
class F0050f6c0 {
public:
    int Get();
    char m_pad[0x234];
    int m_i;
};
int F0050f6c0::Get() { return m_i; }
// 0x0050f740
class F0050f740 {
public:
    char* Get();
    char m_ac[0x2b5]; // the object extends at least this far
};
char* F0050f740::Get() { return m_ac + 0x2b4; }
// 0x0050f750
class F0050f750 {
public:
    char* Get();
    char m_ac[0x2c1]; // the object extends at least this far
};
char* F0050f750::Get() { return m_ac + 0x2c0; }
// 0x0050f760
class F0050f760 {
public:
    char* Get();
    char m_ac[0x2d9]; // the object extends at least this far
};
char* F0050f760::Get() { return m_ac + 0x2d8; }
// 0x0050f770
class F0050f770 {
public:
    int Get();
    char m_pad[0x350];
    int m_i;
};
int F0050f770::Get() { return m_i; }
// 0x0050f780
class F0050f780 {
public:
    int Get();
    char m_pad[0x354];
    int m_i;
};
int F0050f780::Get() { return m_i; }
// 0x0050f790
class F0050f790 {
public:
    int Get();
    char m_pad[0x358];
    int m_i;
};
int F0050f790::Get() { return m_i; }
// 0x0050f7a0
class F0050f7a0 {
public:
    int Get();
    char m_pad[0x35c];
    int m_i;
};
int F0050f7a0::Get() { return m_i; }
// 0x0050f870
class F0050f870 {
public:
    char* Get();
    char m_ac[0x1c5]; // the object extends at least this far
};
char* F0050f870::Get() { return m_ac + 0x1c4; }
// 0x0050f8d0
class F0050f8d0 {
public:
    int Get();
    char m_pad[0x108];
    int m_i;
};
int F0050f8d0::Get() { return m_i; }
// 0x0050f8e0
class F0050f8e0 {
public:
    int Get();
    char m_pad[0x364];
    int m_i;
};
int F0050f8e0::Get() { return m_i; }
// 0x0050f950
class F0050f950 {
public:
    int Get();
    char m_pad[0x560];
    int m_i;
};
int F0050f950::Get() { return m_i; }
// 0x0050f9e0
class F0050f9e0 {
public:
    int Get();
    char m_pad[0x660];
    int m_i;
};
int F0050f9e0::Get() { return m_i; }
// 0x0050f9f0
class F0050f9f0 {
public:
    int Get();
    char m_pad[0x670];
    int m_i;
};
int F0050f9f0::Get() { return m_i; }
// 0x0050fb50
class F0050fb50 {
public:
    int Get();
    char m_pad[0x298];
    int m_i;
};
int F0050fb50::Get() { return m_i; }
// 0x0050fc10
class F0050fc10 {
public:
    char* Get();
    char m_ac[0xb1]; // the object extends at least this far
};
char* F0050fc10::Get() { return m_ac + 0xb0; }
// 0x0050fc20
class F0050fc20 {
public:
    char* Get();
    char m_ac[0xa1]; // the object extends at least this far
};
char* F0050fc20::Get() { return m_ac + 0xa0; }
// 0x00521b50
class F00521b50 {
public:
    char* Get();
    char m_ac[0x95]; // the object extends at least this far
};
char* F00521b50::Get() { return m_ac + 0x94; }
// 0x00521b60
class F00521b60 {
public:
    char* Get();
    char m_ac[0x81]; // the object extends at least this far
};
char* F00521b60::Get() { return m_ac + 0x80; }
// 0x005264b0
class F005264b0 {
public:
    int Get();
    char m_pad[0x244];
    int m_i;
};
int F005264b0::Get() { return m_i; }
// 0x0056b7f0
class F0056b7f0 {
public:
    int Get();
    char m_pad[0x678];
    int m_i;
};
int F0056b7f0::Get() { return m_i; }
// 0x0056b820
class F0056b820 {
public:
    int Get();
    char m_pad[0x5c4];
    int m_i;
};
int F0056b820::Get() { return m_i; }
// 0x0056b8a0
class F0056b8a0 {
public:
    float Get();
    char m_pad[0x5c8];
    float m_f;
};
float F0056b8a0::Get() { return m_f; }
// 0x00405b00
class F00405b00 {
public:
    int Get();
};
int F00405b00::Get() { return 7; }
// 0x00405b50
class F00405b50 {
public:
    int Get();
};
int F00405b50::Get() { return 5; }
// 0x00419620
class F00419620 {
public:
    int Get();
};
int F00419620::Get() { return 1; }
// 0x00419640
class F00419640 {
public:
    int Get();
};
int F00419640::Get() { return 6; }
// 0x00433bc0
class F00433bc0 {
public:
    int Get();
};
int F00433bc0::Get() { return 8; }
// 0x00439510
class F00439510 {
public:
    int Get();
};
int F00439510::Get() { return 3; }
// 0x0047d630
class F0047d630 {
public:
    int Get();
};
int F0047d630::Get() { return 8254456; }
// 0x0049e83a
class F0049e83a {
public:
    int Get();
};
int F0049e83a::Get() { return 1; }
// 0x004b8907
class F004b8907 {
public:
    int Get();
};
int F004b8907::Get() { return 1; }
// 0x004d3b60
class F004d3b60 {
public:
    int Get();
};
int F004d3b60::Get() { return 2; }
// 0x004d97dc
class F004d97dc {
public:
    int Get();
};
int F004d97dc::Get() { return 1; }
// 0x004dc35a
class F004dc35a {
public:
    int Get();
};
int F004dc35a::Get() { return 1; }
// 0x004f17b0
class F004f17b0 {
public:
    int Get();
};
int F004f17b0::Get() { return 8247212; }
// 0x0051f0b0
class F0051f0b0 {
public:
    int Get();
};
int F0051f0b0::Get() { return 8253572; }
// 0x0051f130
class F0051f130 {
public:
    int Get();
};
int F0051f130::Get() { return 8255928; }
// 0x0051f160
class F0051f160 {
public:
    int Get();
};
int F0051f160::Get() { return 8253600; }
// 0x00520370
class F00520370 {
public:
    int Get();
};
int F00520370::Get() { return 1; }
// 0x00520543
class F00520543 {
public:
    int Get();
};
int F00520543::Get() { return 1; }
// 0x00520688
class F00520688 {
public:
    int Get();
};
int F00520688::Get() { return 1; }
// 0x00520839
class F00520839 {
public:
    int Get();
};
int F00520839::Get() { return 1; }
// 0x005209e5
class F005209e5 {
public:
    int Get();
};
int F005209e5::Get() { return 1; }
// 0x00520b25
class F00520b25 {
public:
    int Get();
};
int F00520b25::Get() { return 1; }
// 0x00520c6a
class F00520c6a {
public:
    int Get();
};
int F00520c6a::Get() { return 1; }
// 0x00520e3b
class F00520e3b {
public:
    int Get();
};
int F00520e3b::Get() { return 1; }
// 0x00520fa6
class F00520fa6 {
public:
    int Get();
};
int F00520fa6::Get() { return 1; }
// 0x0052100f
class F0052100f {
public:
    int Get();
};
int F0052100f::Get() { return 1; }
// 0x00521073
class F00521073 {
public:
    int Get();
};
int F00521073::Get() { return 1; }
// 0x00521242
class F00521242 {
public:
    int Get();
};
int F00521242::Get() { return 1; }
// 0x0052137e
class F0052137e {
public:
    int Get();
};
int F0052137e::Get() { return 1; }

// 0x004f6070
class F004f6070 {
public:
    unsigned char Get();
    char m_pad[0x1d];
    unsigned char m_uc;
};
unsigned char F004f6070::Get() { return m_uc; }

// 0x0050f450
class F0050f450 {
public:
    int Get();
    int m_i;
};
int F0050f450::Get() { return m_i + 0x8; }

// 0x00467360
class F00467360 {
public:
    int Get();
    char m_pad[0x14];
    int m_i;
};
int F00467360::Get() { return m_i + 0x38; }

// 0x0048f5e0
class F0048f5e0 {
public:
    unsigned char Get();
    char m_pad[0xb511];
    unsigned char m_uc;
};
unsigned char F0048f5e0::Get() { return m_uc; }

// 0x004ae530
class F004ae530 {
public:
    int Get();
    char m_pad[0x58];
    unsigned short m_us;
};
int F004ae530::Get() { return m_us; }

// 0x004d82a0
class F004d82a0 {
public:
    int Get();
    char m_pad[0x34];
    int m_i;
};
int F004d82a0::Get() { return m_i & 0x1; }

// 0x004dada0
class F004dada0 {
public:
    int Get();
    char m_pad[0x7c];
    unsigned short m_us;
};
int F004dada0::Get() { return m_us; }

// 0x004f3060
class F004f3060 {
public:
    int Get();
    char m_pad[0x5e];
    unsigned short m_us;
};
int F004f3060::Get() { return m_us; }

// 0x004f3070
class F004f3070 {
public:
    int Get();
    char m_pad[0x68];
    unsigned short m_us;
};
int F004f3070::Get() { return m_us; }

// 0x0050e4d0
class F0050e4d0 {
public:
    unsigned char Get();
    char m_pad[0xa8];
    unsigned char m_uc;
};
unsigned char F0050e4d0::Get() { return m_uc; }

// 0x0050f8f0
class F0050f8f0 {
public:
    unsigned char Get();
    char m_pad[0x344];
    unsigned char m_uc;
};
unsigned char F0050f8f0::Get() { return m_uc; }

// 0x0050f900
class F0050f900 {
public:
    unsigned char Get();
    char m_pad[0xd6];
    unsigned char m_uc;
};
unsigned char F0050f900::Get() { return m_uc; }

// 0x0050f940
class F0050f940 {
public:
    int Get();
    char m_pad[0x6c];
    int m_i;
};
int F0050f940::Get() { return m_i + 0x7c; }

// 0x0050f970
class F0050f970 {
public:
    unsigned char Get();
    char m_pad[0x565];
    unsigned char m_uc;
};
unsigned char F0050f970::Get() { return m_uc; }

// 0x0050f990
class F0050f990 {
public:
    unsigned char Get();
    char m_pad[0x566];
    unsigned char m_uc;
};
unsigned char F0050f990::Get() { return m_uc; }

// 0x0050f9b0
class F0050f9b0 {
public:
    unsigned char Get();
    char m_pad[0x567];
    unsigned char m_uc;
};
unsigned char F0050f9b0::Get() { return m_uc; }

// 0x0050f9d0
class F0050f9d0 {
public:
    unsigned char Get();
    char m_pad[0x568];
    unsigned char m_uc;
};
unsigned char F0050f9d0::Get() { return m_uc; }

// 0x0050fa00
class F0050fa00 {
public:
    unsigned char Get();
    char m_pad[0x5b9];
    unsigned char m_uc;
};
unsigned char F0050fa00::Get() { return m_uc; }

// 0x0050fa10
class F0050fa10 {
public:
    unsigned char Get();
    char m_pad[0x5bb];
    unsigned char m_uc;
};
unsigned char F0050fa10::Get() { return m_uc; }

// 0x0050fa20
class F0050fa20 {
public:
    unsigned char Get();
    char m_pad[0x5c0];
    unsigned char m_uc;
};
unsigned char F0050fa20::Get() { return m_uc; }

// 0x0050fa30
class F0050fa30 {
public:
    unsigned char Get();
    char m_pad[0x5c1];
    unsigned char m_uc;
};
unsigned char F0050fa30::Get() { return m_uc; }

// 0x0050fa40
class F0050fa40 {
public:
    unsigned char Get();
    char m_pad[0x5b0];
    unsigned char m_uc;
};
unsigned char F0050fa40::Get() { return m_uc; }

// 0x0050fa60
class F0050fa60 {
public:
    unsigned char Get();
    char m_pad[0x5b1];
    unsigned char m_uc;
};
unsigned char F0050fa60::Get() { return m_uc; }

// 0x0050fa80
class F0050fa80 {
public:
    unsigned char Get();
    char m_pad[0x5b2];
    unsigned char m_uc;
};
unsigned char F0050fa80::Get() { return m_uc; }

// 0x0050faa0
class F0050faa0 {
public:
    unsigned char Get();
    char m_pad[0x5b3];
    unsigned char m_uc;
};
unsigned char F0050faa0::Get() { return m_uc; }

// 0x0050fac0
class F0050fac0 {
public:
    unsigned char Get();
    char m_pad[0x5b4];
    unsigned char m_uc;
};
unsigned char F0050fac0::Get() { return m_uc; }

// 0x0050fae0
class F0050fae0 {
public:
    unsigned char Get();
    char m_pad[0x5b5];
    unsigned char m_uc;
};
unsigned char F0050fae0::Get() { return m_uc; }

// 0x0050fb00
class F0050fb00 {
public:
    unsigned char Get();
    char m_pad[0x5b6];
    unsigned char m_uc;
};
unsigned char F0050fb00::Get() { return m_uc; }

// 0x0050fc50
class F0050fc50 {
public:
    unsigned char Get();
    char m_pad[0xe8];
    unsigned char m_uc;
};
unsigned char F0050fc50::Get() { return m_uc; }

// 0x0054e830
class F0054e830 {
public:
    unsigned char Get();
    char m_pad[0x564];
    unsigned char m_uc;
};
unsigned char F0054e830::Get() { return m_uc; }

// 0x0055fe60
class F0055fe60 {
public:
    int Get();
    char m_pad[0x14];
    int m_i;
};
int F0055fe60::Get() { return m_i + 0x38; }

// 0x004adfc0
class F004adfc0 {
public:
    int Get();
    char m_pad[0xb2];
    unsigned short m_us;
};
int F004adfc0::Get() { return m_us; }

// 0x004dadc0
class F004dadc0 {
public:
    int Get();
    char m_pad[0xa2];
    unsigned short m_us;
};
int F004dadc0::Get() { return m_us; }
