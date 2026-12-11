#include <iostream>
#include <string>
#include "LinkedList.h"

int main()
{

    LinkedList<int> l5;
    std::cout << "Enter number of elements: ";
    std::cin >> l5;

    std::cout << "List: " << l5 << "\n";

    LinkedList<int> l;
    l.input();
    std::cout << "List: ";
    l.output();
       
    LinkedList<int> k;
    k.input();
    std::cout << "List: ";  
    k.output();

    int a2, b2;
    std::cout << "enter a b: ";
    std::cin >> a2 >> b2;

    LinkedList<int> h = k.slice(k.find(a2), k.find(b2));

    std::cout << "slice: ";
    h.output();
    h.reverse();
    h.output();

    bool m = h.counts(3);
    std::cout << m;

    LinkedList<int> l3;
    l3.input();
    std::cout << "List: ";
    l3.output();
    int j3 = l3.count(1);
    std::cout << j3 << "\n";

    LinkedList<int> empty;
    std::cout << "empty size = " << empty.getListSize()
        << ", isEmpty = " << empty.isEmpty() << "\n";

    int arr[] = { 10, 20, 30, 40 };
    LinkedList<int> a(arr, 4);
    std::cout << "from array: ";
    a.output();

    LinkedList<int> b(a);
    std::cout << "copy: ";
    b.output();

    LinkedList<int> l2;
    l2.addToHead(2);
    l2.addToHead(1);
    l2.addToTail(3);
    l2.addToTail(4);
    std::cout << "addToHead/addToTail: ";
    l2.output();

    l.addAtPosition(99, 0);
    l.addAtPosition(88, l.getListSize());
    l.addAtPosition(50, 3);
    std::cout << "addAtPosition: ";
    l.output();

    l.addAfterKey(77, 2);
    std::cout << "addAfterKey: ";
    l.output();

    l.insert(l.find(3), 33);
    l.insert(l.end(), 100);
    std::cout << "insert: ";
    l.output();

    int farr[] = { 5, 3, 9, 1, 7 };
    LinkedList<int> f(farr, 5);
    std::cout << "find(9) = " << *f.find(9) << "\n";
    std::cout << "find(123) == end: " << (f.find(123) == f.end()) << "\n";
    std::cout << "findMax = " << *f.findMax() << "\n";
    std::cout << "findMin = " << *f.findMin() << "\n";

    const LinkedList<int>& cf = f;
    std::cout << "const findMax = " << *cf.findMax() << "\n";
    std::cout << "const findMin = " << *cf.findMin() << "\n";

    int rarr[] = { 1, 2, 3, 4, 5 };
    LinkedList<int> r(rarr, 5);
    r.removeFromHead();
    r.removeFromTail();
    r.removeAtPosition(1);
    std::cout << "remove head/tail/pos: ";
    r.output();

    r.addToTail(2);
    r.addToTail(5);
    r.removeByKey(2);
    std::cout << "removeByKey(2): ";
    r.output();

    r.erase(r.find(5));
    std::cout << "erase: ";
    r.output();

    int rrarr[] = { 1, 2, 3, 4, 5, 6, 7 };
    LinkedList<int> rr(rrarr, 7);
    rr.eraseRange(rr.find(2), rr.find(6));
    std::cout << "eraseRange [2,6): ";
    rr.output();

    LinkedList<int> acc(arr, 3);
    std::cout << "a[0]=" << acc[0] << " a[2]=" << acc[2] << "\n";
    acc[1] = 222;
    std::cout << "after a[1]=222: ";
    acc.output();

    LinkedList<int> s1(arr, 3);
    LinkedList<int> s2;
    s2.addToTail(7);
    s2.addToTail(8);
    s1.swap(s2);
    std::cout << "after swap s1: ";
    s1.output();
    std::cout << "after swap s2: ";
    s2.output();

    s1.clear();
    std::cout << "after clear size = " << s1.getListSize()
        << ", isEmpty = " << s1.isEmpty() << "\n";

    int sarr[] = { 5, 1, 4, 2, 3 };
    LinkedList<int> sl(sarr, 5);
    sl.sort();
    std::cout << "sort: ";
    sl.output();

    int iarr[] = { 1, 2, 3 };
    LinkedList<int> il(iarr, 3);
    std::cout << "iteration: ";
    for (auto it = il.begin(); it != il.end(); ++it)
        std::cout << *it << " ";
    std::cout << "\n";

    for (auto it = il.begin(); it != il.end(); ++it)
        *it *= 10;
    std::cout << "after modify via iterator: ";
    il.output();

    const LinkedList<int>& cil = il;
    std::cout << "const iteration: ";
    for (auto it = cil.begin(); it != cil.end(); ++it)
        std::cout << *it << " ";
    std::cout << "\n";

    std::cout << "cbegin/cend: ";
    for (auto it = cil.cbegin(); it != cil.cend(); ++it)
        std::cout << *it << " ";
    std::cout << "\n";

    int o1[] = { 1, 2, 3 };
    int o2[] = { 4, 5 };
    LinkedList<int> oa(o1, 3);
    LinkedList<int> ob(o2, 2);

    LinkedList<int> oc;
    oc = oa;
    std::cout << "after =: ";
    oc.output();

    std::cout << "oa == oc: " << (oa == oc) << "\n";
    std::cout << "oa != ob: " << (oa != ob) << "\n";

    LinkedList<int> osum = oa + ob;
    std::cout << "oa + ob: ";
    osum.output();

    oa += ob;
    std::cout << "oa += ob: ";
    oa.output();

    LinkedList<std::string> str;
    str.addToTail("hello");
    str.addToTail("world");
    std::cout << "string list: ";
    str.output();
    std::cout << "string findMax = " << *str.findMax() << "\n";

    return 0;
}
