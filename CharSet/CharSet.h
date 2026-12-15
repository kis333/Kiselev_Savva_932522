#pragma once
#include "BooleanVector.h"
#include <string>

class CharSet : public BooleanVector
{
public:
    static constexpr uint32_t kCharRange = 256; 

    CharSet();                                       
    CharSet(const char* chars);                         
    CharSet(const CharSet& other);                      
    CharSet& operator=(const CharSet& other);

    ~CharSet() override = default;
    CharSet toLowerRegist() const;
    void toHighRegistr();

    void print(std::ostream& os) const override;
    void input() override;

    bool contains(char c) const;
    

    char getMax() const;
    char getMin() const;

    bool IsInclude(const CharSet& other) const;
    bool intersects(const CharSet& other) const;
    CharSet getRange(const char lo, const char hi) const;
    int cntInRange(const char lo, const char hi) const;


    uint32_t getCardinality() const;

    CharSet& operator|=(const CharSet& other);
    CharSet& operator&=(const CharSet& other);
    CharSet& operator/=(const CharSet& other);  
    CharSet operator~() const;                
    CharSet& operator+=(char c);              
    CharSet& operator-=(char c);                 

    friend CharSet operator|(CharSet lhs, const CharSet& rhs);
    friend CharSet operator&(CharSet lhs, const CharSet& rhs);
    friend CharSet operator/(CharSet lhs, const CharSet& rhs);
    friend CharSet operator+(CharSet lhs, char c);
    friend CharSet operator-(CharSet lhs, char c);

  
    bool operator==(const CharSet& other) const;
    bool operator!=(const CharSet& other) const;

    friend std::istream& operator>>(std::istream& is, CharSet& s);
    friend std::ostream& operator<<(std::ostream& os, const CharSet& s);
};
