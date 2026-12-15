#include "CharSet.h"
#include <stdexcept>
#include <algorithm>


CharSet::CharSet() : BooleanVector(kCharRange, false) {}

CharSet::CharSet(const char* chars) : BooleanVector(kCharRange, false)
{
    if (!chars) return;
    for (const char* p = chars; *p; ++p)
        setValue(static_cast<uint8_t>(*p), true);
}

CharSet::CharSet(const CharSet& other) : BooleanVector(other) {}

CharSet& CharSet::operator=(const CharSet& other)
{
    if (this == &other) return *this;
    BooleanVector::operator=(other);
    return *this;
}

void CharSet::input()
{
    std::string line;
    if (!std::getline(std::cin, line))
        return;

    setAll(false);              

    for (char c : line)
        *this += c;
}

int CharSet::cntInRange(const char lo, const char hi) const {
    int cnt = 0;
    for (uint32_t i = static_cast<uint8_t>(lo); i <= static_cast<uint8_t>(hi); ++i)
        if((*this)[i])
            cnt++;
    return cnt;
}

CharSet CharSet::toLowerRegist() const {
    CharSet res;
    for (uint32_t i = 0; i < 'A';++i)
        if((*this)[i])
            res+= static_cast<char>(i);
    for (uint32_t i = 'A'; i <= 'Z'; ++i)
        if ((*this)[i])
            res += static_cast<char>(i +32);
    for (uint32_t i = 'Z' + 1; i < 256 ; ++i)
        if ((*this)[i])
            res += static_cast<char>(i);
    return res;

}

void CharSet::toHighRegistr() {
    for (uint32_t i = 'a'; i <= 'z'; i++) {
        if ((*this)[i]) {
            (*this)[i] = 0;
            (*this)[i - 32] = 1;
        }
   }
}

CharSet CharSet::getRange(const char lo, const char hi) const {
    CharSet res;
    for (uint32_t i = static_cast<uint8_t>(lo); i <= static_cast<uint8_t>(hi); ++i)
        if ((*this)[i])
            res += static_cast<char>(i);
    return res;
}

bool CharSet::IsInclude(const CharSet& other) const
{
    for (uint32_t i = 0; i < 256; ++i)
        if ((*this)[i] && !other[i])
            return false;
    return true;
}


void CharSet::print(std::ostream& os) const
{
    os << '{';
    bool first = true;
    for (uint32_t i = 0; i < kCharRange; ++i) {
        if ((*this)[i]) {
            if (!first) os << ", ";
            os << '\'' << static_cast<char>(i) << '\'';
            first = false;
        }
    }
    os << '}';
}



bool CharSet::contains(char c) const
{
    return (*this)[static_cast<uint8_t>(c)];
}

bool CharSet::intersects(const CharSet& other) const {
    for (uint32_t i = 0; i < 256; i++)
        if ((*this)[i] && other[i])
            return 1;
    return 0;
}

uint32_t CharSet::getCardinality() const
{
    return getWeight();
}


char CharSet::getMax() const
{
    for (int i = static_cast<int>(kCharRange) - 1; i >= 0; --i)
        if ((*this)[static_cast<uint32_t>(i)])
            return static_cast<char>(i);
    throw std::runtime_error("CharSet is empty: no maximum");
}

char CharSet::getMin() const
{
    for (uint32_t i = 0; i < kCharRange; ++i)
        if ((*this)[i])
            return static_cast<char>(i);
    throw std::runtime_error("CharSet is empty: no minimum");
}



CharSet& CharSet::operator|=(const CharSet& other)
{
    BooleanVector::operator|=(other);
    return *this;
}

CharSet& CharSet::operator&=(const CharSet& other)
{
    BooleanVector::operator&=(other);
    return *this;
}

CharSet& CharSet::operator/=(const CharSet& other)
{
    
    for (uint32_t i = 0; i < kCharRange; ++i)
        if (other[i]) setValue(i, false);
    return *this;
}

CharSet CharSet::operator~() const
{
    CharSet result(*this);
    result.invertAll();
    return result;
}


CharSet& CharSet::operator+=(char c)
{
    setValue(static_cast<uint8_t>(c), true);
    return *this;
}

CharSet& CharSet::operator-=(char c)
{
    setValue(static_cast<uint8_t>(c), false);
    return *this;
}



CharSet operator|(CharSet lhs, const CharSet& rhs) { lhs |= rhs; return lhs; }
CharSet operator&(CharSet lhs, const CharSet& rhs) { lhs &= rhs; return lhs; }
CharSet operator/(CharSet lhs, const CharSet& rhs) { lhs /= rhs; return lhs; }
CharSet operator+(CharSet lhs, char c) { lhs += c;   return lhs; }
CharSet operator-(CharSet lhs, char c) { lhs -= c;   return lhs; }



bool CharSet::operator==(const CharSet& other) const
{
    for (uint32_t i = 0; i < kCharRange; ++i)
        if ((*this)[i] != other[i]) return false;
    return true;
}

bool CharSet::operator!=(const CharSet& other) const
{
    return !(*this == other);
}

std::istream& operator>>(std::istream& is, CharSet& s)
{
    std::string line;
    if (!(is >> line)) return is;
    s = CharSet(line.c_str());
    return is;
}

std::ostream& operator<<(std::ostream& os, const CharSet& s)
{
    os << "{ ";
    bool first = true;
    for (uint32_t i = 0; i < 256; ++i) {
        if (s[i]) {
            if (!first) os << ", ";
            os << "'" << static_cast<char>(i) << "'";
            first = false;
        }
    }
    os << " }";
    return os;
}
