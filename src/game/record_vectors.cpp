// std::vector helpers for two record types the game keeps in vectors. Only the
// sizes show (0x24 and 0x10 bytes); the names are working names. The records
// have their own out-of-line copy constructor and destructor, and
// std::_Construct is called rather than inlined.
#include <vector>

struct Record36 {
    char m_data[0x24];
    Record36();
    Record36(const Record36&);
    Record36& operator=(const Record36&);
    ~Record36();
};

struct Record16 {
    char m_data[0x10];
    Record16();
    Record16(const Record16&);
    Record16& operator=(const Record16&);
    ~Record16();
};

bool operator<(const Record36&, const Record36&);
bool operator==(const Record36&, const Record36&);
bool operator<(const Record16&, const Record16&);
bool operator==(const Record16&, const Record16&);

namespace std {
void __cdecl _Construct(Record36* p, const Record36& v);
void __cdecl _Construct(Record16* p, const Record16& v);
}

template class std::vector<Record36>;
template class std::vector<Record16>;
