#pragma once
#include <cstdint>
#include <iostream>
#include <iterator>

class ForwardList {

private:
    struct Node {
        int32_t value_;
        Node* next_;

        explicit Node(int value) : value_(value), next_(nullptr) {
        }
    };

    class ForwardListIterator {
        friend class ForwardList;

    public:
        using iterator_category = std::forward_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = int32_t;
        using pointer = value_type*;
        using reference = value_type&;

        explicit ForwardListIterator(Node* position) : position_(position) {
        }

        ForwardListIterator& operator++() {
            if (position_ != nullptr) {
                position_ = position_->next_;
            }
            return *this;
        }

        ForwardListIterator operator++(int) {
            ForwardListIterator retval = *this;
            ++(*this);
            return retval;
        }

        bool operator==(const ForwardListIterator& other) const {
            return position_ == other.position_;
        }

        bool operator!=(const ForwardListIterator& other) const {
            return !(*this == other);
        }

        reference operator*() const {
            return position_->value_;
        }

        pointer operator->() {
            return &position_->value_;
        }

    private:
        Node* position_;
    };

public:
    using Iterator = ForwardListIterator;
    using ConstIterator = ForwardListIterator;

    Iterator begin();
    Iterator end();

    ConstIterator begin() const;
    ConstIterator end() const;

    ConstIterator cbegin() const;
    ConstIterator cend() const;

    Iterator before_begin();
    ConstIterator before_begin() const;
    ConstIterator cbefore_begin() const;

    ForwardList();
    ForwardList(const ForwardList&);
    ForwardList(size_t, int32_t);
    ForwardList(std::initializer_list<int32_t>);

    ForwardList& operator=(const ForwardList&);

    ~ForwardList();

    void PushFront(int32_t);
    void PopFront();
    void Remove(int32_t);
    void Clear();

    bool FindByValue(int32_t);
    void Print(std::ostream&);

    int32_t Front() const;
    size_t Size() const;

    void SpliceAfter(ConstIterator, ForwardList&);
    void SpliceAfter(ConstIterator, ForwardList&, ConstIterator);
    void SpliceAfter(ConstIterator, ForwardList&, ConstIterator, ConstIterator);

private:
    Node* head_ = nullptr;
    size_t size_ = 0;
};
