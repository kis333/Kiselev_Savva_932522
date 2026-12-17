#include "BooleanMatrix.h"
#include "BooleanVector.h"
#include "LinkedList.h"
#include <iostream>

void topologicalSortMatrix(const BooleanMatrix& matrix)
{
    const uint32_t n = matrix.getRowsCount();

    BooleanVector v0(n, false);  
    BooleanVector v1(n, false);  
    uint32_t processed = 0;

    while (processed < n)
    {
        
        v1.setAll(false);
        for (uint32_t i = 0; i < n; ++i)
            if (!v0[i])
                v1 = v1 | matrix[i];
        BooleanVector v2 = (~v1) & (~v0);

        bool found = false;
        for (uint32_t j = 0; j < n; ++j)
        {
            if (v2[j])
            {
                found = true;
                std::cout << j + 1 << ' ';
                v0[j] = true;
                ++processed;
            }
        }

        if (!found)
        {
            std::cout << "cicle\n";
            return;
        }
    }
    std::cout << '\n';
}


struct LeaderNode
{
    int key = 0;
    int st = 0;
    LinkedList<LeaderNode*> tr;
};

void topologicalSortList(LinkedList<LeaderNode*>& ld)
{
    LinkedList<LeaderNode*> ready;
    for (auto it = ld.begin(); it != ld.end(); ++it)
        if ((*it)->st == 0)
            ready.addToTail(*it);

    uint32_t processed = 0;
    const uint32_t n = ld.getListSize();

    while (!ready.isEmpty())
    {
        LeaderNode* v = ready[0];
        ready.removeFromHead();

        std::cout << v->key << ' ';
        ++processed;

        for (LinkedList<LeaderNode*>::Iterator it = v->tr.begin(); it != v->tr.end(); ++it)
        {
            LeaderNode* u = *it;
            if (--u->st == 0)
                ready.addToTail(u);
        }
    }

    if (processed != n)
        std::cout << "cicle\n";
    else
        std::cout << '\n';
}

int main()
{
    uint32_t n;
    std::cout << "enter n: ";
    std::cin >> n;

    BooleanMatrix m(n, n, false);

    std::cout << "enter (a b), end - 0 0:\n";
    int a, b;
    while (std::cin >> a >> b)
    {
        if (a == 0 && b == 0) break;
        m.setComponent(a - 1, b - 1, true);
    }

    std::cout << m;

    std::cout << "matrix: ";
    topologicalSortMatrix(m);


    LinkedList<LeaderNode*> ld;
    for (uint32_t i = 0; i < n; ++i)
    {
        LeaderNode* v = new LeaderNode();
        v->key = i + 1;
        ld.addToTail(v);
    }

    for (uint32_t i = 0; i < n; ++i)
    {
        LeaderNode* src = ld[i];
        for (uint32_t j = 0; j < n; ++j)
            if (m[i][j])
            {
                src->tr.addToHead(ld[j]);
                ld[j]->st++;
            }
    }

    std::cout << "list:  ";
    topologicalSortList(ld);

    for (LinkedList<LeaderNode*>::Iterator it = ld.begin(); it != ld.end(); ++it)
        delete* it;

    return 0;
}
