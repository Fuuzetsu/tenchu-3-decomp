// Compile against the pinned compiler headers for identification only.
// These type shapes exercise library methods without linking them into the game.
#include <algorithm>
#include <deque>
#include <map>
#include <queue>
#include <stack>
#include <string>
#include <vector>

// Two units differ in whether VC folds the static constant.
#ifdef CONSTANT_NPOS
template<> const std::string::size_type std::string::npos = -1;
#endif

struct Entry {
    unsigned short key, value;
    bool operator==(const Entry &) const;
};
class Voice;
class Stream;

template class std::basic_string<char>;
template class std::vector<Entry>;
template class std::vector<Voice *>;
template class std::deque<Stream *>;
template class std::deque<unsigned char>;
template class std::queue<unsigned char>;
template class std::stack<unsigned char>;
template class std::map<Voice *, unsigned char>;
template class std::_Tree<std::_Tmap_traits<Voice *, unsigned char, std::less<Voice *>,
    std::allocator<std::pair<Voice *const, unsigned char> >, false> >;

std::string joinPaths(const std::string &a, const std::string &b) { return a + b; }

std::vector<Entry>::iterator findEntry(std::vector<Entry> &v, const Entry &key)
{
    return std::find(v.begin(), v.end(), key);
}
std::deque<Stream *>::iterator findStream(std::deque<Stream *> &q, Stream *p)
{
    return std::find(q.begin(), q.end(), p);
}
void insertVoice(std::map<Voice *, unsigned char> &m, Voice *p, unsigned char n)
{
    m.insert(std::make_pair(p, n));
}

std::string joinFile(const std::string &a, const char *b) { return a + b; }

// Force the C single-precision wrappers and the two C++ overloads.
#include <math.h>

float mathInlines(float x, float y)
{
    float whole;
    return cosf(x) + sinf(x) + fabs(x) + log10(y)
           + acosf(x) + sqrtf(y) + atan2f(x, y) + atanf(y) + modff(x, &whole);
}

// Automatic objects also emit the implicitly defined map and queue destructors.
void mixerContainers()
{
    std::map<Voice *, unsigned char> voices;
    std::queue<unsigned char> slots;
}
