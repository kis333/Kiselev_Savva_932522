#include <iostream>
#include <string>
#include <stdexcept>
#include "CharSet.h"

int main()
{

    CharSet a5("abc");
    a5.toHighRegistr();
    std::cout << "a5 = "; a5.outputToConsole();
    std::cout << "  cardinality=" << a5.getCardinality() << "\n";
    CharSet ggg;
    ggg.input();
    std::cout << ggg << "\n";

    CharSet h1;
    CharSet h2;
    std::cout << "enter the charset\n";
    std::cin >> h1;
    std::cout << "enter the charset\n";
    std::cin >> h2;
    int cnt1 = 0;
    int cnt2 = 0;
    for (uint32_t i = 65; i < 91; ++i) {
        if (h1[i]) cnt1++;
        if (h2[i]) cnt2++;
    }
    for (uint32_t i = 97; i < 123; ++i) {
        if (h1[i]) cnt1++;
        if (h2[i]) cnt2++;
    }

    if (cnt1 > cnt2)
        std::cout << "h1 > h2\n";
    else
        std::cout << "h1 < h2\n";

    CharSet g1;
    std::cout << "enter the charset\n";
    std::cin >> g1;
    if (g1['a'])
        std::cout << "g1 include a\n";
    else
        std::cout << "g1 not include a\n";

    CharSet t;
    std::cout << "enter the charset\n";
    std::cin >> t;
    CharSet k;
    k = t.toLowerRegist();
    std::cout << k << "\n";

    CharSet t1;
    std::cout << "enter the charset\n";
    std::cin >> t1;
    t1.toHighRegistr();
    std::cout << t1 << "\n";

    CharSet empty;
    std::cout << "empty = ";
    empty.outputToConsole();
    std::cout << "  cardinality=" << empty.getCardinality() << "\n";

    CharSet a1;
    CharSet b1;
    std::cout << "enter the charset\n";
    std::cin >> a1;
    std::cout << "enter the charset\n";
    std::cin >> b1;
    std::cout << "a1: " << a1 << "\n";
    std::cout << "b1: " << b1 << "\n";
 
    bool c3;
    c3 = a1.IsInclude(b1);
    if (c3)
        std::cout << "b1 include a1\n";
    else
        std::cout << "b1 not include a1\n";


    CharSet a("hello");
    std::cout << "a = ";
    a.outputToConsole();
    std::cout << "  cardinality=" << a.getCardinality() << "\n";

    CharSet aCopy(a);
    std::cout << "aCopy = ";
    aCopy.outputToConsole();
    std::cout << "  cardinality=" << aCopy.getCardinality() << "\n";

    CharSet assigned;
    assigned = a;
    std::cout << "assigned = ";
    assigned.outputToConsole();
    std::cout << "  cardinality=" << assigned.getCardinality() << "\n";

    std::cout << "a.contains('h') = " << a.contains('h') << "\n";
    std::cout << "a.contains('z') = " << a.contains('z') << "\n";

    std::cout << "a.getMin() = '" << a.getMin() << "'\n";
    std::cout << "a.getMax() = '" << a.getMax() << "'\n";


    CharSet b = a + 'z';
    std::cout << "b = a + 'z' = ";
    b.outputToConsole();
    std::cout << "  cardinality=" << b.getCardinality() << "\n";

    CharSet c("abc");
    c += 'd';
    c += 'a';
    std::cout << "c = ";
    c.outputToConsole();
    std::cout << "  cardinality=" << c.getCardinality() << "\n";

    CharSet d = c - 'b';
    std::cout << "d = c - 'b' = ";
    d.outputToConsole();
    std::cout << "  cardinality=" << d.getCardinality() << "\n";

    CharSet e("xyz");
    e -= 'y';
    e -= 'q';
    std::cout << "e = ";
    e.outputToConsole();
    std::cout << "  cardinality=" << e.getCardinality() << "\n";

    CharSet s1("abc");
    CharSet s2("cde");
    CharSet u = s1 | s2;
    std::cout << "s1|s2 = ";
    u.outputToConsole();
    std::cout << "  cardinality=" << u.getCardinality() << "\n";

    CharSet u2("ab");
    u2 |= CharSet("bc");
    std::cout << "u2 |= {b,c} -> ";
    u2.outputToConsole();
    std::cout << "  cardinality=" << u2.getCardinality() << "\n";

    CharSet in = s1 & s2;
    std::cout << "s1&s2 = ";
    in.outputToConsole();
    std::cout << "  cardinality=" << in.getCardinality() << "\n";

    CharSet in2("abcdef");
    in2 &= CharSet("cdf");
    std::cout << "in2 &= {c,d,f} -> ";
    in2.outputToConsole();
    std::cout << "  cardinality=" << in2.getCardinality() << "\n";

    CharSet diff = s1 / s2;
    std::cout << "s1/s2 = ";
    diff.outputToConsole();
    std::cout << "  cardinality=" << diff.getCardinality() << "\n";

    CharSet diff2("abcdef");
    diff2 /= CharSet("bdf");
    std::cout << "diff2 /= {b,d,f} -> ";
    diff2.outputToConsole();
    std::cout << "  cardinality=" << diff2.getCardinality() << "\n";

    CharSet small("a");
    CharSet comp = ~small;
    std::cout << "~{a} cardinality = " << comp.getCardinality() << "\n";
    std::cout << "~{a}.contains('a') = " << comp.contains('a') << "\n";
    std::cout << "~{a}.contains('b') = " << comp.contains('b') << "\n";

    CharSet x1("abc");
    CharSet x2("cba");
    CharSet x3("abd");
    std::cout << "x1==x2 = " << (x1 == x2) << "\n";
    std::cout << "x1==x3 = " << (x1 == x3) << "\n";
    std::cout << "x1!=x3 = " << (x1 != x3) << "\n";
    std::cout << "x1!=x2 = " << (x1 != x2) << "\n";

    std::cout << "cout << x1 : " << x1 << "\n";

    std::cout << "x1.getBitsCount() = " << x1.getBitsCount() << "\n";
    std::cout << "x1.getWeight() = " << x1.getWeight() << "\n";
    std::cout << "x1.getCardinality() = " << x1.getCardinality() << "\n";

    CharSet m;
    m.setValue(static_cast<uint8_t>('q'), true);
    std::cout << "m after setValue('q') : contains('q')=" << m.contains('q') << "\n";
    m['r'] = true;
    std::cout << "m after m['r']=true : contains('r')=" << m.contains('r') << "\n";
    m.invert(static_cast<uint8_t>('q'));
    std::cout << "m after invert('q') : contains('q')=" << m.contains('q') << "\n";
    m.setAll(false);
    std::cout << "m after setAll(false) : cardinality=" << m.getCardinality() << "\n";

    CharSet r;
    r.setAll(false);
    r.setRange(static_cast<uint8_t>('a'), 3, true);
    std::cout << "r after setRange('a',3) cardinality=" << r.getCardinality() << "\n";
    r.invertRange(static_cast<uint8_t>('a'), 3);
    std::cout << "r after invertRange('a',3) cardinality=" << r.getCardinality() << "\n";
    r.invertAll();
    std::cout << "r after invertAll cardinality=" << r.getCardinality() << "\n";




    return 0;
}
