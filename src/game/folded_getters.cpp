// 0x00431170
class F00431170 {
public:
    int Get();
    int m_i;
};
int F00431170::Get() { return m_i; }// 0x00459c70
class F00459c70 {
public:
    bool Get();
};
bool F00459c70::Get() { return false; }// 0x004ee8b0
class F004ee8b0 {
public:
    int Get();
    int m_i;
};
int F004ee8b0::Get() { return m_i; }// 0x0050f440
class F0050f440 {
public:
    F0050f440* Get();
};
F0050f440* F0050f440::Get() { return this; }// 0x00582b40
class F00582b40 {
public:
    void Set(int, int);
};
void F00582b40::Set(int, int) {}// 0x0058d230
class F0058d230 {
public:
    void Set(int, int);
};
void F0058d230::Set(int, int) {}// 0x006675ed
class F006675ed {
public:
    F006675ed* Get();
};
F006675ed* F006675ed::Get() { return this; }// 0x00671bb7
class F00671bb7 {
public:
    void Set(int, int, int);
};
void F00671bb7::Set(int, int, int) {}// 0x0040d3b0
class F0040d3b0 {
public:
    float Get();
    char m_pad[0x8];
    float m_f;
};
float F0040d3b0::Get() { return m_f; }// 0x004195d0
class F004195d0 {
public:
    int Get();
    char m_pad[0xc];
    int m_i;
};
int F004195d0::Get() { return m_i; }// 0x004396a0
class F004396a0 {
public:
    int Get();
    char m_pad[0x8];
    int m_i;
};
int F004396a0::Get() { return m_i; }// 0x0045e5c0
class F0045e5c0 {
public:
    char* Get();
    char m_ac[0x29]; // the object extends at least this far
};
char* F0045e5c0::Get() { return m_ac + 0x28; }// 0x00467350
class F00467350 {
public:
    int Get();
    char m_pad[0x14];
    int m_i;
};
int F00467350::Get() { return m_i; }// 0x004957e0
class F004957e0 {
public:
    char* Get();
    char m_ac[0x41]; // the object extends at least this far
};
char* F004957e0::Get() { return m_ac + 0x40; }// 0x0049c0b0
class F0049c0b0 {
public:
    int Get();
    char m_pad[0x78];
    int m_i;
};
int F0049c0b0::Get() { return m_i; }// 0x004adec0
class F004adec0 {
public:
    float Get();
    char m_pad[0x78];
    float m_f;
};
float F004adec0::Get() { return m_f; }// 0x004adf90
class F004adf90 {
public:
    int Get();
    char m_pad[0x68];
    int m_i;
};
int F004adf90::Get() { return m_i; }// 0x004ae050
class F004ae050 {
public:
    char* Get();
    char m_ac[0x69]; // the object extends at least this far
};
char* F004ae050::Get() { return m_ac + 0x68; }// 0x004ae070
class F004ae070 {
public:
    int Get();
    char m_pad[0x58];
    int m_i;
};
int F004ae070::Get() { return m_i; }// 0x004ae0c0
class F004ae0c0 {
public:
    int Get();
    char m_pad[0x64];
    int m_i;
};
int F004ae0c0::Get() { return m_i; }// 0x004ae520
class F004ae520 {
public:
    float Get();
    char m_pad[0x54];
    float m_f;
};
float F004ae520::Get() { return m_f; }// 0x004ae570
class F004ae570 {
public:
    int Get();
    char m_pad[0x48];
    int m_i;
};
int F004ae570::Get() { return m_i; }// 0x004c9560
class F004c9560 {
public:
    char* Get();
    char m_ac[0x11]; // the object extends at least this far
};
char* F004c9560::Get() { return m_ac + 0x10; }// 0x004d3ee0
class F004d3ee0 {
public:
    int Get();
    char m_pad[0x70];
    int m_i;
};
int F004d3ee0::Get() { return m_i; }// 0x004d3ef0
class F004d3ef0 {
public:
    float Get();
    char m_pad[0x58];
    float m_f;
};
float F004d3ef0::Get() { return m_f; }// 0x004d3f00
class F004d3f00 {
public:
    int Get();
    char m_pad[0x5c];
    int m_i;
};
int F004d3f00::Get() { return m_i; }// 0x004d3f10
class F004d3f10 {
public:
    char* Get();
    char m_ac[0x35]; // the object extends at least this far
};
char* F004d3f10::Get() { return m_ac + 0x34; }// 0x004d3f20
class F004d3f20 {
public:
    int Get();
    char m_pad[0x4c];
    int m_i;
};
int F004d3f20::Get() { return m_i; }// 0x004daec0
class F004daec0 {
public:
    int Get();
    char m_pad[0x6c];
    int m_i;
};
int F004daec0::Get() { return m_i; }// 0x004db0d0
class F004db0d0 {
public:
    int Get();
    char m_pad[0x74];
    int m_i;
};
int F004db0d0::Get() { return m_i; }// 0x004de060
class F004de060 {
public:
    char* Get();
    char m_ac[0x59]; // the object extends at least this far
};
char* F004de060::Get() { return m_ac + 0x58; }// 0x004f0fb0
class F004f0fb0 {
public:
    int Get();
    char m_pad[0x14];
    int m_i;
};
int F004f0fb0::Get() { return m_i; }// 0x004f1ac0
class F004f1ac0 {
public:
    int Get();
    char m_pad[0x8];
    int m_i;
};
int F004f1ac0::Get() { return m_i; }// 0x0050e030
class F0050e030 {
public:
    int Get();
    char m_pad[0x2c];
    int m_i;
};
int F0050e030::Get() { return m_i; }// 0x0050e590
class F0050e590 {
public:
    int Get();
    char m_pad[0x18];
    int m_i;
};
int F0050e590::Get() { return m_i; }// 0x0050f570
class F0050f570 {
public:
    float Get();
    char m_pad[0x34];
    float m_f;
};
float F0050f570::Get() { return m_f; }// 0x0050f580
class F0050f580 {
public:
    int Get();
    char m_pad[0x28];
    int m_i;
};
int F0050f580::Get() { return m_i; }// 0x0050f590
class F0050f590 {
public:
    float Get();
    char m_pad[0x2c];
    float m_f;
};
float F0050f590::Get() { return m_f; }// 0x0050f620
class F0050f620 {
public:
    char* Get();
    char m_ac[0x3d]; // the object extends at least this far
};
char* F0050f620::Get() { return m_ac + 0x3c; }// 0x0050f630
class F0050f630 {
public:
    int Get();
    char m_pad[0x20];
    int m_i;
};
int F0050f630::Get() { return m_i; }// 0x0050f910
class F0050f910 {
public:
    char* Get();
    char m_ac[0x5]; // the object extends at least this far
};
char* F0050f910::Get() { return m_ac + 0x4; }// 0x0050f920
class F0050f920 {
public:
    int Get();
    char m_pad[0x24];
    int m_i;
};
int F0050f920::Get() { return m_i; }// 0x0050f930
class F0050f930 {
public:
    char* Get();
    char m_ac[0x7d]; // the object extends at least this far
};
char* F0050f930::Get() { return m_ac + 0x7c; }// 0x0050fb90
class F0050fb90 {
public:
    int Get();
    char m_pad[0x10];
    int m_i;
};
int F0050fb90::Get() { return m_i; }// 0x0050fba0
class F0050fba0 {
public:
    int Get();
    char m_pad[0x4];
    int m_i;
};
int F0050fba0::Get() { return m_i; }// 0x0050fcc0
class F0050fcc0 {
public:
    char* Get();
    char m_ac[0x55]; // the object extends at least this far
};
char* F0050fcc0::Get() { return m_ac + 0x54; }// 0x0050fcd0
class F0050fcd0 {
public:
    char* Get();
    char m_ac[0x41]; // the object extends at least this far
};
char* F0050fcd0::Get() { return m_ac + 0x40; }// 0x00412840
class F00412840 {
public:
    int Get();
    char m_pad[0x9c];
    int m_i;
};
int F00412840::Get() { return m_i; }// 0x00475850
class F00475850 {
public:
    int Get();
    char m_pad[0x128];
    int m_i;
};
int F00475850::Get() { return m_i; }// 0x0048e350
class F0048e350 {
public:
    int Get();
    char m_pad[0xb540];
    int m_i;
};
int F0048e350::Get() { return m_i; }// 0x00494370
class F00494370 {
public:
    int Get();
    char m_pad[0x13c];
    int m_i;
};
int F00494370::Get() { return m_i; }// 0x0049f8c0
class F0049f8c0 {
public:
    int Get();
    char m_pad[0x80];
    int m_i;
};
int F0049f8c0::Get() { return m_i; }// 0x0049f8d0
class F0049f8d0 {
public:
    int Get();
    char m_pad[0xa4];
    int m_i;
};
int F0049f8d0::Get() { return m_i; }// 0x0049f8f0
class F0049f8f0 {
public:
    int Get();
    char m_pad[0xd8];
    int m_i;
};
int F0049f8f0::Get() { return m_i; }// 0x0049f910
class F0049f910 {
public:
    int Get();
    char m_pad[0xe4];
    int m_i;
};
int F0049f910::Get() { return m_i; }// 0x0049f920
class F0049f920 {
public:
    int Get();
    char m_pad[0xe0];
    int m_i;
};
int F0049f920::Get() { return m_i; }// 0x0049f960
class F0049f960 {
public:
    int Get();
    char m_pad[0x88];
    int m_i;
};
int F0049f960::Get() { return m_i; }// 0x004a9ec0
class F004a9ec0 {
public:
    int Get();
    char m_pad[0xdc];
    int m_i;
};
int F004a9ec0::Get() { return m_i; }// 0x004a9ed0
class F004a9ed0 {
public:
    int Get();
    char m_pad[0xe0];
    int m_i;
};
int F004a9ed0::Get() { return m_i; }// 0x004a9ee0
class F004a9ee0 {
public:
    int Get();
    char m_pad[0xe4];
    int m_i;
};
int F004a9ee0::Get() { return m_i; }// 0x004a9ef0
class F004a9ef0 {
public:
    int Get();
    char m_pad[0xe8];
    int m_i;
};
int F004a9ef0::Get() { return m_i; }// 0x004adf20
class F004adf20 {
public:
    float Get();
    char m_pad[0xac];
    float m_f;
};
float F004adf20::Get() { return m_f; }// 0x004adf70
class F004adf70 {
public:
    int Get();
    char m_pad[0xc0];
    int m_i;
};
int F004adf70::Get() { return m_i; }// 0x004ae060
class F004ae060 {
public:
    float Get();
    char m_pad[0xa8];
    float m_f;
};
float F004ae060::Get() { return m_f; }// 0x004ae0f0
class F004ae0f0 {
public:
    float Get();
    char m_pad[0xb4];
    float m_f;
};
float F004ae0f0::Get() { return m_f; }// 0x004d5ed0
class F004d5ed0 {
public:
    char* Get();
    char m_ac[0xc9]; // the object extends at least this far
};
char* F004d5ed0::Get() { return m_ac + 0xc8; }// 0x004dad70
class F004dad70 {
public:
    int Get();
    char m_pad[0xb0];
    int m_i;
};
int F004dad70::Get() { return m_i; }// 0x004dad90
class F004dad90 {
public:
    int Get();
    char m_pad[0xb8];
    int m_i;
};
int F004dad90::Get() { return m_i; }// 0x004dae60
class F004dae60 {
public:
    int Get();
    char m_pad[0xac];
    int m_i;
};
int F004dae60::Get() { return m_i; }// 0x004daea0
class F004daea0 {
public:
    char* Get();
    char m_ac[0xe1]; // the object extends at least this far
};
char* F004daea0::Get() { return m_ac + 0xe0; }// 0x004daeb0
class F004daeb0 {
public:
    int Get();
    char m_pad[0xdc];
    int m_i;
};
int F004daeb0::Get() { return m_i; }// 0x004e2850
class F004e2850 {
public:
    int Get();
    char m_pad[0x8c];
    int m_i;
};
int F004e2850::Get() { return m_i; }// 0x0050f560
class F0050f560 {
public:
    float Get();
    char m_pad[0x2ec];
    float m_f;
};
float F0050f560::Get() { return m_f; }// 0x0050f6c0
class F0050f6c0 {
public:
    int Get();
    char m_pad[0x234];
    int m_i;
};
int F0050f6c0::Get() { return m_i; }// 0x0050f740
class F0050f740 {
public:
    char* Get();
    char m_ac[0x2b5]; // the object extends at least this far
};
char* F0050f740::Get() { return m_ac + 0x2b4; }// 0x0050f750
class F0050f750 {
public:
    char* Get();
    char m_ac[0x2c1]; // the object extends at least this far
};
char* F0050f750::Get() { return m_ac + 0x2c0; }// 0x0050f760
class F0050f760 {
public:
    char* Get();
    char m_ac[0x2d9]; // the object extends at least this far
};
char* F0050f760::Get() { return m_ac + 0x2d8; }// 0x0050f770
class F0050f770 {
public:
    int Get();
    char m_pad[0x350];
    int m_i;
};
int F0050f770::Get() { return m_i; }// 0x0050f780
class F0050f780 {
public:
    int Get();
    char m_pad[0x354];
    int m_i;
};
int F0050f780::Get() { return m_i; }// 0x0050f790
class F0050f790 {
public:
    int Get();
    char m_pad[0x358];
    int m_i;
};
int F0050f790::Get() { return m_i; }// 0x0050f7a0
class F0050f7a0 {
public:
    int Get();
    char m_pad[0x35c];
    int m_i;
};
int F0050f7a0::Get() { return m_i; }// 0x0050f870
class F0050f870 {
public:
    char* Get();
    char m_ac[0x1c5]; // the object extends at least this far
};
char* F0050f870::Get() { return m_ac + 0x1c4; }// 0x0050f8d0
class F0050f8d0 {
public:
    int Get();
    char m_pad[0x108];
    int m_i;
};
int F0050f8d0::Get() { return m_i; }// 0x0050f8e0
class F0050f8e0 {
public:
    int Get();
    char m_pad[0x364];
    int m_i;
};
int F0050f8e0::Get() { return m_i; }// 0x0050f950
class F0050f950 {
public:
    int Get();
    char m_pad[0x560];
    int m_i;
};
int F0050f950::Get() { return m_i; }// 0x0050f9e0
class F0050f9e0 {
public:
    int Get();
    char m_pad[0x660];
    int m_i;
};
int F0050f9e0::Get() { return m_i; }// 0x0050f9f0
class F0050f9f0 {
public:
    int Get();
    char m_pad[0x670];
    int m_i;
};
int F0050f9f0::Get() { return m_i; }// 0x0050fb50
class F0050fb50 {
public:
    int Get();
    char m_pad[0x298];
    int m_i;
};
int F0050fb50::Get() { return m_i; }// 0x0050fc10
class F0050fc10 {
public:
    char* Get();
    char m_ac[0xb1]; // the object extends at least this far
};
char* F0050fc10::Get() { return m_ac + 0xb0; }// 0x0050fc20
class F0050fc20 {
public:
    char* Get();
    char m_ac[0xa1]; // the object extends at least this far
};
char* F0050fc20::Get() { return m_ac + 0xa0; }// 0x00521b50
class F00521b50 {
public:
    char* Get();
    char m_ac[0x95]; // the object extends at least this far
};
char* F00521b50::Get() { return m_ac + 0x94; }// 0x00521b60
class F00521b60 {
public:
    char* Get();
    char m_ac[0x81]; // the object extends at least this far
};
char* F00521b60::Get() { return m_ac + 0x80; }// 0x005264b0
class F005264b0 {
public:
    int Get();
    char m_pad[0x244];
    int m_i;
};
int F005264b0::Get() { return m_i; }// 0x0056b7f0
class F0056b7f0 {
public:
    int Get();
    char m_pad[0x678];
    int m_i;
};
int F0056b7f0::Get() { return m_i; }// 0x0056b820
class F0056b820 {
public:
    int Get();
    char m_pad[0x5c4];
    int m_i;
};
int F0056b820::Get() { return m_i; }// 0x0056b8a0
class F0056b8a0 {
public:
    float Get();
    char m_pad[0x5c8];
    float m_f;
};
float F0056b8a0::Get() { return m_f; }// 0x00405b00
class F00405b00 {
public:
    int Get();
};
int F00405b00::Get() { return 7; }// 0x00405b50
class F00405b50 {
public:
    int Get();
};
int F00405b50::Get() { return 5; }// 0x00419620
class F00419620 {
public:
    int Get();
};
int F00419620::Get() { return 1; }// 0x00419640
class F00419640 {
public:
    int Get();
};
int F00419640::Get() { return 6; }// 0x00433bc0
class F00433bc0 {
public:
    int Get();
};
int F00433bc0::Get() { return 8; }// 0x00439510
class F00439510 {
public:
    int Get();
};
int F00439510::Get() { return 3; }// 0x0047d630
class F0047d630 {
public:
    int Get();
};
int F0047d630::Get() { return 8254456; }// 0x0049e83a
class F0049e83a {
public:
    int Get();
};
int F0049e83a::Get() { return 1; }// 0x004b8907
class F004b8907 {
public:
    int Get();
};
int F004b8907::Get() { return 1; }// 0x004d3b60
class F004d3b60 {
public:
    int Get();
};
int F004d3b60::Get() { return 2; }// 0x004d97dc
class F004d97dc {
public:
    int Get();
};
int F004d97dc::Get() { return 1; }// 0x004dc35a
class F004dc35a {
public:
    int Get();
};
int F004dc35a::Get() { return 1; }// 0x004f17b0
class F004f17b0 {
public:
    int Get();
};
int F004f17b0::Get() { return 8247212; }// 0x0051f0b0
class F0051f0b0 {
public:
    int Get();
};
int F0051f0b0::Get() { return 8253572; }// 0x0051f130
class F0051f130 {
public:
    int Get();
};
int F0051f130::Get() { return 8255928; }// 0x0051f160
class F0051f160 {
public:
    int Get();
};
int F0051f160::Get() { return 8253600; }// 0x00520370
class F00520370 {
public:
    int Get();
};
int F00520370::Get() { return 1; }// 0x00520543
class F00520543 {
public:
    int Get();
};
int F00520543::Get() { return 1; }// 0x00520688
class F00520688 {
public:
    int Get();
};
int F00520688::Get() { return 1; }// 0x00520839
class F00520839 {
public:
    int Get();
};
int F00520839::Get() { return 1; }// 0x005209e5
class F005209e5 {
public:
    int Get();
};
int F005209e5::Get() { return 1; }// 0x00520b25
class F00520b25 {
public:
    int Get();
};
int F00520b25::Get() { return 1; }// 0x00520c6a
class F00520c6a {
public:
    int Get();
};
int F00520c6a::Get() { return 1; }// 0x00520e3b
class F00520e3b {
public:
    int Get();
};
int F00520e3b::Get() { return 1; }// 0x00520fa6
class F00520fa6 {
public:
    int Get();
};
int F00520fa6::Get() { return 1; }// 0x0052100f
class F0052100f {
public:
    int Get();
};
int F0052100f::Get() { return 1; }// 0x00521073
class F00521073 {
public:
    int Get();
};
int F00521073::Get() { return 1; }// 0x00521242
class F00521242 {
public:
    int Get();
};
int F00521242::Get() { return 1; }// 0x0052137e
class F0052137e {
public:
    int Get();
};
int F0052137e::Get() { return 1; }// 0x004f6070
class F004f6070 {
public:
    unsigned char Get();
    char m_pad[0x1d];
    unsigned char m_uc;
};
unsigned char F004f6070::Get() { return m_uc; }// 0x0050f450
class F0050f450 {
public:
    int Get();
    int m_i;
};
int F0050f450::Get() { return m_i + 0x8; }// 0x00467360
class F00467360 {
public:
    int Get();
    char m_pad[0x14];
    int m_i;
};
int F00467360::Get() { return m_i + 0x38; }// 0x0048f5e0
class F0048f5e0 {
public:
    unsigned char Get();
    char m_pad[0xb511];
    unsigned char m_uc;
};
unsigned char F0048f5e0::Get() { return m_uc; }// 0x004ae530
class F004ae530 {
public:
    int Get();
    char m_pad[0x58];
    unsigned short m_us;
};
int F004ae530::Get() { return m_us; }// 0x004d82a0
class F004d82a0 {
public:
    int Get();
    char m_pad[0x34];
    int m_i;
};
int F004d82a0::Get() { return m_i & 0x1; }// 0x004dada0
class F004dada0 {
public:
    int Get();
    char m_pad[0x7c];
    unsigned short m_us;
};
int F004dada0::Get() { return m_us; }// 0x004f3060
class F004f3060 {
public:
    int Get();
    char m_pad[0x5e];
    unsigned short m_us;
};
int F004f3060::Get() { return m_us; }// 0x004f3070
class F004f3070 {
public:
    int Get();
    char m_pad[0x68];
    unsigned short m_us;
};
int F004f3070::Get() { return m_us; }// 0x0050e4d0
class F0050e4d0 {
public:
    unsigned char Get();
    char m_pad[0xa8];
    unsigned char m_uc;
};
unsigned char F0050e4d0::Get() { return m_uc; }// 0x0050f8f0
class F0050f8f0 {
public:
    unsigned char Get();
    char m_pad[0x344];
    unsigned char m_uc;
};
unsigned char F0050f8f0::Get() { return m_uc; }// 0x0050f900
class F0050f900 {
public:
    unsigned char Get();
    char m_pad[0xd6];
    unsigned char m_uc;
};
unsigned char F0050f900::Get() { return m_uc; }// 0x0050f940
class F0050f940 {
public:
    int Get();
    char m_pad[0x6c];
    int m_i;
};
int F0050f940::Get() { return m_i + 0x7c; }// 0x0050f970
class F0050f970 {
public:
    unsigned char Get();
    char m_pad[0x565];
    unsigned char m_uc;
};
unsigned char F0050f970::Get() { return m_uc; }// 0x0050f990
class F0050f990 {
public:
    unsigned char Get();
    char m_pad[0x566];
    unsigned char m_uc;
};
unsigned char F0050f990::Get() { return m_uc; }// 0x0050f9b0
class F0050f9b0 {
public:
    unsigned char Get();
    char m_pad[0x567];
    unsigned char m_uc;
};
unsigned char F0050f9b0::Get() { return m_uc; }// 0x0050f9d0
class F0050f9d0 {
public:
    unsigned char Get();
    char m_pad[0x568];
    unsigned char m_uc;
};
unsigned char F0050f9d0::Get() { return m_uc; }// 0x0050fa00
class F0050fa00 {
public:
    unsigned char Get();
    char m_pad[0x5b9];
    unsigned char m_uc;
};
unsigned char F0050fa00::Get() { return m_uc; }// 0x0050fa10
class F0050fa10 {
public:
    unsigned char Get();
    char m_pad[0x5bb];
    unsigned char m_uc;
};
unsigned char F0050fa10::Get() { return m_uc; }// 0x0050fa20
class F0050fa20 {
public:
    unsigned char Get();
    char m_pad[0x5c0];
    unsigned char m_uc;
};
unsigned char F0050fa20::Get() { return m_uc; }// 0x0050fa30
class F0050fa30 {
public:
    unsigned char Get();
    char m_pad[0x5c1];
    unsigned char m_uc;
};
unsigned char F0050fa30::Get() { return m_uc; }// 0x0050fa40
class F0050fa40 {
public:
    unsigned char Get();
    char m_pad[0x5b0];
    unsigned char m_uc;
};
unsigned char F0050fa40::Get() { return m_uc; }// 0x0050fa60
class F0050fa60 {
public:
    unsigned char Get();
    char m_pad[0x5b1];
    unsigned char m_uc;
};
unsigned char F0050fa60::Get() { return m_uc; }// 0x0050fa80
class F0050fa80 {
public:
    unsigned char Get();
    char m_pad[0x5b2];
    unsigned char m_uc;
};
unsigned char F0050fa80::Get() { return m_uc; }// 0x0050faa0
class F0050faa0 {
public:
    unsigned char Get();
    char m_pad[0x5b3];
    unsigned char m_uc;
};
unsigned char F0050faa0::Get() { return m_uc; }// 0x0050fac0
class F0050fac0 {
public:
    unsigned char Get();
    char m_pad[0x5b4];
    unsigned char m_uc;
};
unsigned char F0050fac0::Get() { return m_uc; }// 0x0050fae0
class F0050fae0 {
public:
    unsigned char Get();
    char m_pad[0x5b5];
    unsigned char m_uc;
};
unsigned char F0050fae0::Get() { return m_uc; }// 0x0050fb00
class F0050fb00 {
public:
    unsigned char Get();
    char m_pad[0x5b6];
    unsigned char m_uc;
};
unsigned char F0050fb00::Get() { return m_uc; }// 0x0050fc50
class F0050fc50 {
public:
    unsigned char Get();
    char m_pad[0xe8];
    unsigned char m_uc;
};
unsigned char F0050fc50::Get() { return m_uc; }// 0x0054e830
class F0054e830 {
public:
    unsigned char Get();
    char m_pad[0x564];
    unsigned char m_uc;
};
unsigned char F0054e830::Get() { return m_uc; }// 0x0055fe60
class F0055fe60 {
public:
    int Get();
    char m_pad[0x14];
    int m_i;
};
int F0055fe60::Get() { return m_i + 0x38; }// 0x004adfc0
class F004adfc0 {
public:
    int Get();
    char m_pad[0xb2];
    unsigned short m_us;
};
int F004adfc0::Get() { return m_us; }// 0x004dadc0
class F004dadc0 {
public:
    int Get();
    char m_pad[0xa2];
    unsigned short m_us;
};
int F004dadc0::Get() { return m_us; }// 0x00445760
class F00445760 {
public:
    void Set();
    char m_pad[0x4a];
    unsigned char m_uc;
};
void F00445760::Set() { m_uc = 0x1; }// 0x00445770
class F00445770 {
public:
    void Set();
    char m_pad[0x4a];
    unsigned char m_uc;
};
void F00445770::Set() { m_uc = 0x0; }// 0x004dafc0
class F004dafc0 {
public:
    int Get();
    char m_pad[0x70];
    short m_s;
};
int F004dafc0::Get() { return m_s; }// 0x004f1110
class F004f1110 {
public:
    int Get(int, int);
};
int F004f1110::Get(int, int) { return 0; }// 0x004f3080
class F004f3080 {
public:
    int Get();
    char m_pad[0x5c];
    signed char m_sc;
};
int F004f3080::Get() { return m_sc; }// 0x00532fe0
class F00532fe0 {
public:
    void Set();
    char m_pad[0x30];
    unsigned char m_uc;
};
void F00532fe0::Set() { m_uc = 0x1; }// 0x0055a870
class F0055a870 {
public:
    int Get(int);
};
int F0055a870::Get(int) { return 0; }// 0x00561630
class F00561630 {
public:
    void Mask();
    char m_pad[0x10];
    unsigned int m_ui;
};
void F00561630::Mask() { m_ui &= 0xffffffef; }// 0x00561650
class F00561650 {
public:
    void Mask();
    char m_pad[0x10];
    unsigned int m_ui;
};
void F00561650::Mask() { m_ui &= 0xffffffdf; }// 0x00654530
class F00654530 {
public:
    int Get(int, int, int, int);
};
int F00654530::Get(int, int, int, int) { return 0; }// 0x00657c50
class F00657c50 {
public:
    void Set();
    char m_pad[0x4];
    unsigned char m_uc;
};
void F00657c50::Set() { m_uc = 0x1; }// 0x0040b080
class F0040b080 {
public:
    void Set();
    int m_i;
};
void F0040b080::Set() { m_i = 0x0; }// 0x00446160
class F00446160 {
public:
    void Set();
    int m_i;
};
void F00446160::Set() { m_i = 0x746bd4; }// 0x004e2cc0
class F004e2cc0 {
public:
    void Set();
    int m_i;
};
void F004e2cc0::Set() { m_i = 0x74a11c; }// 0x004ee910
class F004ee910 {
public:
    void Set();
    int m_i;
};
void F004ee910::Set() { m_i = 0x74a2d8; }// 0x0048eb60
class F0048eb60 {
public:
    void Set();
    char m_pad[0xb50e];
    unsigned char m_uc;
};
void F0048eb60::Set() { m_uc = 0x0; }// 0x004adfd0
class F004adfd0 {
public:
    int Get();
    char m_pad[0xa8];
    signed char m_sc;
};
int F004adfd0::Get() { return m_sc; }// 0x0056b5c0
class F0056b5c0 {
public:
    void Set();
    char m_pad[0x5ba];
    unsigned char m_uc;
};
void F0056b5c0::Set() { m_uc = 0x0; }// 0x006321c0
class F006321c0 {
public:
    void Set();
    char m_pad[0x20];
    int m_i;
};
void F006321c0::Set() { m_i = 0x0; }// 0x004ee8c0
class F004ee8c0 {
public:
    void Set(int iValue);
    int m_i;
};
void F004ee8c0::Set(int iValue) { m_i = iValue; }// 0x004f53a0
class F004f53a0 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x21];
    unsigned char m_uc;
};
void F004f53a0::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x004f53d0
class F004f53d0 {
public:
    void Set(int iValue);
    char m_pad[0x24];
    int m_i;
};
void F004f53d0::Set(int iValue) { m_i = iValue; }// 0x004f53e0
class F004f53e0 {
public:
    void Set(int iValue);
    char m_pad[0x28];
    int m_i;
};
void F004f53e0::Set(int iValue) { m_i = iValue; }// 0x004f53f0
class F004f53f0 {
public:
    void Set(int iValue);
    char m_pad[0x2c];
    int m_i;
};
void F004f53f0::Set(int iValue) { m_i = iValue; }// 0x004f5400
class F004f5400 {
public:
    void Set(int iValue);
    char m_pad[0x38];
    int m_i;
};
void F004f5400::Set(int iValue) { m_i = iValue; }// 0x004f5410
class F004f5410 {
public:
    void Set(int iValue);
    char m_pad[0x30];
    int m_i;
};
void F004f5410::Set(int iValue) { m_i = iValue; }// 0x0050f640
class F0050f640 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x10];
    unsigned char m_uc;
};
void F0050f640::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050f650
class F0050f650 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x11];
    unsigned char m_uc;
};
void F0050f650::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050f8b0
class F0050f8b0 {
public:
    void Set(int iValue);
    char m_pad[0x2c];
    int m_i;
};
void F0050f8b0::Set(int iValue) { m_i = iValue; }// 0x00547200
class F00547200 {
public:
    F00547200* Set(void* pValue);
    void* m_p;
};
F00547200* F00547200::Set(void* pValue) { m_p = pValue; return this; }// 0x00424be0
class F00424be0 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x88];
    unsigned char m_uc;
};
void F00424be0::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0048dcb0
class F0048dcb0 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0xb4dc];
    unsigned char m_uc;
};
void F0048dcb0::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0049f900
class F0049f900 {
public:
    void Set(int iValue);
    char m_pad[0xd8];
    int m_i;
};
void F0049f900::Set(int iValue) { m_i = iValue; }// 0x004adf80
class F004adf80 {
public:
    void Set(int iValue);
    char m_pad[0xc0];
    int m_i;
};
void F004adf80::Set(int iValue) { m_i = iValue; }// 0x004adfe0
class F004adfe0 {
public:
    void Set(int iValue);
    char m_pad[0xb4];
    int m_i;
};
void F004adfe0::Set(int iValue) { m_i = iValue; }// 0x004dae00
class F004dae00 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0xa8];
    unsigned char m_uc;
};
void F004dae00::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x004dae20
class F004dae20 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0xa9];
    unsigned char m_uc;
};
void F004dae20::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050e3e0
class F0050e3e0 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x298];
    unsigned char m_uc;
};
void F0050e3e0::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050e3f0
class F0050e3f0 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x299];
    unsigned char m_uc;
};
void F0050e3f0::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050e400
class F0050e400 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x29a];
    unsigned char m_uc;
};
void F0050e400::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050f7e0
class F0050f7e0 {
public:
    void Set(int iValue);
    char m_pad[0x350];
    int m_i;
};
void F0050f7e0::Set(int iValue) { m_i = iValue; }// 0x0050f7f0
class F0050f7f0 {
public:
    void Set(int iValue);
    char m_pad[0x354];
    int m_i;
};
void F0050f7f0::Set(int iValue) { m_i = iValue; }// 0x0050f800
class F0050f800 {
public:
    void Set(int iValue);
    char m_pad[0x358];
    int m_i;
};
void F0050f800::Set(int iValue) { m_i = iValue; }// 0x0050f810
class F0050f810 {
public:
    void Set(int iValue);
    char m_pad[0x35c];
    int m_i;
};
void F0050f810::Set(int iValue) { m_i = iValue; }// 0x0050f960
class F0050f960 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x565];
    unsigned char m_uc;
};
void F0050f960::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050f980
class F0050f980 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x566];
    unsigned char m_uc;
};
void F0050f980::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050f9a0
class F0050f9a0 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x567];
    unsigned char m_uc;
};
void F0050f9a0::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050f9c0
class F0050f9c0 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x568];
    unsigned char m_uc;
};
void F0050f9c0::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050fa50
class F0050fa50 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x5b0];
    unsigned char m_uc;
};
void F0050fa50::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050fa70
class F0050fa70 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x5b1];
    unsigned char m_uc;
};
void F0050fa70::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050fa90
class F0050fa90 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x5b2];
    unsigned char m_uc;
};
void F0050fa90::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050fab0
class F0050fab0 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x5b3];
    unsigned char m_uc;
};
void F0050fab0::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050fad0
class F0050fad0 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x5b4];
    unsigned char m_uc;
};
void F0050fad0::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050faf0
class F0050faf0 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x5b5];
    unsigned char m_uc;
};
void F0050faf0::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050fb10
class F0050fb10 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x5b6];
    unsigned char m_uc;
};
void F0050fb10::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0050fb60
class F0050fb60 {
public:
    void Set(int iValue);
    char m_pad[0x298];
    int m_i;
};
void F0050fb60::Set(int iValue) { m_i = iValue; }// 0x0050fc60
class F0050fc60 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0xe9];
    unsigned char m_uc;
};
void F0050fc60::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x00526490
class F00526490 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x229];
    unsigned char m_uc;
};
void F00526490::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x005299e0
class F005299e0 {
public:
    void Set(int iValue);
    char m_pad[0x370];
    int m_i;
};
void F005299e0::Set(int iValue) { m_i = iValue; }// 0x0052e2d0
class F0052e2d0 {
public:
    void Set(int iValue);
    char m_pad[0x39c];
    int m_i;
};
void F0052e2d0::Set(int iValue) { m_i = iValue; }// 0x0054e840
class F0054e840 {
public:
    void Set(unsigned char ucValue);
    char m_pad[0x564];
    unsigned char m_uc;
};
void F0054e840::Set(unsigned char ucValue) { m_uc = ucValue; }// 0x0056b810
class F0056b810 {
public:
    void Set(int iValue);
    char m_pad[0x5c4];
    int m_i;
};
void F0056b810::Set(int iValue) { m_i = iValue; }// 0x00576250
class F00576250 {
public:
    void Set(int iValue);
    char m_pad[0xac];
    int m_i;
};
void F00576250::Set(int iValue) { m_i = iValue; }// 0x00576260
class F00576260 {
public:
    void Set(int iValue);
    char m_pad[0xb0];
    int m_i;
};
void F00576260::Set(int iValue) { m_i = iValue; }// 0x006521a0
class F006521a0 {
public:
    void Set(int iValue);
    char m_pad[0x260];
    int m_i;
};
void F006521a0::Set(int iValue) { m_i = iValue; }// 0x006521b0
class F006521b0 {
public:
    void Set(int iValue);
    char m_pad[0x250];
    int m_i;
};
void F006521b0::Set(int iValue) { m_i = iValue; }// 0x006521c0
class F006521c0 {
public:
    void Set(int iValue);
    char m_pad[0x24c];
    int m_i;
};
void F006521c0::Set(int iValue) { m_i = iValue; }// 0x00405b40
extern "C" void FUN_006e9f80();
class F00405b40 {
public:
    void Forward();
};
void F00405b40::Forward() { FUN_006e9f80(); }// 0x00494360
extern "C" void FUN_004756c0();
class F00494360 {
public:
    void Forward();
};
void F00494360::Forward() { FUN_004756c0(); }// 0x005679b0
extern "C" void FUN_0052b9d0();
class F005679b0 {
public:
    void Forward();
};
void F005679b0::Forward() { FUN_0052b9d0(); }// 0x005e8850
extern "C" void FUN_005e8860();
class F005e8850 {
public:
    void Forward();
};
void F005e8850::Forward() { FUN_005e8860(); }// 0x00638db0
extern "C" void FUN_00638dc0();
class F00638db0 {
public:
    void Forward();
};
void F00638db0::Forward() { FUN_00638dc0(); }// 0x0063b1b0
extern "C" void FUN_0063b1c0();
class F0063b1b0 {
public:
    void Forward();
};
void F0063b1b0::Forward() { FUN_0063b1c0(); }// 0x0063e4b0
extern "C" void FUN_0063e4c0();
class F0063e4b0 {
public:
    void Forward();
};
void F0063e4b0::Forward() { FUN_0063e4c0(); }// 0x00640680
extern "C" void FUN_00640690();
class F00640680 {
public:
    void Forward();
};
void F00640680::Forward() { FUN_00640690(); }// 0x006424d0
extern "C" void FUN_006424e0();
class F006424d0 {
public:
    void Forward();
};
void F006424d0::Forward() { FUN_006424e0(); }// 0x00643020
extern "C" void FUN_00643030();
class F00643020 {
public:
    void Forward();
};
void F00643020::Forward() { FUN_00643030(); }// 0x00645900
extern "C" void FUN_00645910();
class F00645900 {
public:
    void Forward();
};
void F00645900::Forward() { FUN_00645910(); }// 0x00648490
extern "C" void FUN_006484a0();
class F00648490 {
public:
    void Forward();
};
void F00648490::Forward() { FUN_006484a0(); }// 0x006484d0
extern "C" void FUN_006484e0();
class F006484d0 {
public:
    void Forward();
};
void F006484d0::Forward() { FUN_006484e0(); }// 0x00648510
extern "C" void FUN_00648520();
class F00648510 {
public:
    void Forward();
};
void F00648510::Forward() { FUN_00648520(); }// 0x0064a810
extern "C" void FUN_0064a820();
class F0064a810 {
public:
    void Forward();
};
void F0064a810::Forward() { FUN_0064a820(); }// 0x0064bb70
extern "C" void FUN_0064bb80();
class F0064bb70 {
public:
    void Forward();
};
void F0064bb70::Forward() { FUN_0064bb80(); }// 0x0067142c
extern "C" void FUN_006713a7();
class F0067142c {
public:
    void Forward();
};
void F0067142c::Forward() { FUN_006713a7(); }// 0x00671844
extern "C" void FUN_00671416();
class F00671844 {
public:
    void Forward();
};
void F00671844::Forward() { FUN_00671416(); }// 0x0067666a
extern "C" void FUN_00671ba4();
class F0067666a {
public:
    void Forward();
};
void F0067666a::Forward() { FUN_00671ba4(); }// 0x0067669f
extern "C" void FUN_00671eb1();
class F0067669f {
public:
    void Forward();
};
void F0067669f::Forward() { FUN_00671eb1(); }// 0x00676f15
extern "C" void FUN_00676708();
class F00676f15 {
public:
    void Forward();
};
void F00676f15::Forward() { FUN_00676708(); }// 0x00677362
extern "C" void FUN_0067ebf5();
class F00677362 {
public:
    void Forward();
};
void F00677362::Forward() { FUN_0067ebf5(); }// 0x00563990
extern "C" void FUN_0056f1d0();
class I00563990 {
public:
    void Forward();
};  // resolved via symbols.json
class F00563990 {
public:
    void Forward();
    char m_pad[0x24];
    I00563990* m_p;
};
void F00563990::Forward() { m_p->Forward(); }// 0x00563cd0
extern "C" void FUN_0056ebd0();
class I00563cd0 {
public:
    void Forward();
};  // resolved via symbols.json
class F00563cd0 {
public:
    void Forward();
    char m_pad[0x24];
    I00563cd0* m_p;
};
void F00563cd0::Forward() { m_p->Forward(); }// 0x00563ce0
extern "C" void FUN_0056f730();
class I00563ce0 {
public:
    void Forward();
};  // resolved via symbols.json
class F00563ce0 {
public:
    void Forward();
    char m_pad[0x24];
    I00563ce0* m_p;
};
void F00563ce0::Forward() { m_p->Forward(); }// 0x00563cf0
extern "C" void FUN_00570ea0();
class I00563cf0 {
public:
    void Forward();
};  // resolved via symbols.json
class F00563cf0 {
public:
    void Forward();
    char m_pad[0x24];
    I00563cf0* m_p;
};
void F00563cf0::Forward() { m_p->Forward(); }// 0x00660980
extern "C" void FUN_006534a0();
class I00660980 {
public:
    void Forward();
};  // resolved via symbols.json
class F00660980 {
public:
    void Forward();
    char m_pad[0xc];
    I00660980* m_p;
};
void F00660980::Forward() { m_p->Forward(); }// 0x00660990
extern "C" void FUN_006534a0();
class I00660990 {
public:
    void Forward();
};  // resolved via symbols.json
class F00660990 {
public:
    void Forward();
    char m_pad[0x8];
    I00660990* m_p;
};
void F00660990::Forward() { m_p->Forward(); }// 0x004b5dc0
extern "C" void FUN_004ee8b0();
class I004b5dc0 {
public:
    void Forward();
};  // resolved via symbols.json
class F004b5dc0 {
public:
    void Forward();
    char m_pad[0x4e0];
    I004b5dc0* m_p;
};
void F004b5dc0::Forward() { m_p->Forward(); }// 0x004ba940
extern "C" void FUN_004ee8b0();
class I004ba940 {
public:
    void Forward();
};  // resolved via symbols.json
class F004ba940 {
public:
    void Forward();
    char m_pad[0xb264];
    I004ba940* m_p;
};
void F004ba940::Forward() { m_p->Forward(); }// 0x005617d0
class F005617d0 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7();
    void Forward();
};
void F005617d0::Forward() { S7(); }// 0x004db000
class F004db000 {
public:
    int Get();
    char m_pad[0x72];
    unsigned char m_uc;
};
int F004db000::Get() { return m_uc; }// 0x0050f610
class F0050f610 {
public:
    int Get();
    char m_pad[0x4];
    unsigned char m_uc;
};
int F0050f610::Get() { return m_uc; }// 0x004daed0
class I004daed0 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18();
};
class F004daed0 {
public:
    void Forward();
    char m_pad[0x6c];
    I004daed0* m_p;
};
void F004daed0::Forward() { m_p->S18(); }// 0x004daee0
class I004daee0 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14();
};
class F004daee0 {
public:
    void Forward();
    char m_pad[0x6c];
    I004daee0* m_p;
};
void F004daee0::Forward() { m_p->S14(); }// 0x004daef0
class I004daef0 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
};
class F004daef0 {
public:
    void Forward();
    char m_pad[0x6c];
    I004daef0* m_p;
};
void F004daef0::Forward() { m_p->S19(); }// 0x004daf00
class I004daf00 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24();
};
class F004daf00 {
public:
    void Forward();
    char m_pad[0x6c];
    I004daf00* m_p;
};
void F004daf00::Forward() { m_p->S24(); }// 0x004daf10
class I004daf10 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21();
};
class F004daf10 {
public:
    void Forward();
    char m_pad[0x6c];
    I004daf10* m_p;
};
void F004daf10::Forward() { m_p->S21(); }// 0x004daf20
class I004daf20 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25();
};
class F004daf20 {
public:
    void Forward();
    char m_pad[0x6c];
    I004daf20* m_p;
};
void F004daf20::Forward() { m_p->S25(); }// 0x004daf30
class I004daf30 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22();
};
class F004daf30 {
public:
    void Forward();
    char m_pad[0x6c];
    I004daf30* m_p;
};
void F004daf30::Forward() { m_p->S22(); }// 0x004daf40
class I004daf40 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26();
};
class F004daf40 {
public:
    void Forward();
    char m_pad[0x6c];
    I004daf40* m_p;
};
void F004daf40::Forward() { m_p->S26(); }// 0x004daf50
class I004daf50 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23();
};
class F004daf50 {
public:
    void Forward();
    char m_pad[0x6c];
    I004daf50* m_p;
};
void F004daf50::Forward() { m_p->S23(); }// 0x004daf60
class I004daf60 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29();
};
class F004daf60 {
public:
    void Forward();
    char m_pad[0x6c];
    I004daf60* m_p;
};
void F004daf60::Forward() { m_p->S29(); }// 0x004db060
class I004db060 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28();
};
class F004db060 {
public:
    void Forward();
    char m_pad[0x6c];
    I004db060* m_p;
};
void F004db060::Forward() { m_p->S28(); }// 0x004db070
class I004db070 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27();
};
class F004db070 {
public:
    void Forward();
    char m_pad[0x6c];
    I004db070* m_p;
};
void F004db070::Forward() { m_p->S27(); }// 0x004dadf0
class F004dadf0 {
public:
    int Get();
    char m_pad[0xa8];
    unsigned char m_uc;
};
int F004dadf0::Get() { return m_uc; }// 0x004dae10
class F004dae10 {
public:
    int Get();
    char m_pad[0xa9];
    unsigned char m_uc;
};
int F004dae10::Get() { return m_uc; }// 0x004dae50
class F004dae50 {
public:
    int Get();
    char m_pad[0xaa];
    unsigned char m_uc;
};
int F004dae50::Get() { return m_uc; }// 0x0050f700
class F0050f700 {
public:
    int Get();
    char m_pad[0x228];
    unsigned char m_uc;
};
int F0050f700::Get() { return m_uc; }// 0x0049f930
class I0049f930 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47(); virtual void S48(); virtual void S49(); virtual void S50(); virtual void S51(); virtual void S52(); virtual void S53(); virtual void S54(); virtual void S55(); virtual void S56(); virtual void S57(); virtual void S58(); virtual void S59(); virtual void S60(); virtual void S61(); virtual void S62(); virtual void S63(); virtual void S64(); virtual void S65(); virtual void S66(); virtual void S67(); virtual void S68(); virtual void S69(); virtual void S70(); virtual void S71(); virtual void S72(); virtual void S73(); virtual void S74(); virtual void S75(); virtual void S76(); virtual void S77(); virtual void S78(); virtual void S79(); virtual void S80(); virtual void S81(); virtual void S82(); virtual void S83(); virtual void S84(); virtual void S85(); virtual void S86(); virtual void S87(); virtual void S88(); virtual void S89(); virtual void S90();
};
class F0049f930 {
public:
    void Forward();
    char m_pad[0x6c];
    I0049f930* m_p;
};
void F0049f930::Forward() { m_p->S90(); }// 0x0049f940
class I0049f940 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47(); virtual void S48(); virtual void S49(); virtual void S50(); virtual void S51(); virtual void S52(); virtual void S53(); virtual void S54(); virtual void S55(); virtual void S56(); virtual void S57(); virtual void S58(); virtual void S59(); virtual void S60(); virtual void S61(); virtual void S62(); virtual void S63(); virtual void S64(); virtual void S65(); virtual void S66(); virtual void S67(); virtual void S68(); virtual void S69(); virtual void S70(); virtual void S71(); virtual void S72(); virtual void S73(); virtual void S74(); virtual void S75(); virtual void S76(); virtual void S77(); virtual void S78(); virtual void S79(); virtual void S80(); virtual void S81(); virtual void S82(); virtual void S83(); virtual void S84(); virtual void S85(); virtual void S86(); virtual void S87(); virtual void S88(); virtual void S89(); virtual void S90(); virtual void S91();
};
class F0049f940 {
public:
    void Forward();
    char m_pad[0x6c];
    I0049f940* m_p;
};
void F0049f940::Forward() { m_p->S91(); }// 0x0049f950
class I0049f950 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47(); virtual void S48(); virtual void S49(); virtual void S50(); virtual void S51(); virtual void S52(); virtual void S53(); virtual void S54(); virtual void S55(); virtual void S56(); virtual void S57(); virtual void S58(); virtual void S59(); virtual void S60(); virtual void S61(); virtual void S62(); virtual void S63(); virtual void S64(); virtual void S65(); virtual void S66(); virtual void S67(); virtual void S68(); virtual void S69(); virtual void S70(); virtual void S71(); virtual void S72(); virtual void S73(); virtual void S74(); virtual void S75(); virtual void S76(); virtual void S77(); virtual void S78(); virtual void S79(); virtual void S80(); virtual void S81(); virtual void S82(); virtual void S83(); virtual void S84(); virtual void S85(); virtual void S86(); virtual void S87(); virtual void S88(); virtual void S89(); virtual void S90(); virtual void S91(); virtual void S92();
};
class F0049f950 {
public:
    void Forward();
    char m_pad[0x6c];
    I0049f950* m_p;
};
void F0049f950::Forward() { m_p->S92(); }// 0x004adef0
class I004adef0 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39();
};
class F004adef0 {
public:
    void Forward();
    char m_pad[0x6c];
    I004adef0* m_p;
};
void F004adef0::Forward() { m_p->S39(); }// 0x004adf00
class I004adf00 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47(); virtual void S48(); virtual void S49(); virtual void S50(); virtual void S51(); virtual void S52(); virtual void S53(); virtual void S54(); virtual void S55(); virtual void S56(); virtual void S57(); virtual void S58(); virtual void S59(); virtual void S60(); virtual void S61(); virtual void S62(); virtual void S63(); virtual void S64(); virtual void S65(); virtual void S66(); virtual void S67(); virtual void S68(); virtual void S69(); virtual void S70(); virtual void S71(); virtual void S72(); virtual void S73(); virtual void S74(); virtual void S75(); virtual void S76(); virtual void S77(); virtual void S78(); virtual void S79(); virtual void S80(); virtual void S81(); virtual void S82(); virtual void S83(); virtual void S84(); virtual void S85(); virtual void S86(); virtual void S87(); virtual void S88(); virtual void S89(); virtual void S90(); virtual void S91(); virtual void S92(); virtual void S93();
};
class F004adf00 {
public:
    void Forward();
    char m_pad[0x6c];
    I004adf00* m_p;
};
void F004adf00::Forward() { m_p->S93(); }// 0x004daf90
class I004daf90 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42();
};
class F004daf90 {
public:
    void Forward();
    char m_pad[0x6c];
    I004daf90* m_p;
};
void F004daf90::Forward() { m_p->S42(); }// 0x004dafa0
class I004dafa0 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43();
};
class F004dafa0 {
public:
    void Forward();
    char m_pad[0x6c];
    I004dafa0* m_p;
};
void F004dafa0::Forward() { m_p->S43(); }// 0x004dafb0
class I004dafb0 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44();
};
class F004dafb0 {
public:
    void Forward();
    char m_pad[0x6c];
    I004dafb0* m_p;
};
void F004dafb0::Forward() { m_p->S44(); }// 0x004db080
class I004db080 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47();
};
class F004db080 {
public:
    void Forward();
    char m_pad[0x6c];
    I004db080* m_p;
};
void F004db080::Forward() { m_p->S47(); }// 0x004db090
class I004db090 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47(); virtual void S48();
};
class F004db090 {
public:
    void Forward();
    char m_pad[0x6c];
    I004db090* m_p;
};
void F004db090::Forward() { m_p->S48(); }// 0x004db0a0
class I004db0a0 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47(); virtual void S48(); virtual void S49(); virtual void S50(); virtual void S51(); virtual void S52(); virtual void S53(); virtual void S54(); virtual void S55(); virtual void S56(); virtual void S57(); virtual void S58(); virtual void S59(); virtual void S60(); virtual void S61(); virtual void S62(); virtual void S63(); virtual void S64(); virtual void S65(); virtual void S66(); virtual void S67(); virtual void S68(); virtual void S69(); virtual void S70(); virtual void S71(); virtual void S72(); virtual void S73(); virtual void S74(); virtual void S75(); virtual void S76(); virtual void S77(); virtual void S78(); virtual void S79(); virtual void S80(); virtual void S81(); virtual void S82(); virtual void S83(); virtual void S84(); virtual void S85();
};
class F004db0a0 {
public:
    void Forward();
    char m_pad[0x6c];
    I004db0a0* m_p;
};
void F004db0a0::Forward() { m_p->S85(); }// 0x004db0b0
class I004db0b0 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47(); virtual void S48(); virtual void S49(); virtual void S50(); virtual void S51(); virtual void S52(); virtual void S53(); virtual void S54();
};
class F004db0b0 {
public:
    void Forward();
    char m_pad[0x6c];
    I004db0b0* m_p;
};
void F004db0b0::Forward() { m_p->S54(); }// 0x004db0c0
class I004db0c0 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47(); virtual void S48(); virtual void S49(); virtual void S50(); virtual void S51(); virtual void S52(); virtual void S53(); virtual void S54(); virtual void S55();
};
class F004db0c0 {
public:
    void Forward();
    char m_pad[0x6c];
    I004db0c0* m_p;
};
void F004db0c0::Forward() { m_p->S55(); }// 0x004db0e0
class I004db0e0 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47(); virtual void S48(); virtual void S49(); virtual void S50(); virtual void S51(); virtual void S52(); virtual void S53(); virtual void S54(); virtual void S55(); virtual void S56(); virtual void S57(); virtual void S58(); virtual void S59(); virtual void S60(); virtual void S61(); virtual void S62(); virtual void S63(); virtual void S64(); virtual void S65(); virtual void S66(); virtual void S67(); virtual void S68(); virtual void S69(); virtual void S70(); virtual void S71(); virtual void S72(); virtual void S73(); virtual void S74(); virtual void S75(); virtual void S76(); virtual void S77(); virtual void S78(); virtual void S79(); virtual void S80(); virtual void S81(); virtual void S82(); virtual void S83(); virtual void S84(); virtual void S85(); virtual void S86(); virtual void S87(); virtual void S88(); virtual void S89();
};
class F004db0e0 {
public:
    void Forward();
    char m_pad[0x6c];
    I004db0e0* m_p;
};
void F004db0e0::Forward() { m_p->S89(); }// 0x004ec7f0
class I004ec7f0 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47(); virtual void S48(); virtual void S49(); virtual void S50(); virtual void S51(); virtual void S52(); virtual void S53(); virtual void S54();
};
class F004ec7f0 {
public:
    void Forward();
    char m_pad[0x28];
    I004ec7f0* m_p;
};
void F004ec7f0::Forward() { m_p->S54(); }// 0x00445a60
class F00445a60 {
public:
    int Get();
    char m_pad[0x14];
    unsigned char m_us;
};
int F00445a60::Get() { return (m_us >> 0x3) & 0x1; }// 0x00474d00
extern char g_szEmptyString[];
class F00474d00 {
public:
    const char* Get();
    char m_pad[0x30];
    const char* m_pc;
};
const char* F00474d00::Get() { if (m_pc) return m_pc; return g_szEmptyString; }// 0x00474d10
extern char g_szEmptyString[];
class F00474d10 {
public:
    const char* Get();
    char m_pad[0x34];
    const char* m_pc;
};
const char* F00474d10::Get() { if (m_pc) return m_pc; return g_szEmptyString; }// 0x0049fe60
extern char g_szEmptyString[];
class F0049fe60 {
public:
    const char* Get();
    char m_pad[0x38];
    const char* m_pc;
};
const char* F0049fe60::Get() { if (m_pc) return m_pc; return g_szEmptyString; }// 0x004a1330
extern char g_szEmptyString[];
class F004a1330 {
public:
    const char* Get();
    char m_pad[0x48];
    const char* m_pc;
};
const char* F004a1330::Get() { if (m_pc) return m_pc; return g_szEmptyString; }// 0x004a41a0
extern char g_szEmptyString[];
class F004a41a0 {
public:
    const char* Get();
    char m_pad[0x6c];
    const char* m_pc;
};
const char* F004a41a0::Get() { if (m_pc) return m_pc; return g_szEmptyString; }// 0x004aaf30
extern char g_szEmptyString[];
class F004aaf30 {
public:
    const char* Get();
    char m_pad[0x28];
    const char* m_pc;
};
const char* F004aaf30::Get() { if (m_pc) return m_pc; return g_szEmptyString; }// 0x004b3120
extern char g_szEmptyString[];
class F004b3120 {
public:
    const char* Get();
    char m_pad[0x10];
    const char* m_pc;
};
const char* F004b3120::Get() { if (m_pc) return m_pc; return g_szEmptyString; }// 0x004d36a0
extern char g_szEmptyString[];
class F004d36a0 {
public:
    const char* Get();
    char m_pad[0x54];
    const char* m_pc;
};
const char* F004d36a0::Get() { if (m_pc) return m_pc; return g_szEmptyString; }// 0x004da5d0
extern char g_szEmptyString[];
class F004da5d0 {
public:
    const char* Get();
    char m_pad[0x70];
    const char* m_pc;
};
const char* F004da5d0::Get() { if (m_pc) return m_pc; return g_szEmptyString; }// 0x004f2880
extern char g_szEmptyString[];
class F004f2880 {
public:
    const char* Get();
    char m_pad[0x44];
    const char* m_pc;
};
const char* F004f2880::Get() { if (m_pc) return m_pc; return g_szEmptyString; }// 0x004f2890
extern char g_szEmptyString[];
class F004f2890 {
public:
    const char* Get();
    char m_pad[0x50];
    const char* m_pc;
};
const char* F004f2890::Get() { if (m_pc) return m_pc; return g_szEmptyString; }// 0x004f28a0
extern char g_szEmptyString[];
class F004f28a0 {
public:
    const char* Get();
    char m_pad[0x4c];
    const char* m_pc;
};
const char* F004f28a0::Get() { if (m_pc) return m_pc; return g_szEmptyString; }// 0x0050f5a0
class F0050f5a0 {
public:
    int Get();
    char m_pad[0x8];
    unsigned short m_us;
};
int F0050f5a0::Get() { return (m_us >> 0xa) & 0x1; }// 0x0050f5b0
class F0050f5b0 {
public:
    int Get();
    char m_pad[0x8];
    unsigned short m_us;
};
int F0050f5b0::Get() { return (m_us >> 0x9) & 0x1; }// 0x0050f5c0
class F0050f5c0 {
public:
    int Get();
    char m_pad[0x8];
    unsigned short m_us;
};
int F0050f5c0::Get() { return (m_us >> 0xc) & 0x1; }// 0x0050f5d0
class F0050f5d0 {
public:
    int Get();
    char m_pad[0x8];
    unsigned short m_us;
};
int F0050f5d0::Get() { return (m_us >> 0xd) & 0x1; }// 0x0050f5e0
class F0050f5e0 {
public:
    int Get();
    char m_pad[0x8];
    unsigned short m_us;
};
int F0050f5e0::Get() { return (m_us >> 0xb) & 0x1; }// 0x0050e100
extern "C" char g_szAt007de6cc[];
class F0050e100 {
public:
    const char* Get();
    char m_pad[0x74];
    const char* m_pc;
};
const char* F0050e100::Get() { if (m_pc) return m_pc; return g_szAt007de6cc; }// 0x00405a20
class I00405a20 {
public:
    void Ctor();
};  // resolved via symbols.json
class F00405a20 {
public:
    void Init();
};
void F00405a20::Init() { ((I00405a20*)0x007c6100)->Ctor(); }// 0x004167d0
class I004167d0 {
public:
    void Ctor();
};  // resolved via symbols.json
class F004167d0 {
public:
    void Init();
};
void F004167d0::Init() { ((I004167d0*)0x007c6ab8)->Ctor(); }// 0x00461340
class I00461340 {
public:
    void Ctor();
};  // resolved via symbols.json
class F00461340 {
public:
    void Init();
};
void F00461340::Init() { ((I00461340*)0x007c81a8)->Ctor(); }// 0x0049a670
class I0049a670 {
public:
    void Ctor();
};  // resolved via symbols.json
class F0049a670 {
public:
    void Init();
};
void F0049a670::Init() { ((I0049a670*)0x007ca098)->Ctor(); }// 0x004b93e0
class I004b93e0 {
public:
    void Ctor();
};  // resolved via symbols.json
class F004b93e0 {
public:
    void Init();
};
void F004b93e0::Init() { ((I004b93e0*)0x007ca900)->Ctor(); }// 0x004b96e0
class I004b96e0 {
public:
    void Ctor();
};  // resolved via symbols.json
class F004b96e0 {
public:
    void Init();
};
void F004b96e0::Init() { ((I004b96e0*)0x007ca868)->Ctor(); }// 0x004ef870
class I004ef870 {
public:
    void Ctor();
};  // resolved via symbols.json
class F004ef870 {
public:
    void Init();
};
void F004ef870::Init() { ((I004ef870*)0x007ce2d0)->Ctor(); }// 0x0053a1f0
class I0053a1f0 {
public:
    void Ctor();
};  // resolved via symbols.json
class F0053a1f0 {
public:
    void Init();
};
void F0053a1f0::Init() { ((I0053a1f0*)0x007cfb20)->Ctor(); }// 0x0053ad20
class I0053ad20 {
public:
    void Ctor();
};  // resolved via symbols.json
class F0053ad20 {
public:
    void Init();
};
void F0053ad20::Init() { ((I0053ad20*)0x007cfbf0)->Ctor(); }// 0x00563230
class I00563230 {
public:
    void Ctor();
};  // resolved via symbols.json
class F00563230 {
public:
    void Init();
};
void F00563230::Init() { ((I00563230*)0x007d12e8)->Ctor(); }// 0x005df7d0
class I005df7d0 {
public:
    void Ctor();
};  // resolved via symbols.json
class F005df7d0 {
public:
    void Init();
};
void F005df7d0::Init() { ((I005df7d0*)0x007d4398)->Ctor(); }// 0x005df800
class I005df800 {
public:
    void Ctor();
};  // resolved via symbols.json
class F005df800 {
public:
    void Init();
};
void F005df800::Init() { ((I005df800*)0x007d4328)->Ctor(); }// 0x00609870
class I00609870 {
public:
    void Ctor();
};  // resolved via symbols.json
class F00609870 {
public:
    void Init();
};
void F00609870::Init() { ((I00609870*)0x007d5838)->Ctor(); }// 0x0045a530
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d007474e0;
extern "C" const float g_f00746470;
extern "C" float g_f007c7edc;
void init0045a530() { g_f007c7edc = (float)(g_f00746470 / (2.0f * (float)cos(g_d007474e0))); }// 0x0045a550
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d007474e8;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e6c;
void init0045a550() { g_f007c7e6c = (float)(g_f00746470 / (2.0f * (float)cos(g_d007474e8))); }// 0x0045a570
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d007474f0;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e7c;
void init0045a570() { g_f007c7e7c = (float)(g_f00746470 / (2.0f * (float)cos(g_d007474f0))); }// 0x0045a590
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d007474f8;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e98;
void init0045a590() { g_f007c7e98 = (float)(g_f00746470 / (2.0f * (float)cos(g_d007474f8))); }// 0x0045a5b0
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747500;
extern "C" const float g_f00746470;
extern "C" float g_f007c7eac;
void init0045a5b0() { g_f007c7eac = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747500))); }// 0x0045a5d0
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747508;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e80;
void init0045a5d0() { g_f007c7e80 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747508))); }// 0x0045a5f0
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747510;
extern "C" const float g_f00746470;
extern "C" float g_f007c7ea0;
void init0045a5f0() { g_f007c7ea0 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747510))); }// 0x0045a610
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747518;
extern "C" const float g_f00746470;
extern "C" float g_f007c7eb4;
void init0045a610() { g_f007c7eb4 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747518))); }// 0x0045a630
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747520;
extern "C" const float g_f00746470;
extern "C" float g_f007c7ebc;
void init0045a630() { g_f007c7ebc = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747520))); }// 0x0045a650
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747528;
extern "C" const float g_f00746470;
extern "C" float g_f007c7ec8;
void init0045a650() { g_f007c7ec8 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747528))); }// 0x0045a670
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747530;
extern "C" const float g_f00746470;
extern "C" float g_f007c7eb0;
void init0045a670() { g_f007c7eb0 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747530))); }// 0x0045a690
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747538;
extern "C" const float g_f00746470;
extern "C" float g_f007c7eb8;
void init0045a690() { g_f007c7eb8 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747538))); }// 0x0045a6b0
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747540;
extern "C" const float g_f00746470;
extern "C" float g_f007c7ec4;
void init0045a6b0() { g_f007c7ec4 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747540))); }// 0x0045a6d0
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747548;
extern "C" const float g_f00746470;
extern "C" float g_f007c7ecc;
void init0045a6d0() { g_f007c7ecc = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747548))); }// 0x0045a6f0
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747550;
extern "C" const float g_f00746470;
extern "C" float g_f007c7ed8;
void init0045a6f0() { g_f007c7ed8 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747550))); }// 0x0045a710
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747558;
extern "C" const float g_f00746470;
extern "C" float g_f007c7ec0;
void init0045a710() { g_f007c7ec0 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747558))); }// 0x0045a730
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747560;
extern "C" const float g_f00746470;
extern "C" float g_f007c7ed4;
void init0045a730() { g_f007c7ed4 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747560))); }// 0x0045a750
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747568;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e64;
void init0045a750() { g_f007c7e64 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747568))); }// 0x0045a770
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747570;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e74;
void init0045a770() { g_f007c7e74 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747570))); }// 0x0045a790
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747578;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e9c;
void init0045a790() { g_f007c7e9c = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747578))); }// 0x0045a7b0
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747580;
extern "C" const float g_f00746470;
extern "C" float g_f007c7ea4;
void init0045a7b0() { g_f007c7ea4 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747580))); }// 0x0045a7d0
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747588;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e70;
void init0045a7d0() { g_f007c7e70 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747588))); }// 0x0045a7f0
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747590;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e8c;
void init0045a7f0() { g_f007c7e8c = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747590))); }// 0x0045a810
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d00747598;
extern "C" const float g_f00746470;
extern "C" float g_f007c7ea8;
void init0045a810() { g_f007c7ea8 = (float)(g_f00746470 / (2.0f * (float)cos(g_d00747598))); }// 0x0045a830
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d007475a0;
extern "C" const float g_f00746470;
extern "C" float g_f007c7ed0;
void init0045a830() { g_f007c7ed0 = (float)(g_f00746470 / (2.0f * (float)cos(g_d007475a0))); }// 0x0045a850
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d007475a8;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e68;
void init0045a850() { g_f007c7e68 = (float)(g_f00746470 / (2.0f * (float)cos(g_d007475a8))); }// 0x0045a870
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d007475b0;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e78;
void init0045a870() { g_f007c7e78 = (float)(g_f00746470 / (2.0f * (float)cos(g_d007475b0))); }// 0x0045a890
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d007475b8;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e94;
void init0045a890() { g_f007c7e94 = (float)(g_f00746470 / (2.0f * (float)cos(g_d007475b8))); }// 0x0045a8b0
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d007475c0;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e88;
void init0045a8b0() { g_f007c7e88 = (float)(g_f00746470 / (2.0f * (float)cos(g_d007475c0))); }// 0x0045a8d0
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d007475c8;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e90;
void init0045a8d0() { g_f007c7e90 = (float)(g_f00746470 / (2.0f * (float)cos(g_d007475c8))); }// 0x0045a8f0
#include <math.h>
#pragma intrinsic(cos)
extern "C" const double g_d007475d0;
extern "C" const float g_f00746470;
extern "C" float g_f007c7e84;
void init0045a8f0() { g_f007c7e84 = (float)(g_f00746470 / (2.0f * (float)cos(g_d007475d0))); }// 0x00411b00
class F00411b00 {
public:
    F00411b00* Assign(F00411b00* pFrom);
    int m_i;
};
F00411b00* F00411b00::Assign(F00411b00* pFrom) { m_i = pFrom->m_i; return this; }// 0x00415140
class F00415140 {
public:
    int Take();
    unsigned char m_b;
    char m_pad1[0x3];
    int m_i;
};
int F00415140::Take() { int v = m_i; m_b = 0; return v; }// 0x0047e710
class F0047e710 {
public:
    int CopyAndReturn();
    char m_pad0[0x8];
    int m_a;
    char m_padc[0x4];
    int m_b;
};
int F0047e710::CopyAndReturn() { m_b = m_a; return m_a; }// 0x0040d3a0
extern "C" char g_tbl00746600[];
class I0040d3a0 {
public:
    void BaseCtor();
};  // resolved via symbols.json
class F0040d3a0 {
public:
    void Ctor();
    void* m_vt;
};
void F0040d3a0::Ctor() { m_vt = g_tbl00746600; ((I0040d3a0*)this)->BaseCtor(); }// 0x00429b80
extern "C" char g_tbl007468d0[];
class I00429b80 {
public:
    void BaseCtor();
};  // resolved via symbols.json
class F00429b80 {
public:
    void Ctor();
    void* m_vt;
};
void F00429b80::Ctor() { m_vt = g_tbl007468d0; ((I00429b80*)this)->BaseCtor(); }// 0x0042dbc0
extern "C" char g_tbl0074697c[];
class I0042dbc0 {
public:
    void BaseCtor();
};  // resolved via symbols.json
class F0042dbc0 {
public:
    void Ctor();
    void* m_vt;
};
void F0042dbc0::Ctor() { m_vt = g_tbl0074697c; ((I0042dbc0*)this)->BaseCtor(); }// 0x00439500
extern "C" char g_tbl00746a5c[];
class I00439500 {
public:
    void BaseCtor();
};  // resolved via symbols.json
class F00439500 {
public:
    void Ctor();
    void* m_vt;
};
void F00439500::Ctor() { m_vt = g_tbl00746a5c; ((I00439500*)this)->BaseCtor(); }// 0x00439850
extern "C" char g_tbl00746ad4[];
class I00439850 {
public:
    void BaseCtor();
};  // resolved via symbols.json
class F00439850 {
public:
    void Ctor();
    void* m_vt;
};
void F00439850::Ctor() { m_vt = g_tbl00746ad4; ((I00439850*)this)->BaseCtor(); }// 0x00475640
extern "C" char g_tbl0074766c[];
class I00475640 {
public:
    void BaseCtor();
};  // resolved via symbols.json
class F00475640 {
public:
    void Ctor();
    void* m_vt;
};
void F00475640::Ctor() { m_vt = g_tbl0074766c; ((I00475640*)this)->BaseCtor(); }// 0x004762d0
extern "C" char g_tbl0074768c[];
class I004762d0 {
public:
    void BaseCtor();
};  // resolved via symbols.json
class F004762d0 {
public:
    void Ctor();
    void* m_vt;
};
void F004762d0::Ctor() { m_vt = g_tbl0074768c; ((I004762d0*)this)->BaseCtor(); }// 0x004a4450
extern "C" char g_tbl007488fc[];
class I004a4450 {
public:
    void BaseCtor();
};  // resolved via symbols.json
class F004a4450 {
public:
    void Ctor();
    void* m_vt;
};
void F004a4450::Ctor() { m_vt = g_tbl007488fc; ((I004a4450*)this)->BaseCtor(); }// 0x004ad9f0
extern "C" char g_tbl007497f0[];
class I004ad9f0 {
public:
    void BaseCtor();
};  // resolved via symbols.json
class F004ad9f0 {
public:
    void Ctor();
    void* m_vt;
};
void F004ad9f0::Ctor() { m_vt = g_tbl007497f0; ((I004ad9f0*)this)->BaseCtor(); }// 0x004f17e0
extern "C" char g_tbl0074a6cc[];
class I004f17e0 {
public:
    void BaseCtor();
};  // resolved via symbols.json
class F004f17e0 {
public:
    void Ctor();
    void* m_vt;
};
void F004f17e0::Ctor() { m_vt = g_tbl0074a6cc; ((I004f17e0*)this)->BaseCtor(); }// 0x005114a0
extern "C" char g_tbl0074a9ec[];
class I005114a0 {
public:
    void BaseCtor();
};  // resolved via symbols.json
class F005114a0 {
public:
    void Ctor();
    void* m_vt;
};
void F005114a0::Ctor() { m_vt = g_tbl0074a9ec; ((I005114a0*)this)->BaseCtor(); }// 0x004ee8a0
class F004ee8a0 {
public:
    F004ee8a0* Clear();
    int m_i;
};
F004ee8a0* F004ee8a0::Clear() { m_i = 0; return this; }// 0x004d4270
struct C004d4270 {
    char m_pad[0x8];
    int m_i;
};
class F004d4270 {
public:
    int Get(C004d4270* pSource);
};
int F004d4270::Get(C004d4270* pSource) { return pSource->m_i; }// 0x00561a10
class I00561a10 {
public:
    char m_pad[0x40];
    int m_i;
};
class F00561a10 {
public:
    void Set(int iValue);
    char m_pad[0x14];
    I00561a10* m_p;
};
void F00561a10::Set(int iValue) { m_p->m_i = iValue; }// 0x005d55e0
extern "C" unsigned short g_g007d2a1a;
extern "C" unsigned short g_g007d3da8;
void copyglob005d55e0() { g_g007d3da8 = g_g007d2a1a; }// 0x005d55f0
extern "C" unsigned short g_g007d29c8;
extern "C" unsigned short g_g007d3d52;
void copyglob005d55f0() { g_g007d3d52 = g_g007d29c8; }// 0x005d5600
extern "C" unsigned short g_g007d29ca;
extern "C" unsigned short g_g007d3e08;
void copyglob005d5600() { g_g007d3e08 = g_g007d29ca; }// 0x005d5610
extern "C" unsigned short g_g007d29e4;
extern "C" unsigned short g_g007d3d1c;
void copyglob005d5610() { g_g007d3d1c = g_g007d29e4; }// 0x005d5620
extern "C" unsigned short g_g007d29da;
extern "C" unsigned short g_g007d3cec;
void copyglob005d5620() { g_g007d3cec = g_g007d29da; }// 0x005d5630
extern "C" unsigned short g_g007d29f6;
extern "C" unsigned short g_g007d3d2a;
void copyglob005d5630() { g_g007d3d2a = g_g007d29f6; }// 0x005d5640
extern "C" unsigned short g_g007d2a48;
extern "C" unsigned short g_g007d3cf0;
void copyglob005d5640() { g_g007d3cf0 = g_g007d2a48; }// 0x005d58d0
extern "C" unsigned short g_g007d2aea;
extern "C" unsigned short g_g007d3df8;
void copyglob005d58d0() { g_g007d3df8 = g_g007d2aea; }// 0x005d58e0
extern "C" unsigned short g_g007d2a74;
extern "C" unsigned short g_g007d3de8;
void copyglob005d58e0() { g_g007d3de8 = g_g007d2a74; }// 0x005d58f0
extern "C" unsigned short g_g007d2a4a;
extern "C" unsigned short g_g007d3d16;
void copyglob005d58f0() { g_g007d3d16 = g_g007d2a4a; }// 0x005d5900
extern "C" unsigned short g_g007d2a4c;
extern "C" unsigned short g_g007d3dea;
void copyglob005d5900() { g_g007d3dea = g_g007d2a4c; }// 0x00458030
class C00458030 {
public:
    char m_pad0[0x4];
    int m_a;
    char m_pad8[0xc];
    int m_b;
};
C00458030* __stdcall Make00458030(int iA, int iB) {
    C00458030* p = new C00458030;
    p->m_a = iA; p->m_b = iB; return p; }// 0x0058c000
class C0058c000 {
public:
    char m_pad0[0x4];
    int m_a;
    char m_pad8[0x18];
    int m_b;
};
C0058c000* __stdcall Make0058c000(int iA, int iB) {
    C0058c000* p = new C0058c000;
    p->m_a = iA; p->m_b = iB; return p; }// 0x0058d890
class C0058d890 {
public:
    char m_pad0[0x4];
    int m_a;
    char m_pad8[0x10];
    int m_b;
};
C0058d890* __stdcall Make0058d890(int iA, int iB) {
    C0058d890* p = new C0058d890;
    p->m_a = iA; p->m_b = iB; return p; }// 0x0045c8e0
class F0045c8e0 {
public:
    void Destroy();
    char m_pad[0x4];
    void* m_p;
};
void F0045c8e0::Destroy() { delete m_p; }// 0x004f1ba0
class F004f1ba0 {
public:
    static void __stdcall DelP(void** ppValue);
};
void __stdcall F004f1ba0::DelP(void** ppValue) { delete *ppValue; }// 0x004167f0
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor00416810();
extern "C" int g_g007c6cb0;
void init004167f0() { g_g007c6cb0 = 0; _atexit(dtor00416810); }// 0x00416830
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor00416850();
extern "C" int g_g007c6c58;
void init00416830() { g_g007c6c58 = 0; _atexit(dtor00416850); }// 0x00420d60
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor00420d80();
extern "C" int g_g007c6f58;
void init00420d60() { g_g007c6f58 = 0; _atexit(dtor00420d80); }// 0x00475fa0
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor00475fc0();
extern "C" int g_g007c8b00;
void init00475fa0() { g_g007c8b00 = 0; _atexit(dtor00475fc0); }// 0x0048de80
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor0048dea0();
extern "C" int g_g007c9bb8;
void init0048de80() { g_g007c9bb8 = 0; _atexit(dtor0048dea0); }// 0x00577d70
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor00577d90();
extern "C" int g_g007d1bac;
void init00577d70() { g_g007d1bac = 0; _atexit(dtor00577d90); }// 0x005fa930
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor005fa950();
extern "C" int g_g007d4f48;
void init005fa930() { g_g007d4f48 = 0; _atexit(dtor005fa950); }// 0x006095d0
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor006095f0();
extern "C" int g_g007d5854;
void init006095d0() { g_g007d5854 = 0; _atexit(dtor006095f0); }// 0x00609620
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor00609640();
extern "C" int g_g007d57d0;
void init00609620() { g_g007d57d0 = 0; _atexit(dtor00609640); }// 0x00609670
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor00609690();
extern "C" int g_g007d58f4;
void init00609670() { g_g007d58f4 = 0; _atexit(dtor00609690); }// 0x006096c0
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor006096e0();
extern "C" int g_g007d580c;
void init006096c0() { g_g007d580c = 0; _atexit(dtor006096e0); }// 0x00609710
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor00609730();
extern "C" int g_g007d57f8;
void init00609710() { g_g007d57f8 = 0; _atexit(dtor00609730); }// 0x00609760
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor00609780();
extern "C" int g_g007d5860;
void init00609760() { g_g007d5860 = 0; _atexit(dtor00609780); }// 0x006097b0
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor006097d0();
extern "C" int g_g007d5800;
void init006097b0() { g_g007d5800 = 0; _atexit(dtor006097d0); }// 0x00609800
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor00609820();
extern "C" int g_g007d57a0;
void init00609800() { g_g007d57a0 = 0; _atexit(dtor00609820); }// 0x00405a00
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor00405a20();
class I00405a00 {
public:
    void Ctor();
};  // resolved via symbols.json
void init00405a00() { ((I00405a00*)0x007c6100)->Ctor(); _atexit(dtor00405a20); }// 0x004167b0
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor004167d0();
class I004167b0 {
public:
    void Ctor();
};  // resolved via symbols.json
void init004167b0() { ((I004167b0*)0x007c6ab8)->Ctor(); _atexit(dtor004167d0); }// 0x004ef850
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor004ef870();
class I004ef850 {
public:
    void Ctor();
};  // resolved via symbols.json
void init004ef850() { ((I004ef850*)0x007ce2d0)->Ctor(); _atexit(dtor004ef870); }// 0x0051f200
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor0051f220();
class I0051f200 {
public:
    void Ctor();
};  // resolved via symbols.json
void init0051f200() { ((I0051f200*)0x007cf5b8)->Ctor(); _atexit(dtor0051f220); }// 0x0053a1d0
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor0053a1f0();
class I0053a1d0 {
public:
    void Ctor();
};  // resolved via symbols.json
void init0053a1d0() { ((I0053a1d0*)0x007cfb20)->Ctor(); _atexit(dtor0053a1f0); }// 0x0053ad00
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor0053ad20();
class I0053ad00 {
public:
    void Ctor();
};  // resolved via symbols.json
void init0053ad00() { ((I0053ad00*)0x007cfbf0)->Ctor(); _atexit(dtor0053ad20); }// 0x00563210
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor00563230();
class I00563210 {
public:
    void Ctor();
};  // resolved via symbols.json
void init00563210() { ((I00563210*)0x007d12e8)->Ctor(); _atexit(dtor00563230); }// 0x0058e000
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor0058e020();
class I0058e000 {
public:
    void Ctor();
};  // resolved via symbols.json
void init0058e000() { ((I0058e000*)0x007d2050)->Ctor(); _atexit(dtor0058e020); }// 0x005c9c60
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor005c9c80();
class I005c9c60 {
public:
    void Ctor();
};  // resolved via symbols.json
void init005c9c60() { ((I005c9c60*)0x007d3b30)->Ctor(); _atexit(dtor005c9c80); }// 0x005df7b0
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor005df7d0();
class I005df7b0 {
public:
    void Ctor();
};  // resolved via symbols.json
void init005df7b0() { ((I005df7b0*)0x007d4398)->Ctor(); _atexit(dtor005df7d0); }// 0x005df7e0
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor005df800();
class I005df7e0 {
public:
    void Ctor();
};  // resolved via symbols.json
void init005df7e0() { ((I005df7e0*)0x007d4328)->Ctor(); _atexit(dtor005df800); }// 0x005df810
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor005df830();
class I005df810 {
public:
    void Ctor();
};  // resolved via symbols.json
void init005df810() { ((I005df810*)0x007d4428)->Ctor(); _atexit(dtor005df830); }// 0x005df850
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor005df870();
class I005df850 {
public:
    void Ctor();
};  // resolved via symbols.json
void init005df850() { ((I005df850*)0x007d42a8)->Ctor(); _atexit(dtor005df870); }// 0x005df890
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor005df8b0();
class I005df890 {
public:
    void Ctor();
};  // resolved via symbols.json
void init005df890() { ((I005df890*)0x007d4378)->Ctor(); _atexit(dtor005df8b0); }// 0x00609850
extern "C" int _atexit(void (__cdecl*)());
extern "C" void dtor00609870();
class I00609850 {
public:
    void Ctor();
};  // resolved via symbols.json
void init00609850() { ((I00609850*)0x007d5838)->Ctor(); _atexit(dtor00609870); }// 0x0048e400
extern "C" float g_f007c9cc0;
void init0048e400() { g_f007c9cc0 = 0.0f; }// 0x00444390
extern "C" float g_f007c7b30;
extern "C" float g_f007c7b34;
extern "C" float g_f007c7b38;
void init00444390() { g_f007c7b30 = 1.0f; g_f007c7b34 = 1.0f; g_f007c7b38 = 1.0f; }// 0x00565b60
extern "C" float g_f007d1580;
extern "C" float g_f007d1584;
extern "C" float g_f007d1588;
void init00565b60() { g_f007d1580 = 0.0f; g_f007d1584 = 0.0f; g_f007d1588 = 0.0f; }// 0x005b1f40
extern "C" float g_f007d2ed8;
extern "C" float g_f007d2edc;
extern "C" float g_f007d2ee0;
void init005b1f40() { g_f007d2ed8 = 0.6960999965667725f; g_f007d2edc = 0.5788999795913696f; g_f007d2ee0 = 0.7804999947547913f; }// 0x0042d020
extern "C" float g_f007c7490;
extern "C" float g_f007c7494;
extern "C" float g_f007c7498;
extern "C" float g_f007c749c;
extern "C" float g_f007c74a0;
extern "C" float g_f007c74a4;
extern "C" float g_f007c74a8;
extern "C" float g_f007c74ac;
void init0042d020() { g_f007c7490 = 0.0625f; g_f007c7494 = 0.0625f; g_f007c7498 = 1.0f; g_f007c749c = 0.0625f; g_f007c74a0 = 1.0f; g_f007c74a4 = 1.0f; g_f007c74a8 = 0.0625f; g_f007c74ac = 1.0f; }// 0x0042cfa0
extern "C" float g_f007c73d0;
extern "C" float g_f007c73d4;
extern "C" float g_f007c73d8;
extern "C" float g_f007c73dc;
extern "C" float g_f007c73e0;
extern "C" float g_f007c73e4;
extern "C" float g_f007c73e8;
extern "C" float g_f007c73ec;
extern "C" float g_f007c73f0;
extern "C" float g_f007c73f4;
extern "C" float g_f007c73f8;
extern "C" float g_f007c73fc;
void init0042cfa0() { g_f007c73d0 = 0.0f; g_f007c73d4 = 0.0f; g_f007c73d8 = 0.5f; g_f007c73dc = 1.0f; g_f007c73e0 = 0.0f; g_f007c73e4 = 0.5f; g_f007c73e8 = 1.0f; g_f007c73ec = 1.0f; g_f007c73f0 = 0.5f; g_f007c73f4 = 0.0f; g_f007c73f8 = 1.0f; g_f007c73fc = 0.5f; }// 0x00412890
class F00412890 {
public:
    F00412890* Clear();
    char m_pad[0x104];
    int m_i;
};
F00412890* F00412890::Clear() { m_i = 0; return this; }// 0x00490340
class F00490340 {
public:
    unsigned char Take();
    char m_pad[0xb50c];
    unsigned char m_uc;
};
unsigned char F00490340::Take() { unsigned char v = m_uc; m_uc = 0; return v; }// 0x004979f0
class F004979f0 {
public:
    void Clear();
    int m_i0;
    int m_i4;
};
void F004979f0::Clear() { m_i0 = 0; m_i4 = 0; }// 0x004c2780
class F004c2780 {
public:
    int Get(int iIndex);
    char m_pad[0xae44];
    int m_ai[1];
};
int F004c2780::Get(int iIndex) { return m_ai[iIndex]; }// 0x004c27b0
class F004c27b0 {
public:
    int Get(int iIndex);
    char m_pad[0xae50];
    int m_ai[1];
};
int F004c27b0::Get(int iIndex) { return m_ai[iIndex]; }// 0x0050f6d0
class F0050f6d0 {
public:
    int Get(int iIndex);
    char m_pad[0x238];
    int m_ai[1];
};
int F0050f6d0::Get(int iIndex) { return m_ai[iIndex]; }// 0x0050f7b0
class F0050f7b0 {
public:
    int Get(int iIndex);
    char m_pad[0x2f0];
    int m_ai[1];
};
int F0050f7b0::Get(int iIndex) { return m_ai[iIndex]; }// 0x00653490
class F00653490 {
public:
    int Get();
    char m_pad[0x290];
    int m_ai[1];
    char m_pad294[0x24];
    int m_iIndex;
};
int F00653490::Get() { return m_ai[m_iIndex]; }// 0x004dadb0
class F004dadb0 {
public:
    void Set(short sValue);
    char m_pad[0xa2];
    short m_s;
};
void F004dadb0::Set(short sValue) { m_s = sValue; }// 0x0056a100
class F0056a100 {
public:
    void Set();
    char m_pad[0x5bd];
    unsigned char m_uc0;
    unsigned char m_uc1;
};
void F0056a100::Set() { m_uc0 = 0x1; m_uc1 = 0x0; }// 0x0056a110
class F0056a110 {
public:
    void Set();
    char m_pad[0x5bd];
    unsigned char m_uc0;
    unsigned char m_uc1;
};
void F0056a110::Set() { m_uc0 = 0x0; m_uc1 = 0x1; }// 0x0050f720
class F0050f720 {
public:
    char* Get(int iIndex);
    char m_pad[0x254];
    int m_ai[1];
};
char* F0050f720::Get(int iIndex) { return (char*)&m_ai[iIndex * 3]; }// 0x00406900
class F00406900 {
public:
    int Get(int iIndex);
    char m_pad[0x1764];
    int m_ai[1];
};
int F00406900::Get(int iIndex) { return m_ai[iIndex * 11]; }// 0x004c2700
struct I004c2700 {
    char m_pad[0x10];
    int m_i;
};
class F004c2700 {
public:
    int Get(int iIndex);
    char m_pad[0xae50];
    I004c2700* m_ap[1];
};
int F004c2700::Get(int iIndex) { I004c2700* p = m_ap[iIndex]; if (p) return p->m_i; return 0; }// 0x00463be0
extern "C" void* g_pWorldController;
extern "C" long FUN_00465b70(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463be0(int i0, int i1, int i2, int i3) {
    FUN_00465b70(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5c7));
}// 0x00463c10
extern "C" void* g_pWorldController;
extern "C" long FUN_00465b70(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463c10(int i0, int i1, int i2, int i3) {
    FUN_00465b70(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5c8));
}// 0x00463c40
extern "C" void* g_pWorldController;
extern "C" long FUN_00465b70(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463c40(int i0, int i1, int i2, int i3) {
    FUN_00465b70(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5c9));
}// 0x00463c70
extern "C" void* g_pWorldController;
extern "C" long FUN_00465b70(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463c70(int i0, int i1, int i2, int i3) {
    FUN_00465b70(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5ca));
}// 0x00463ca0
extern "C" void* g_pWorldController;
extern "C" long FUN_00465b70(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463ca0(int i0, int i1, int i2, int i3) {
    FUN_00465b70(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5cb));
}// 0x00463cd0
extern "C" void* g_pWorldController;
extern "C" long FUN_00465b70(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463cd0(int i0, int i1, int i2, int i3) {
    FUN_00465b70(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5cc));
}// 0x00463e00
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463e00(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5b1));
}// 0x00463e30
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463e30(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5b2));
}// 0x00463e60
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463e60(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5b3));
}// 0x00463e90
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463e90(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5b4));
}// 0x00463ec0
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463ec0(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5b5));
}// 0x00463ef0
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463ef0(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5b6));
}// 0x00463f20
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463f20(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5b7));
}// 0x00463f50
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463f50(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5b8));
}// 0x00463f80
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463f80(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5b9));
}// 0x00463fb0
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463fb0(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5ba));
}// 0x00463fe0
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00463fe0(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5bb));
}// 0x00464010
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00464010(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5bc));
}// 0x00464040
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00464040(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5bd));
}// 0x00464070
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00464070(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5be));
}// 0x004640a0
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd004640a0(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5bf));
}// 0x004640d0
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd004640d0(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5c0));
}// 0x00464100
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00464100(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5c1));
}// 0x00464130
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00464130(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5c2));
}// 0x00464160
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00464160(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5c3));
}// 0x00464190
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd00464190(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5c4));
}// 0x004641c0
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd004641c0(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5c5));
}// 0x004641f0
extern "C" void* g_pWorldController;
extern "C" long FUN_00466950(int i0, int i1, int i2, int i3, long lSetting);
#ifndef MW_WORLD_CONTROLLER_STUB
#define MW_WORLD_CONTROLLER_STUB
class WorldController {
public:
    long GetGameSettingValue(int iSetting);
};
#endif
void __cdecl Cmd004641f0(int i0, int i1, int i2, int i3) {
    FUN_00466950(i0, i1, i2, i3, ((WorldController*)g_pWorldController)->GetGameSettingValue(0x5c6));
}// 0x0049fe20
extern void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);
class F0049fe20 {
public:
    void Set(const char* pcValue);
    char m_pad[0x34];
    char* m_pc;
};
void F0049fe20::Set(const char* pcValue) { TES3_SetStringSlot(&m_pc, pcValue); }// 0x0049fe40
extern void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);
class F0049fe40 {
public:
    void Set(const char* pcValue);
    char m_pad[0x38];
    char* m_pc;
};
void F0049fe40::Set(const char* pcValue) { TES3_SetStringSlot(&m_pc, pcValue); }// 0x004a7510
extern void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);
class F004a7510 {
public:
    void Set(const char* pcValue);
    char m_pad[0x30];
    char* m_pc;
};
void F004a7510::Set(const char* pcValue) { TES3_SetStringSlot(&m_pc, pcValue); }// 0x004aa260
extern void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);
class F004aa260 {
public:
    void Set(const char* pcValue);
    char m_pad[0x2c];
    char* m_pc;
};
void F004aa260::Set(const char* pcValue) { TES3_SetStringSlot(&m_pc, pcValue); }// 0x004ac5d0
extern void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);
class F004ac5d0 {
public:
    void Set(const char* pcValue);
    char m_pad[0x44];
    char* m_pc;
};
void F004ac5d0::Set(const char* pcValue) { TES3_SetStringSlot(&m_pc, pcValue); }// 0x004ac5f0
extern void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);
class F004ac5f0 {
public:
    void Set(const char* pcValue);
    char m_pad[0x4c];
    char* m_pc;
};
void F004ac5f0::Set(const char* pcValue) { TES3_SetStringSlot(&m_pc, pcValue); }// 0x004d3660
extern void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);
class F004d3660 {
public:
    void Set(const char* pcValue);
    char m_pad[0x50];
    char* m_pc;
};
void F004d3660::Set(const char* pcValue) { TES3_SetStringSlot(&m_pc, pcValue); }// 0x004d3680
extern void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);
class F004d3680 {
public:
    void Set(const char* pcValue);
    char m_pad[0x48];
    char* m_pc;
};
void F004d3680::Set(const char* pcValue) { TES3_SetStringSlot(&m_pc, pcValue); }// 0x004da590
extern void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);
class F004da590 {
public:
    void Set(const char* pcValue);
    char m_pad[0x6c];
    char* m_pc;
};
void F004da590::Set(const char* pcValue) { TES3_SetStringSlot(&m_pc, pcValue); }// 0x004da5b0
extern void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);
class F004da5b0 {
public:
    void Set(const char* pcValue);
    char m_pad[0x70];
    char* m_pc;
};
void F004da5b0::Set(const char* pcValue) { TES3_SetStringSlot(&m_pc, pcValue); }// 0x005e3d00
extern "C" void FUN_005e3d10(void* pValue);
void __cdecl CallArg005e3d00(void* pValue) { FUN_005e3d10(pValue); }// 0x00639410
extern "C" void FUN_00639420(void* pValue);
void __cdecl CallArg00639410(void* pValue) { FUN_00639420(pValue); }// 0x0063b5d0
extern "C" void FUN_0063b5e0(void* pValue);
void __cdecl CallArg0063b5d0(void* pValue) { FUN_0063b5e0(pValue); }// 0x0063e630
extern "C" void FUN_0063e640(void* pValue);
void __cdecl CallArg0063e630(void* pValue) { FUN_0063e640(pValue); }// 0x00640960
extern "C" void FUN_00640970(void* pValue);
void __cdecl CallArg00640960(void* pValue) { FUN_00640970(pValue); }// 0x00643120
extern "C" void FUN_00643130(void* pValue);
void __cdecl CallArg00643120(void* pValue) { FUN_00643130(pValue); }// 0x00648670
extern "C" void FUN_006486a0(void* pValue);
void __cdecl CallArg00648670(void* pValue) { FUN_006486a0(pValue); }// 0x00648680
extern "C" void FUN_00648c10(void* pValue);
void __cdecl CallArg00648680(void* pValue) { FUN_00648c10(pValue); }// 0x00648690
extern "C" void FUN_00648fd0(void* pValue);
void __cdecl CallArg00648690(void* pValue) { FUN_00648fd0(pValue); }// 0x0064a8d0
extern "C" void FUN_0064a8e0(void* pValue);
void __cdecl CallArg0064a8d0(void* pValue) { FUN_0064a8e0(pValue); }// 0x0064c170
extern "C" void FUN_0064c180(void* pValue);
void __cdecl CallArg0064c170(void* pValue) { FUN_0064c180(pValue); }// 0x006617b0
extern "C" void FUN_006945f0(void* pValue);
void __cdecl CallArg006617b0(void* pValue) { FUN_006945f0(pValue); }// 0x00547190
void __stdcall DeleteArg00547190(void* pValue) { delete pValue; }// 0x005471f0
void __stdcall DeleteArg005471f0(void* pValue, int) { delete pValue; }// 0x00414f90
extern "C" __declspec(dllimport) void free(void* pValue);
class F00414f90 {
public:
    void Destroy();
    char m_pad[0x4];
    void* m_p;
};
void F00414f90::Destroy() { free(m_p); }// 0x004059c0
extern "C" int FUN_006a0020();
extern "C" int g_g007c6174;
void __cdecl Init004059c0() { g_g007c6174 = FUN_006a0020(); }// 0x004059d0
extern "C" int FUN_006a01b0();
extern "C" int g_g007c60f4;
void __cdecl Init004059d0() { g_g007c60f4 = FUN_006a01b0(); }// 0x004059e0
extern "C" int FUN_006a15e0();
extern "C" int g_g007c607c;
void __cdecl Init004059e0() { g_g007c607c = FUN_006a15e0(); }// 0x004059f0
extern "C" int FUN_00738c30();
extern "C" int g_g007c6104;
void __cdecl Init004059f0() { g_g007c6104 = FUN_00738c30(); }// 0x00490bc0
extern "C" int FUN_0071f7d0();
extern "C" int g_g007c9c78;
void __cdecl Init00490bc0() { g_g007c9c78 = FUN_0071f7d0(); }// 0x00490bd0
extern "C" int FUN_00720490();
extern "C" int g_g007c9b14;
void __cdecl Init00490bd0() { g_g007c9b14 = FUN_00720490(); }// 0x00490be0
extern "C" int FUN_00720bb0();
extern "C" int g_g007c9ba4;
void __cdecl Init00490be0() { g_g007c9ba4 = FUN_00720bb0(); }// 0x004ae5b0
extern "C" int FUN_00694be0();
extern "C" int g_g007ca3bc;
void __cdecl Init004ae5b0() { g_g007ca3bc = FUN_00694be0(); }// 0x0050edb0
extern "C" int FUN_007135c0();
extern "C" int g_g007ce9cc;
void __cdecl Init0050edb0() { g_g007ce9cc = FUN_007135c0(); }// 0x0050edc0
extern "C" int FUN_00713900();
extern "C" int g_g007ce6c4;
void __cdecl Init0050edc0() { g_g007ce6c4 = FUN_00713900(); }// 0x0050f080
extern "C" int FUN_00714190();
extern "C" int g_g007ceb9c;
void __cdecl Init0050f080() { g_g007ceb9c = FUN_00714190(); }// 0x0050f090
extern "C" int FUN_007145b0();
extern "C" int g_g007ce918;
void __cdecl Init0050f090() { g_g007ce918 = FUN_007145b0(); }// 0x0050f400
extern "C" int FUN_0071f7d0();
extern "C" int g_g007ceb84;
void __cdecl Init0050f400() { g_g007ceb84 = FUN_0071f7d0(); }// 0x0050f410
extern "C" int FUN_00720490();
extern "C" int g_g007ce6e8;
void __cdecl Init0050f410() { g_g007ce6e8 = FUN_00720490(); }// 0x0050f420
extern "C" int FUN_00720bb0();
extern "C" int g_g007cea2c;
void __cdecl Init0050f420() { g_g007cea2c = FUN_00720bb0(); }// 0x0051ad10
extern "C" int FUN_00694be0();
extern "C" int g_g007cf038;
void __cdecl Init0051ad10() { g_g007cf038 = FUN_00694be0(); }// 0x0051f190
extern "C" int FUN_00719b50();
extern "C" int g_g007cf200;
void __cdecl Init0051f190() { g_g007cf200 = FUN_00719b50(); }// 0x0051f1a0
extern "C" int FUN_0071a110();
extern "C" int g_g007cf2e0;
void __cdecl Init0051f1a0() { g_g007cf2e0 = FUN_0071a110(); }// 0x00575a90
extern "C" int FUN_00694be0();
extern "C" int g_g007d1974;
void __cdecl Init00575a90() { g_g007d1974 = FUN_00694be0(); }// 0x0058bf50
extern "C" int FUN_0070c510();
extern "C" int g_g007d1c48;
void __cdecl Init0058bf50() { g_g007d1c48 = FUN_0070c510(); }// 0x0058bff0
extern "C" int FUN_0070c940();
extern "C" int g_g007d1c70;
void __cdecl Init0058bff0() { g_g007d1c70 = FUN_0070c940(); }// 0x0058c150
extern "C" int FUN_0070cf40();
extern "C" int g_g007d1c6c;
void __cdecl Init0058c150() { g_g007d1c6c = FUN_0070cf40(); }// 0x00421e90
class F00421e90 {
public:
    int Size();
    char m_pad[0x4];
    int m_iBegin;
    char m_pad8[0x4];
    int m_iEnd;
};
int F00421e90::Size() { if (!m_iBegin) return 0; return (m_iEnd - m_iBegin) >> 2; }// 0x00661120
class F00661120 {
public:
    int Size();
    char m_pad[0x4];
    int m_iBegin;
    int m_iEnd;
};
int F00661120::Size() { if (!m_iBegin) return 0; return (m_iEnd - m_iBegin) >> 2; }// 0x0040ad80
class I0040ad80 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0040ad80 {
public:
    F0040ad80* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0040ad80* F0040ad80::ScalarDelete(unsigned char ucFlags) {
    F0040ad80* p = this;
    ((I0040ad80*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004174a0
class I004174a0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004174a0 {
public:
    F004174a0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004174a0* F004174a0::ScalarDelete(unsigned char ucFlags) {
    F004174a0* p = this;
    ((I004174a0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00417860
class I00417860 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00417860 {
public:
    F00417860* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00417860* F00417860::ScalarDelete(unsigned char ucFlags) {
    F00417860* p = this;
    ((I00417860*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00419600
class I00419600 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00419600 {
public:
    F00419600* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00419600* F00419600::ScalarDelete(unsigned char ucFlags) {
    F00419600* p = this;
    ((I00419600*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00423fe0
class I00423fe0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00423fe0 {
public:
    F00423fe0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00423fe0* F00423fe0::ScalarDelete(unsigned char ucFlags) {
    F00423fe0* p = this;
    ((I00423fe0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00424370
class I00424370 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00424370 {
public:
    F00424370* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00424370* F00424370::ScalarDelete(unsigned char ucFlags) {
    F00424370* p = this;
    ((I00424370*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00424c30
class I00424c30 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00424c30 {
public:
    F00424c30* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00424c30* F00424c30::ScalarDelete(unsigned char ucFlags) {
    F00424c30* p = this;
    ((I00424c30*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004289e0
class I004289e0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004289e0 {
public:
    F004289e0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004289e0* F004289e0::ScalarDelete(unsigned char ucFlags) {
    F004289e0* p = this;
    ((I004289e0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00429b60
class I00429b60 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00429b60 {
public:
    F00429b60* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00429b60* F00429b60::ScalarDelete(unsigned char ucFlags) {
    F00429b60* p = this;
    ((I00429b60*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0042d280
class I0042d280 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0042d280 {
public:
    F0042d280* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0042d280* F0042d280::ScalarDelete(unsigned char ucFlags) {
    F0042d280* p = this;
    ((I0042d280*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0042dba0
class I0042dba0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0042dba0 {
public:
    F0042dba0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0042dba0* F0042dba0::ScalarDelete(unsigned char ucFlags) {
    F0042dba0* p = this;
    ((I0042dba0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0042dbe0
class I0042dbe0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0042dbe0 {
public:
    F0042dbe0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0042dbe0* F0042dbe0::ScalarDelete(unsigned char ucFlags) {
    F0042dbe0* p = this;
    ((I0042dbe0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0042dc60
class I0042dc60 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0042dc60 {
public:
    F0042dc60* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0042dc60* F0042dc60::ScalarDelete(unsigned char ucFlags) {
    F0042dc60* p = this;
    ((I0042dc60*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00431dc0
class I00431dc0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00431dc0 {
public:
    F00431dc0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00431dc0* F00431dc0::ScalarDelete(unsigned char ucFlags) {
    F00431dc0* p = this;
    ((I00431dc0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00432ef0
class I00432ef0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00432ef0 {
public:
    F00432ef0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00432ef0* F00432ef0::ScalarDelete(unsigned char ucFlags) {
    F00432ef0* p = this;
    ((I00432ef0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004394e0
class I004394e0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004394e0 {
public:
    F004394e0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004394e0* F004394e0::ScalarDelete(unsigned char ucFlags) {
    F004394e0* p = this;
    ((I004394e0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00446d40
class I00446d40 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00446d40 {
public:
    F00446d40* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00446d40* F00446d40::ScalarDelete(unsigned char ucFlags) {
    F00446d40* p = this;
    ((I00446d40*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00447ac0
class I00447ac0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00447ac0 {
public:
    F00447ac0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00447ac0* F00447ac0::ScalarDelete(unsigned char ucFlags) {
    F00447ac0* p = this;
    ((I00447ac0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004488f0
class I004488f0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004488f0 {
public:
    F004488f0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004488f0* F004488f0::ScalarDelete(unsigned char ucFlags) {
    F004488f0* p = this;
    ((I004488f0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004497b0
class I004497b0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004497b0 {
public:
    F004497b0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004497b0* F004497b0::ScalarDelete(unsigned char ucFlags) {
    F004497b0* p = this;
    ((I004497b0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0044a720
class I0044a720 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0044a720 {
public:
    F0044a720* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0044a720* F0044a720::ScalarDelete(unsigned char ucFlags) {
    F0044a720* p = this;
    ((I0044a720*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0044c1a0
class I0044c1a0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0044c1a0 {
public:
    F0044c1a0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0044c1a0* F0044c1a0::ScalarDelete(unsigned char ucFlags) {
    F0044c1a0* p = this;
    ((I0044c1a0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0044dcf0
class I0044dcf0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0044dcf0 {
public:
    F0044dcf0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0044dcf0* F0044dcf0::ScalarDelete(unsigned char ucFlags) {
    F0044dcf0* p = this;
    ((I0044dcf0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0044ef00
class I0044ef00 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0044ef00 {
public:
    F0044ef00* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0044ef00* F0044ef00::ScalarDelete(unsigned char ucFlags) {
    F0044ef00* p = this;
    ((I0044ef00*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00450200
class I00450200 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00450200 {
public:
    F00450200* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00450200* F00450200::ScalarDelete(unsigned char ucFlags) {
    F00450200* p = this;
    ((I00450200*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004512b0
class I004512b0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004512b0 {
public:
    F004512b0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004512b0* F004512b0::ScalarDelete(unsigned char ucFlags) {
    F004512b0* p = this;
    ((I004512b0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004519d0
class I004519d0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004519d0 {
public:
    F004519d0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004519d0* F004519d0::ScalarDelete(unsigned char ucFlags) {
    F004519d0* p = this;
    ((I004519d0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00452230
class I00452230 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00452230 {
public:
    F00452230* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00452230* F00452230::ScalarDelete(unsigned char ucFlags) {
    F00452230* p = this;
    ((I00452230*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00474660
class I00474660 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00474660 {
public:
    F00474660* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00474660* F00474660::ScalarDelete(unsigned char ucFlags) {
    F00474660* p = this;
    ((I00474660*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004755f0
class I004755f0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004755f0 {
public:
    F004755f0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004755f0* F004755f0::ScalarDelete(unsigned char ucFlags) {
    F004755f0* p = this;
    ((I004755f0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00475ff0
class I00475ff0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00475ff0 {
public:
    F00475ff0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00475ff0* F00475ff0::ScalarDelete(unsigned char ucFlags) {
    F00475ff0* p = this;
    ((I00475ff0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00480cf0
class I00480cf0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00480cf0 {
public:
    F00480cf0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00480cf0* F00480cf0::ScalarDelete(unsigned char ucFlags) {
    F00480cf0* p = this;
    ((I00480cf0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00482330
class I00482330 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00482330 {
public:
    F00482330* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00482330* F00482330::ScalarDelete(unsigned char ucFlags) {
    F00482330* p = this;
    ((I00482330*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004828e0
class I004828e0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004828e0 {
public:
    F004828e0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004828e0* F004828e0::ScalarDelete(unsigned char ucFlags) {
    F004828e0* p = this;
    ((I004828e0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00484100
class I00484100 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00484100 {
public:
    F00484100* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00484100* F00484100::ScalarDelete(unsigned char ucFlags) {
    F00484100* p = this;
    ((I00484100*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00491050
class I00491050 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00491050 {
public:
    F00491050* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00491050* F00491050::ScalarDelete(unsigned char ucFlags) {
    F00491050* p = this;
    ((I00491050*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00491070
class I00491070 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00491070 {
public:
    F00491070* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00491070* F00491070::ScalarDelete(unsigned char ucFlags) {
    F00491070* p = this;
    ((I00491070*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00492860
class I00492860 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00492860 {
public:
    F00492860* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00492860* F00492860::ScalarDelete(unsigned char ucFlags) {
    F00492860* p = this;
    ((I00492860*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00493a50
class I00493a50 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00493a50 {
public:
    F00493a50* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00493a50* F00493a50::ScalarDelete(unsigned char ucFlags) {
    F00493a50* p = this;
    ((I00493a50*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00494200
class I00494200 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00494200 {
public:
    F00494200* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00494200* F00494200::ScalarDelete(unsigned char ucFlags) {
    F00494200* p = this;
    ((I00494200*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00494bc0
class I00494bc0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00494bc0 {
public:
    F00494bc0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00494bc0* F00494bc0::ScalarDelete(unsigned char ucFlags) {
    F00494bc0* p = this;
    ((I00494bc0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0049c260
class I0049c260 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0049c260 {
public:
    F0049c260* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0049c260* F0049c260::ScalarDelete(unsigned char ucFlags) {
    F0049c260* p = this;
    ((I0049c260*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0049d4d0
class I0049d4d0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0049d4d0 {
public:
    F0049d4d0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0049d4d0* F0049d4d0::ScalarDelete(unsigned char ucFlags) {
    F0049d4d0* p = this;
    ((I0049d4d0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004a13f0
class I004a13f0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004a13f0 {
public:
    F004a13f0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004a13f0* F004a13f0::ScalarDelete(unsigned char ucFlags) {
    F004a13f0* p = this;
    ((I004a13f0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004a4430
class I004a4430 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004a4430 {
public:
    F004a4430* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004a4430* F004a4430::ScalarDelete(unsigned char ucFlags) {
    F004a4430* p = this;
    ((I004a4430*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004a7660
class I004a7660 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004a7660 {
public:
    F004a7660* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004a7660* F004a7660::ScalarDelete(unsigned char ucFlags) {
    F004a7660* p = this;
    ((I004a7660*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004a7f50
class I004a7f50 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004a7f50 {
public:
    F004a7f50* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004a7f50* F004a7f50::ScalarDelete(unsigned char ucFlags) {
    F004a7f50* p = this;
    ((I004a7f50*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004a8710
class I004a8710 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004a8710 {
public:
    F004a8710* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004a8710* F004a8710::ScalarDelete(unsigned char ucFlags) {
    F004a8710* p = this;
    ((I004a8710*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004accd0
class I004accd0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004accd0 {
public:
    F004accd0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004accd0* F004accd0::ScalarDelete(unsigned char ucFlags) {
    F004accd0* p = this;
    ((I004accd0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004ad9d0
class I004ad9d0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004ad9d0 {
public:
    F004ad9d0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004ad9d0* F004ad9d0::ScalarDelete(unsigned char ucFlags) {
    F004ad9d0* p = this;
    ((I004ad9d0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004ae880
class I004ae880 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004ae880 {
public:
    F004ae880* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004ae880* F004ae880::ScalarDelete(unsigned char ucFlags) {
    F004ae880* p = this;
    ((I004ae880*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004b22b0
class I004b22b0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004b22b0 {
public:
    F004b22b0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004b22b0* F004b22b0::ScalarDelete(unsigned char ucFlags) {
    F004b22b0* p = this;
    ((I004b22b0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004c9570
class I004c9570 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004c9570 {
public:
    F004c9570* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004c9570* F004c9570::ScalarDelete(unsigned char ucFlags) {
    F004c9570* p = this;
    ((I004c9570*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004ca180
class I004ca180 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004ca180 {
public:
    F004ca180* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004ca180* F004ca180::ScalarDelete(unsigned char ucFlags) {
    F004ca180* p = this;
    ((I004ca180*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004d5b00
class I004d5b00 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004d5b00 {
public:
    F004d5b00* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004d5b00* F004d5b00::ScalarDelete(unsigned char ucFlags) {
    F004d5b00* p = this;
    ((I004d5b00*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004d82e0
class I004d82e0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004d82e0 {
public:
    F004d82e0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004d82e0* F004d82e0::ScalarDelete(unsigned char ucFlags) {
    F004d82e0* p = this;
    ((I004d82e0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004db640
class I004db640 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004db640 {
public:
    F004db640* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004db640* F004db640::ScalarDelete(unsigned char ucFlags) {
    F004db640* p = this;
    ((I004db640*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004e45a0
class I004e45a0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004e45a0 {
public:
    F004e45a0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004e45a0* F004e45a0::ScalarDelete(unsigned char ucFlags) {
    F004e45a0* p = this;
    ((I004e45a0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004e6e00
class I004e6e00 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004e6e00 {
public:
    F004e6e00* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004e6e00* F004e6e00::ScalarDelete(unsigned char ucFlags) {
    F004e6e00* p = this;
    ((I004e6e00*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004ee8f0
class I004ee8f0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004ee8f0 {
public:
    F004ee8f0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004ee8f0* F004ee8f0::ScalarDelete(unsigned char ucFlags) {
    F004ee8f0* p = this;
    ((I004ee8f0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004eef30
class I004eef30 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004eef30 {
public:
    F004eef30* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004eef30* F004eef30::ScalarDelete(unsigned char ucFlags) {
    F004eef30* p = this;
    ((I004eef30*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004f0120
class I004f0120 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004f0120 {
public:
    F004f0120* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004f0120* F004f0120::ScalarDelete(unsigned char ucFlags) {
    F004f0120* p = this;
    ((I004f0120*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004f05e0
class I004f05e0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004f05e0 {
public:
    F004f05e0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004f05e0* F004f05e0::ScalarDelete(unsigned char ucFlags) {
    F004f05e0* p = this;
    ((I004f05e0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004f0c80
class I004f0c80 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004f0c80 {
public:
    F004f0c80* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004f0c80* F004f0c80::ScalarDelete(unsigned char ucFlags) {
    F004f0c80* p = this;
    ((I004f0c80*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004f17c0
class I004f17c0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004f17c0 {
public:
    F004f17c0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004f17c0* F004f17c0::ScalarDelete(unsigned char ucFlags) {
    F004f17c0* p = this;
    ((I004f17c0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004f1b40
class I004f1b40 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004f1b40 {
public:
    F004f1b40* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004f1b40* F004f1b40::ScalarDelete(unsigned char ucFlags) {
    F004f1b40* p = this;
    ((I004f1b40*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004f1ce0
class I004f1ce0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004f1ce0 {
public:
    F004f1ce0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004f1ce0* F004f1ce0::ScalarDelete(unsigned char ucFlags) {
    F004f1ce0* p = this;
    ((I004f1ce0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004f1e20
class I004f1e20 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004f1e20 {
public:
    F004f1e20* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004f1e20* F004f1e20::ScalarDelete(unsigned char ucFlags) {
    F004f1e20* p = this;
    ((I004f1e20*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004f3bf0
class I004f3bf0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004f3bf0 {
public:
    F004f3bf0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004f3bf0* F004f3bf0::ScalarDelete(unsigned char ucFlags) {
    F004f3bf0* p = this;
    ((I004f3bf0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004f60c0
class I004f60c0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F004f60c0 {
public:
    F004f60c0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F004f60c0* F004f60c0::ScalarDelete(unsigned char ucFlags) {
    F004f60c0* p = this;
    ((I004f60c0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00511480
class I00511480 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00511480 {
public:
    F00511480* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00511480* F00511480::ScalarDelete(unsigned char ucFlags) {
    F00511480* p = this;
    ((I00511480*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00512250
class I00512250 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00512250 {
public:
    F00512250* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00512250* F00512250::ScalarDelete(unsigned char ucFlags) {
    F00512250* p = this;
    ((I00512250*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0051ad40
class I0051ad40 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0051ad40 {
public:
    F0051ad40* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0051ad40* F0051ad40::ScalarDelete(unsigned char ucFlags) {
    F0051ad40* p = this;
    ((I0051ad40*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0051f0e0
class I0051f0e0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0051f0e0 {
public:
    F0051f0e0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0051f0e0* F0051f0e0::ScalarDelete(unsigned char ucFlags) {
    F0051f0e0* p = this;
    ((I0051f0e0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0051f140
class I0051f140 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0051f140 {
public:
    F0051f140* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0051f140* F0051f140::ScalarDelete(unsigned char ucFlags) {
    F0051f140* p = this;
    ((I0051f140*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0051f940
class I0051f940 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0051f940 {
public:
    F0051f940* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0051f940* F0051f940::ScalarDelete(unsigned char ucFlags) {
    F0051f940* p = this;
    ((I0051f940*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00533320
class I00533320 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00533320 {
public:
    F00533320* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00533320* F00533320::ScalarDelete(unsigned char ucFlags) {
    F00533320* p = this;
    ((I00533320*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x005342a0
class I005342a0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F005342a0 {
public:
    F005342a0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F005342a0* F005342a0::ScalarDelete(unsigned char ucFlags) {
    F005342a0* p = this;
    ((I005342a0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00534ab0
class I00534ab0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00534ab0 {
public:
    F00534ab0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00534ab0* F00534ab0::ScalarDelete(unsigned char ucFlags) {
    F00534ab0* p = this;
    ((I00534ab0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00535520
class I00535520 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00535520 {
public:
    F00535520* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00535520* F00535520::ScalarDelete(unsigned char ucFlags) {
    F00535520* p = this;
    ((I00535520*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00536200
class I00536200 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00536200 {
public:
    F00536200* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00536200* F00536200::ScalarDelete(unsigned char ucFlags) {
    F00536200* p = this;
    ((I00536200*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0053dc90
class I0053dc90 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0053dc90 {
public:
    F0053dc90* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0053dc90* F0053dc90::ScalarDelete(unsigned char ucFlags) {
    F0053dc90* p = this;
    ((I0053dc90*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x005423d0
class I005423d0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F005423d0 {
public:
    F005423d0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F005423d0* F005423d0::ScalarDelete(unsigned char ucFlags) {
    F005423d0* p = this;
    ((I005423d0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0054ca20
class I0054ca20 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0054ca20 {
public:
    F0054ca20* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0054ca20* F0054ca20::ScalarDelete(unsigned char ucFlags) {
    F0054ca20* p = this;
    ((I0054ca20*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0055a370
class I0055a370 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0055a370 {
public:
    F0055a370* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0055a370* F0055a370::ScalarDelete(unsigned char ucFlags) {
    F0055a370* p = this;
    ((I0055a370*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00562db0
class I00562db0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00562db0 {
public:
    F00562db0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00562db0* F00562db0::ScalarDelete(unsigned char ucFlags) {
    F00562db0* p = this;
    ((I00562db0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00565f50
class I00565f50 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00565f50 {
public:
    F00565f50* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00565f50* F00565f50::ScalarDelete(unsigned char ucFlags) {
    F00565f50* p = this;
    ((I00565f50*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x005714f0
class I005714f0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F005714f0 {
public:
    F005714f0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F005714f0* F005714f0::ScalarDelete(unsigned char ucFlags) {
    F005714f0* p = this;
    ((I005714f0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00574080
class I00574080 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00574080 {
public:
    F00574080* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00574080* F00574080::ScalarDelete(unsigned char ucFlags) {
    F00574080* p = this;
    ((I00574080*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00576230
class I00576230 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00576230 {
public:
    F00576230* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00576230* F00576230::ScalarDelete(unsigned char ucFlags) {
    F00576230* p = this;
    ((I00576230*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00578880
class I00578880 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00578880 {
public:
    F00578880* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00578880* F00578880::ScalarDelete(unsigned char ucFlags) {
    F00578880* p = this;
    ((I00578880*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00589640
class I00589640 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00589640 {
public:
    F00589640* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00589640* F00589640::ScalarDelete(unsigned char ucFlags) {
    F00589640* p = this;
    ((I00589640*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0058c640
class I0058c640 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0058c640 {
public:
    F0058c640* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0058c640* F0058c640::ScalarDelete(unsigned char ucFlags) {
    F0058c640* p = this;
    ((I0058c640*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00654460
class I00654460 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00654460 {
public:
    F00654460* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00654460* F00654460::ScalarDelete(unsigned char ucFlags) {
    F00654460* p = this;
    ((I00654460*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x00654d50
class I00654d50 {
public:
    void Dtor();
};  // resolved via symbols.json
class F00654d50 {
public:
    F00654d50* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F00654d50* F00654d50::ScalarDelete(unsigned char ucFlags) {
    F00654d50* p = this;
    ((I00654d50*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x006556a0
class I006556a0 {
public:
    void Dtor();
};  // resolved via symbols.json
class F006556a0 {
public:
    F006556a0* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F006556a0* F006556a0::ScalarDelete(unsigned char ucFlags) {
    F006556a0* p = this;
    ((I006556a0*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0065f560
class I0065f560 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0065f560 {
public:
    F0065f560* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0065f560* F0065f560::ScalarDelete(unsigned char ucFlags) {
    F0065f560* p = this;
    ((I0065f560*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x0065f580
class I0065f580 {
public:
    void Dtor();
};  // resolved via symbols.json
class F0065f580 {
public:
    F0065f580* ScalarDelete(unsigned char ucFlags);
    int m_i;
};
F0065f580* F0065f580::ScalarDelete(unsigned char ucFlags) {
    F0065f580* p = this;
    ((I0065f580*)this)->Dtor();
    if (ucFlags & 1) operator delete(p);
    return p; }// 0x004eb650
class I004eb650 {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39(); virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43(); virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47(); virtual void S48(); virtual void S49(); virtual void S50(); virtual void S51(); virtual void S52(); virtual void S53(); virtual void S54(); virtual void S55(); virtual void S56(); virtual void S57(); virtual void S58(); virtual void S59(); virtual void S60(); virtual void S61(); virtual void S62(); virtual void S63(); virtual void S64(); virtual void S65();
    virtual bool S66();
};  // slots resolved by order
class F004eb650 {
public:
    bool Get();
    char m_pad[0x28];
    I004eb650* m_p;
};
bool F004eb650::Get() { if (!m_p) return false; return m_p->S66(); }

// 0x005fce50
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4fe6;
extern "C" unsigned short g_us007d4f28;
extern "C" unsigned short g_us007d4f5c;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fce50() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4fe6);
    Element* pB = pMain->Get58(g_us007d4f28);
    Element* pC = pMain->Get58(g_us007d4f5c);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x0);
    pB->SetFlag57F2(0x1);
    pC->SetFlag57F2(0x0);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fcef0
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4fe6;
extern "C" unsigned short g_us007d4f28;
extern "C" unsigned short g_us007d4f5c;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fcef0() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4fe6);
    Element* pB = pMain->Get58(g_us007d4f28);
    Element* pC = pMain->Get58(g_us007d4f5c);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x1);
    pB->SetFlag57F2(0x0);
    pC->SetFlag57F2(0x0);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fd080
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4fac;
extern "C" unsigned short g_us007d4f12;
extern "C" unsigned short g_us007d4f8e;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fd080() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4fac);
    Element* pB = pMain->Get58(g_us007d4f12);
    Element* pC = pMain->Get58(g_us007d4f8e);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x0);
    pB->SetFlag57F2(0x0);
    pC->SetFlag57F2(0x1);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fd190
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4fac;
extern "C" unsigned short g_us007d4f12;
extern "C" unsigned short g_us007d4f8e;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fd190() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4fac);
    Element* pB = pMain->Get58(g_us007d4f12);
    Element* pC = pMain->Get58(g_us007d4f8e);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x0);
    pB->SetFlag57F2(0x1);
    pC->SetFlag57F2(0x0);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fd230
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4fac;
extern "C" unsigned short g_us007d4f12;
extern "C" unsigned short g_us007d4f8e;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fd230() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4fac);
    Element* pB = pMain->Get58(g_us007d4f12);
    Element* pC = pMain->Get58(g_us007d4f8e);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x1);
    pB->SetFlag57F2(0x0);
    pC->SetFlag57F2(0x0);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fd310
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4f64;
extern "C" unsigned short g_us007d4f38;
extern "C" unsigned short g_us007d4fcc;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fd310() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4f64);
    Element* pB = pMain->Get58(g_us007d4f38);
    Element* pC = pMain->Get58(g_us007d4fcc);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x0);
    pB->SetFlag57F2(0x0);
    pC->SetFlag57F2(0x1);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fd3b0
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4f64;
extern "C" unsigned short g_us007d4f38;
extern "C" unsigned short g_us007d4fcc;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fd3b0() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4f64);
    Element* pB = pMain->Get58(g_us007d4f38);
    Element* pC = pMain->Get58(g_us007d4fcc);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x0);
    pB->SetFlag57F2(0x1);
    pC->SetFlag57F2(0x0);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fd450
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4f64;
extern "C" unsigned short g_us007d4f38;
extern "C" unsigned short g_us007d4fcc;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fd450() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4f64);
    Element* pB = pMain->Get58(g_us007d4f38);
    Element* pC = pMain->Get58(g_us007d4fcc);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x1);
    pB->SetFlag57F2(0x0);
    pC->SetFlag57F2(0x0);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fd560
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4fd8;
extern "C" unsigned short g_us007d4edc;
extern "C" unsigned short g_us007d4fe0;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fd560() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4fd8);
    Element* pB = pMain->Get58(g_us007d4edc);
    Element* pC = pMain->Get58(g_us007d4fe0);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x0);
    pB->SetFlag57F2(0x0);
    pC->SetFlag57F2(0x1);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fd600
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4fd8;
extern "C" unsigned short g_us007d4edc;
extern "C" unsigned short g_us007d4fe0;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fd600() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4fd8);
    Element* pB = pMain->Get58(g_us007d4edc);
    Element* pC = pMain->Get58(g_us007d4fe0);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x0);
    pB->SetFlag57F2(0x1);
    pC->SetFlag57F2(0x0);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fd6a0
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4fd8;
extern "C" unsigned short g_us007d4edc;
extern "C" unsigned short g_us007d4fe0;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fd6a0() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4fd8);
    Element* pB = pMain->Get58(g_us007d4edc);
    Element* pC = pMain->Get58(g_us007d4fe0);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x1);
    pB->SetFlag57F2(0x0);
    pC->SetFlag57F2(0x0);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fd890
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4ebe;
extern "C" unsigned short g_us007d4ff0;
extern "C" unsigned short g_us007d4fe2;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fd890() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4ebe);
    Element* pB = pMain->Get58(g_us007d4ff0);
    Element* pC = pMain->Get58(g_us007d4fe2);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x0);
    pB->SetFlag57F2(0x0);
    pC->SetFlag57F2(0x1);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fd930
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4ebe;
extern "C" unsigned short g_us007d4ff0;
extern "C" unsigned short g_us007d4fe2;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fd930() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4ebe);
    Element* pB = pMain->Get58(g_us007d4ff0);
    Element* pC = pMain->Get58(g_us007d4fe2);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x0);
    pB->SetFlag57F2(0x1);
    pC->SetFlag57F2(0x0);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fd9d0
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4ebe;
extern "C" unsigned short g_us007d4ff0;
extern "C" unsigned short g_us007d4fe2;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fd9d0() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4ebe);
    Element* pB = pMain->Get58(g_us007d4ff0);
    Element* pC = pMain->Get58(g_us007d4fe2);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x1);
    pB->SetFlag57F2(0x0);
    pC->SetFlag57F2(0x0);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fdaf0
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4ed0;
extern "C" unsigned short g_us007d4e90;
extern "C" unsigned short g_us007d4f1c;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fdaf0() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4ed0);
    Element* pB = pMain->Get58(g_us007d4e90);
    Element* pC = pMain->Get58(g_us007d4f1c);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x0);
    pB->SetFlag57F2(0x0);
    pC->SetFlag57F2(0x1);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fdb90
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4ed0;
extern "C" unsigned short g_us007d4e90;
extern "C" unsigned short g_us007d4f1c;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fdb90() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4ed0);
    Element* pB = pMain->Get58(g_us007d4e90);
    Element* pC = pMain->Get58(g_us007d4f1c);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x0);
    pB->SetFlag57F2(0x1);
    pC->SetFlag57F2(0x0);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fdc30
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4ed0;
extern "C" unsigned short g_us007d4e90;
extern "C" unsigned short g_us007d4f1c;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fdc30() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4ed0);
    Element* pB = pMain->Get58(g_us007d4e90);
    Element* pC = pMain->Get58(g_us007d4f1c);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x1);
    pB->SetFlag57F2(0x0);
    pC->SetFlag57F2(0x0);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fddc0
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4ef0;
extern "C" unsigned short g_us007d4f08;
extern "C" unsigned short g_us007d4fda;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fddc0() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4ef0);
    Element* pB = pMain->Get58(g_us007d4f08);
    Element* pC = pMain->Get58(g_us007d4fda);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x0);
    pB->SetFlag57F2(0x0);
    pC->SetFlag57F2(0x1);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fde60
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4ef0;
extern "C" unsigned short g_us007d4f08;
extern "C" unsigned short g_us007d4fda;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fde60() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4ef0);
    Element* pB = pMain->Get58(g_us007d4f08);
    Element* pC = pMain->Get58(g_us007d4fda);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x0);
    pB->SetFlag57F2(0x1);
    pC->SetFlag57F2(0x0);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x005fdf00
extern "C" unsigned short g_us7d4f10;
extern "C" unsigned short g_us007d4ef0;
extern "C" unsigned short g_us007d4f08;
extern "C" unsigned short g_us007d4fda;
#ifndef MW_ELEMENT_STUB
#define MW_ELEMENT_STUB
class Element {
public:
    Element* Get58(int iId);
    void Init58();
    void SetFlag57F2(int iValue);
    void PerformLayout(int iMode);
    char m_pad00[0x70];
    void* m_p70;
};
#endif
extern "C" Element* FUN_595370(unsigned short usId);
bool __cdecl InitUI005fdf00() {
    Element* pMain = FUN_595370(g_us7d4f10);
    Element* pA = pMain->Get58(g_us007d4ef0);
    Element* pB = pMain->Get58(g_us007d4f08);
    Element* pC = pMain->Get58(g_us007d4fda);
    bool bDirty = pMain->m_p70 != 0;
    pMain->Init58();
    pA->SetFlag57F2(0x1);
    pB->SetFlag57F2(0x0);
    pC->SetFlag57F2(0x0);
    if (!bDirty) pMain->PerformLayout(1);
    return true; }

// 0x004f2480
class F004f2480 {
public:
    bool Get() const;
    char m_pad[0x5c];
    signed char m_sc;
};
bool F004f2480::Get() const { bool b = m_sc >= 11; return b; }

// 0x004b4500
class F004b4500 {
public:
    bool Get() const;
    char m_pad[0x8];
    void* m_p;
};
bool F004b4500::Get() const { bool b = m_p != 0; return b; }

// 0x004a3bd0
class F004a3bd0 {
public:
    bool Get() const;
    char m_pad[0xa8];
    unsigned char m_uc;
};
bool F004a3bd0::Get() const { bool b = m_uc == 6; return b; }

// 0x00494350
class F00494350 {
public:
    bool Get() const;
    char m_pad[0x134];
    void* m_p;
};
bool F00494350::Get() const { return m_p != 0; }

// 0x0056b800
class F0056b800 {
public:
    bool Get() const;
    char m_pad[0x5c4];
    void* m_p;
};
bool F0056b800::Get() const { return m_p != 0; }

// 0x00496f90
class F00496f90 {
public:
    bool Get() const;
    char m_pad[0x34];
    unsigned int m_ui;
};
bool F00496f90::Get() const { bool b = (m_ui >> 9) & 1; return b; }

// 0x004dae70
class F004dae70 {
public:
    bool Get() const;
    char m_pad[0x34];
    unsigned int m_ui;
};
bool F004dae70::Get() const { bool b = (m_ui >> 4) & 1; return b; }

// 0x004de030
class F004de030 {
public:
    bool Get() const;
    char m_pad[0x18];
    unsigned char m_uc;
};
bool F004de030::Get() const { bool b = (m_uc >> 4) & 1; return b; }

// 0x004e1ce0
class F004e1ce0 {
public:
    bool Get() const;
    char m_pad[0x18];
    unsigned char m_uc;
};
bool F004e1ce0::Get() const { bool b = (m_uc >> 3) & 1; return b; }

// 0x0050e390
class F0050e390 {
public:
    bool Get() const;
    char m_pad[0x8];
    unsigned int m_ui;
};
bool F0050e390::Get() const { bool b = (m_ui >> 4) & 1; return b; }

// 0x0050e3a0
class F0050e3a0 {
public:
    bool Get() const;
    char m_pad[0x8];
    unsigned int m_ui;
};
bool F0050e3a0::Get() const { bool b = (m_ui >> 13) & 1; return b; }

// 0x0050e3b0
class F0050e3b0 {
public:
    bool Get() const;
    char m_pad[0x8];
    unsigned int m_ui;
};
bool F0050e3b0::Get() const { bool b = (m_ui >> 11) & 1; return b; }

// 0x004aded0
class F004aded0 {
public:
    bool Get() const;
    char m_pad[0x34];
    unsigned char m_f : 1;
};
bool F004aded0::Get() const { return m_f; }

// 0x004e22f0
class F004e22f0 {
public:
    bool Get() const;
    char m_pad[0x18];
    unsigned char m_f : 1;
};
bool F004e22f0::Get() const { return m_f; }

// 0x004ae540
class F004ae540 {
public:
    bool Get() const;
    char m_pad[0x11c];
    unsigned char m_f : 1;
};
bool F004ae540::Get() const { return m_f; }

// 0x004ae580
class F004ae580 {
public:
    bool Get() const;
    char m_pad[0xf4];
    unsigned char m_f : 1;
};
bool F004ae580::Get() const { return m_f; }

// 0x0050fb30
class F0050fb30 {
public:
    bool Get() const;
    char m_pad[0x29c];
    unsigned char m_f : 1;
};
bool F0050fb30::Get() const { return m_f; }

// 0x004adee0
class F004adee0 {
public:
    bool Get() const;
    char m_pad[0x34];
    unsigned int m_ui;
};
bool F004adee0::Get() const { bool b = (m_ui >> 1) & 1; return b; }

// 0x0050fb40
class F0050fb40 {
public:
    bool Get() const;
    char m_pad[0x29c];
    unsigned int m_ui;
};
bool F0050fb40::Get() const { bool b = (m_ui >> 1) & 1; return b; }
