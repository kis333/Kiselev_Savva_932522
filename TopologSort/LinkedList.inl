template<typename ItemType>
LinkedList<ItemType>::ListNode::ListNode(const ItemType& data, ListNode* const next, ListNode* const prev) :
    data_(data), next_(next), prev_(prev)
{ }

template<typename ItemType>
LinkedList<ItemType>::LinkedList(const ItemType* arr, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        addToTail(arr[i]);
}

template<typename ItemType>
LinkedList<ItemType>::LinkedList(const LinkedList& other)
{
    for (ConstIterator it = other.cbegin(); it != other.cend(); ++it)
        addToTail(*it);
}

template<typename ItemType>
LinkedList<ItemType>::~LinkedList()
{
    clear();
}


template<typename ItemType>
uint32_t LinkedList<ItemType>::getListSize() const
{
    return size_;
}

template<typename ItemType>
void LinkedList<ItemType>::swap(LinkedList& other) noexcept
{
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
    std::swap(size_, other.size_);
}

template<typename ItemType>
void LinkedList<ItemType>::clear()
{
    ListNode* cur = head_;
    while (cur)
    {
        ListNode* next = cur->getLinkToNext();
        delete cur;
        cur = next;
    }
    head_ = tail_ = nullptr;
    size_ = 0;
}


template<typename ItemType>
ItemType& LinkedList<ItemType>::operator[](uint32_t index)
{
    if (index >= size_)
        throw std::out_of_range("LinkedList::operator[] index out of range");

    ListNode* cur = head_;
    for (uint32_t i = 0; i < index; ++i)
        cur = cur->getLinkToNext();
    return cur->getDataRef();
}


template<typename ItemType>
LinkedList<ItemType>::Iterator LinkedList<ItemType>::find(const ItemType& key)
{
    for (ListNode* cur = head_; cur; cur = cur->getLinkToNext())
        if (cur->getData() == key)
            return Iterator(cur);
    return end();
}

template<typename ItemType>
LinkedList<ItemType>::ConstIterator LinkedList<ItemType>::find(const ItemType& key) const
{
    for (const ListNode* cur = head_; cur; cur = cur->getLinkToNext())
        if (cur->getData() == key)
            return ConstIterator(cur);
    return end();
}

template<typename ItemType>
LinkedList<ItemType>::Iterator LinkedList<ItemType>::findMax()
{
    if (!head_) return end();
    ListNode* best = head_;
    for (ListNode* cur = head_->getLinkToNext(); cur; cur = cur->getLinkToNext())
        if (cur->getData() > best->getData())
            best = cur;
    return Iterator(best);
}

template<typename ItemType>
LinkedList<ItemType>::Iterator LinkedList<ItemType>::findMin()
{
    if (!head_) return end();
    ListNode* best = head_;
    for (ListNode* cur = head_->getLinkToNext(); cur; cur = cur->getLinkToNext())
        if (cur->getData() < best->getData())
            best = cur;
    return Iterator(best);
}

template<typename ItemType>
LinkedList<ItemType>::ConstIterator LinkedList<ItemType>::findMax() const
{
    if (!head_) return end();
    const ListNode* best = head_;
    for (const ListNode* cur = head_->getLinkToNext(); cur; cur = cur->getLinkToNext())
        if (cur->getData() > best->getData())
            best = cur;
    return ConstIterator(best);
}

template<typename ItemType>
LinkedList<ItemType>::ConstIterator LinkedList<ItemType>::findMin() const
{
    if (!head_) return end();
    const ListNode* best = head_;
    for (const ListNode* cur = head_->getLinkToNext(); cur; cur = cur->getLinkToNext())
        if (cur->getData() < best->getData())
            best = cur;
    return ConstIterator(best);
}


template<typename ItemType>
void LinkedList<ItemType>::addToHead(const ItemType& data)
{
    ListNode* newNode = new ListNode(data);

    newNode->setLinkToNext(head_);

    if (head_)
        head_->setLinkToPrev(newNode);

    head_ = newNode;

    if (!tail_)
        tail_ = newNode;

    size_++;
}

template<typename ItemType>
void LinkedList<ItemType>::addToTail(const ItemType& data)
{
    ListNode* newNode = new ListNode(data, nullptr, tail_);

    if (tail_)
        tail_->setLinkToNext(newNode);
    else
        head_ = newNode;

    tail_ = newNode;
    size_++;
}

template<typename ItemType>
void LinkedList<ItemType>::addAtPosition(const ItemType& data, uint32_t position)
{
    if (position == 0) { addToHead(data); return; }
    if (position >= size_) { addToTail(data); return; }

    ListNode* cur = head_;
    for (uint32_t i = 0; i < position - 1; ++i)
        cur = cur->getLinkToNext();

    ListNode* newNode = new ListNode(data, cur->getLinkToNext(), cur);
    cur->getLinkToNext()->setLinkToPrev(newNode);
    cur->setLinkToNext(newNode);
    size_++;
}

template<typename ItemType>
void LinkedList<ItemType>::addAfterKey(const ItemType& data, const ItemType& key)
{
    Iterator it = find(key);
    if (it == end()) return;
    insert(it, data);
}

template<typename ItemType>
void LinkedList<ItemType>::insert(Iterator pos, const ItemType& data)
{
    if (pos == end()) { addToTail(data); return; }
    if (pos.getNode() == head_) { addToHead(data); return; }

    ListNode* nextNode = pos.getNode();
    ListNode* prevNode = nextNode->getLinkToPrev();

    ListNode* newNode = new ListNode(data, nextNode, prevNode);
    prevNode->setLinkToNext(newNode);
    nextNode->setLinkToPrev(newNode);
    size_++;
}


template<typename ItemType>
void LinkedList<ItemType>::removeFromHead()
{
    if (!head_) return;
    ListNode* oldHead = head_;
    head_ = head_->getLinkToNext();
    if (head_) head_->setLinkToPrev(nullptr);
    else       tail_ = nullptr;
    delete oldHead;
    size_--;
}

template<typename ItemType>
void LinkedList<ItemType>::removeFromTail()
{
    if (!tail_) return;
    ListNode* oldTail = tail_;
    tail_ = tail_->getLinkToPrev();
    if (tail_) tail_->setLinkToNext(nullptr);
    else       head_ = nullptr;
    delete oldTail;
    size_--;
}

template<typename ItemType>
void LinkedList<ItemType>::removeAtPosition(uint32_t position)
{
    if (position >= size_) return;
    ListNode* cur = head_;
    for (uint32_t i = 0; i < position; ++i)
        cur = cur->getLinkToNext();

    ListNode* prevNode = cur->getLinkToPrev();
    ListNode* nextNode = cur->getLinkToNext();

    if (prevNode) prevNode->setLinkToNext(nextNode);
    else          head_ = nextNode;

    if (nextNode) nextNode->setLinkToPrev(prevNode);
    else          tail_ = prevNode;

    delete cur;
    size_--;
}

template<typename ItemType>
void LinkedList<ItemType>::removeByKey(const ItemType& key)
{
    Iterator it = find(key);
    if (it != end())
        erase(it);
}

template<typename ItemType>
LinkedList<ItemType>::Iterator LinkedList<ItemType>::erase(Iterator pos)
{
    if (pos == end()) return end();

    ListNode* cur = pos.getNode();
    ListNode* nextNode = cur->getLinkToNext();   
    ListNode* prevNode = cur->getLinkToPrev();

    if (prevNode) prevNode->setLinkToNext(nextNode);
    else          head_ = nextNode;

    if (nextNode) nextNode->setLinkToPrev(prevNode);
    else          tail_ = prevNode;

    delete cur;
    size_--;

    return Iterator(nextNode);   
}

template<typename ItemType>
void LinkedList<ItemType>::eraseRange(Iterator first, Iterator last)

{
    while (first != last)
        first = erase(first);
}


template<typename ItemType>
void LinkedList<ItemType>::sort()
{
    if (size_ < 2) return;
    bool swapped = true;
    while (swapped)
    {
        swapped = false;
        for (ListNode* cur = head_; cur && cur->getLinkToNext(); cur = cur->getLinkToNext())
        {
            ListNode* nxt = cur->getLinkToNext();
            if (cur->getData() > nxt->getData())
            {
                ItemType tmp = cur->getData();
                cur->setData(nxt->getData());
                nxt->setData(tmp);
                swapped = true;
            }
        }
    }
}

template<typename ItemType>
void LinkedList<ItemType>::output() const
{
    for (ConstIterator it = cbegin(); it != cend(); ++it)
        std::cout << *it << " ";
    std::cout << std::endl;
}

template<typename ItemType>
void LinkedList<ItemType>::input()
{
    clear();

    uint32_t n;
    std::cout << "number of elements? ";
    std::cin >> n;

    for (uint32_t i = 0; i < n; ++i)
    {
        ItemType x;
        std::cout << "element " << i + 1 << ": ";
        std::cin >> x;
        addToTail(x);
    }
}


template<typename ItemType>
LinkedList<ItemType>& LinkedList<ItemType>::operator=(const LinkedList& other)
{
    if (this == &other) return *this;

    LinkedList tmp(other);
    swap(tmp);
    return *this;
}


template<typename ItemType>
bool LinkedList<ItemType>::operator==(const LinkedList& other) const
{
    if (size_ != other.size_) return false;

    ConstIterator a = cbegin();
    ConstIterator b = other.cbegin();
    while (a != cend() && b != other.cend())
    {
        if (!(*a == *b)) return false;
        ++a; ++b;
    }
    return true;
}

template<typename ItemType>
bool LinkedList<ItemType>::operator!=(const LinkedList& other) const
{
    return !(*this == other);
}


template<typename ItemType>
LinkedList<ItemType> LinkedList<ItemType>::operator+(const LinkedList& other) const
{
    LinkedList result(*this);
    result += other;
    return result;
}

template<typename ItemType>
LinkedList<ItemType>& LinkedList<ItemType>::operator+=(const LinkedList& other)
{
    for (ConstIterator it = other.cbegin(); it != other.cend(); ++it)
        addToTail(*it);
    return *this;
}

template<typename ItemType>
int LinkedList<ItemType>::count(const ItemType& key) const
{
    int cnt = 0;
    for (ConstIterator it = cbegin(); it != cend(); ++it)
        if (*it == key)
            cnt++;
    return cnt;
}

template<typename ItemType>
bool LinkedList<ItemType>::isSorted() const
{
    if (size_ < 2) return true;

    ConstIterator prev = cbegin();
    ConstIterator it = prev;
    ++it;

    while (it != cend())
    {
        if (*prev > *it) return false;
        prev = it;
        ++it;
    }
    return true;
}

template<typename ItemType>
LinkedList<ItemType> LinkedList<ItemType>::slice(Iterator first, Iterator last) {

    LinkedList res;
    for (ConstIterator it = cbegin(); it != cend(); ++it)
        res.addToTail(*it);
    return res;
}

template<typename ItemType>
void LinkedList<ItemType>::removeeven()
{
    Iterator it = begin();
    while (it != end())
    {
        if (*it % 2 == 0)
            it = erase(it);   
        else
            ++it;            
    }
}

template<typename ItemType>
bool LinkedList<ItemType>::counts(const ItemType& key) const {
    bool fl = 0;
    for (ConstIterator it = cbegin(); it != cend(); ++it)
        if (*it == key) {
            fl = 1;
            break;
        }
    return fl;
}

template<typename ItemType>
void LinkedList<ItemType>::reverse() {
    ListNode* cur = head_;
    ListNode* prev = nullptr;
    ListNode* next = nullptr;

    while (cur)
    {
        next = cur->getLinkToNext();
        cur->setLinkToNext(prev);
        cur->setLinkToPrev(next);
        prev = cur;
        cur = next;
    }

    std::swap(head_, tail_);

}

template<typename ItemType>
LinkedList<ItemType> LinkedList<ItemType>::take(uint32_t n) const {
    LinkedList<ItemType> res;
    uint32_t cnt = 0;
    for (ConstIterator it = cbegin(); it != cend() && cnt < n; ++it, ++cnt)
        res.addToTail(*it);
    return res;

}
 
template<typename ItemType>
std::ostream& operator<<(std::ostream& os, const LinkedList<ItemType>& list)
{
    for (auto it = list.cbegin(); it != list.cend(); ++it)
        os << *it << " ";
    return os;
}

template<typename ItemType>
std::istream& operator>>(std::istream& is, LinkedList<ItemType>& list)
{
    list.clear();

    uint32_t n;
    is >> n;

    for (uint32_t i = 0; i < n; ++i)
    {
        ItemType x;
        is >> x;
        list.addToTail(x);
    }
    return is;
}