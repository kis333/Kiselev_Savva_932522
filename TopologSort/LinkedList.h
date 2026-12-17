#pragma once

#include <stdint.h>
#include <iostream>
#include <stdexcept>

template<typename ItemType>
class LinkedList
{
public:

    class ListNode;

    class Iterator
    {
    public:
        Iterator() = default;
        Iterator(ListNode* node) : node_(node) {}

        ItemType& operator*() const { return node_->getDataRef(); }
        ItemType* operator->() const { return &node_->getDataRef(); }

        Iterator& operator++()
        {
            node_ = node_->getLinkToNext();
            return *this;
        }
        Iterator operator++(int)
        {
            Iterator tmp = *this;
            node_ = node_->getLinkToNext();
            return tmp;
        }

        Iterator& operator--()
        {
            node_ = node_->getLinkToPrev();
            return *this;
        }
        Iterator operator--(int)
        {
            Iterator tmp = *this;
            node_ = node_->getLinkToPrev();
            return tmp;
        }

        bool operator==(const Iterator& other) const { return node_ == other.node_; }
        bool operator!=(const Iterator& other) const { return node_ != other.node_; }

        ListNode* getNode() const { return node_; }

    private:
        ListNode* node_ = nullptr;
    };

    class ConstIterator
    {
    public:
        ConstIterator() = default;
        ConstIterator(const ListNode* node) : node_(node) {}

        const ItemType& operator*() const { return node_->getDataRef(); }
        const ItemType* operator->() const { return &node_->getDataRef(); }

        ConstIterator& operator++()
        {
            node_ = node_->getLinkToNext();
            return *this;
        }
        ConstIterator operator++(int)
        {
            ConstIterator tmp = *this;
            node_ = node_->getLinkToNext();
            return tmp;
        }

        ConstIterator& operator--()
        {
            node_ = node_->getLinkToPrev();
            return *this;
        }
        ConstIterator operator--(int)
        {
            ConstIterator tmp = *this;
            node_ = node_->getLinkToPrev();
            return tmp;
        }

        bool operator==(const ConstIterator& other) const { return node_ == other.node_; }
        bool operator!=(const ConstIterator& other) const { return node_ != other.node_; }

        const ListNode* getNode() const { return node_; }

    private:
        const ListNode* node_ = nullptr;
    };

    LinkedList() = default;

    LinkedList(const ItemType* arr, uint32_t count);

    LinkedList(const LinkedList& other);

    ~LinkedList();

    uint32_t getListSize() const;
    bool isEmpty() const { return size_ == 0; }

    void swap(LinkedList& other) noexcept;
    void clear();

    Iterator begin() { return Iterator(head_); }
    Iterator end() { return Iterator(nullptr); }

    ConstIterator begin() const { return ConstIterator(head_); }
    ConstIterator end()   const { return ConstIterator(nullptr); }

    ConstIterator cbegin() const { return ConstIterator(head_); }
    ConstIterator cend()   const { return ConstIterator(nullptr); }

    ListNode* getHead() const { return head_; }
    ListNode* getTail() const { return tail_; }

    ItemType& operator[](uint32_t index);

    Iterator find(const ItemType& key);
    ConstIterator find(const ItemType& key) const;

    Iterator findMax();
    Iterator findMin();
    ConstIterator findMax() const;
    ConstIterator findMin() const;
    LinkedList slice(Iterator first, Iterator last);
    void addToHead(const ItemType& data);
    void addToTail(const ItemType& data);
    void addAtPosition(const ItemType& data, uint32_t position);
    void addAfterKey(const ItemType& data, const ItemType& key);
    void insert(Iterator pos, const ItemType& data);

    void removeFromHead();
    void removeFromTail();
    void removeAtPosition(uint32_t position);
    void removeByKey(const ItemType& key);
    Iterator erase(Iterator pos);
    void eraseRange(Iterator first, Iterator last);

    void sort();
    bool isSorted() const;

    void output() const;
    void input();
    void reverse();
    void removeeven();

    int count(const ItemType& key) const;
    bool counts(const ItemType& key) const;
    LinkedList take(uint32_t n) const;


    LinkedList& operator=(const LinkedList& other);
    bool operator==(const LinkedList& other) const;
    bool operator!=(const LinkedList& other) const;

    LinkedList operator+(const LinkedList& other) const;
    LinkedList& operator+=(const LinkedList& other);

    template<typename U>
    friend std::ostream& operator<<(std::ostream& os, const LinkedList<U>& list);

    template<typename U>
    friend std::istream& operator>>(std::istream& is, LinkedList<U>& list);

private:

    ListNode* head_ = nullptr, * tail_ = nullptr;
    uint32_t size_ = 0;
};

template<typename ItemType>
class LinkedList<ItemType>::ListNode
{
public:

    ListNode() = default;
    ListNode(const ItemType& data, ListNode* const next = nullptr, ListNode* const prev = nullptr);
    ~ListNode() = default;

    ItemType& getDataRef() { return data_; }
    const ItemType& getDataRef() const { return data_; }

    ItemType getData() const { return data_; }
    void setData(const ItemType& data) { data_ = data; }

    ListNode* getLinkToNext() const { return next_; }
    void setLinkToNext(ListNode* const next) { next_ = next; }

    ListNode* getLinkToPrev() const { return prev_; }
    void setLinkToPrev(ListNode* const prev) { prev_ = prev; }

private:

    ItemType data_ = ItemType();
    ListNode* next_ = nullptr, * prev_ = nullptr;
};

#include "LinkedList.inl"
