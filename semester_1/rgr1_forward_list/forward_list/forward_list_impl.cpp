#include "forward_list_impl.h"
#include <utility>
#include<iostream>
#include <stdexcept>

ForwardList::Iterator ForwardList::begin(){
    return Iterator(head_);
}

ForwardList::Iterator ForwardList::end(){
    return Iterator(nullptr);
}

ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(head_);
}

ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}

ForwardList::ConstIterator ForwardList::cbegin() const {
    return ConstIterator(head_);
}

ForwardList::ConstIterator ForwardList::cend() const {
    return ConstIterator(nullptr);
}

ForwardList::Iterator ForwardList::before_begin(){
    return Iterator(nullptr);
}

ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator(nullptr);
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return ConstIterator(nullptr);
}

ForwardList::ForwardList() = default;

ForwardList::ForwardList(size_t count, int32_t value){
    for(int i = 0; i < count; i++){
        PushFront(value);
    }
}

ForwardList::ForwardList(const ForwardList& other){
    Node* last = nullptr;
    try{
    for(Node* current = other.head_; current != nullptr; current = current->next_){
        Node* new_node = new Node(current->value_);

        if(head_ == nullptr){
            head_ = new_node;
        }else
        {
            last->next_ = new_node;
        }

        last = new_node;
        size_++;
    }
}
catch(...){
    Clear();
    throw;
}
};

ForwardList::ForwardList(std::initializer_list<int32_t> numbers){
    Node* last = nullptr;
    try{
    for(int32_t value : numbers){
        Node* new_node = new Node(value);

        if(head_ == nullptr){
            head_ = new_node;
        }else
        {
            last->next_ = new_node;
        }

        last = new_node;
        size_++;
    }
}
     catch (...) {
        Clear();
        throw;
    }
}

ForwardList& ForwardList::operator=(const ForwardList& other){
    if(this == &other){
        return *this;
    }

    ForwardList temp(other);

    std::swap(head_, temp.head_);
    std::swap(size_, temp.size_);

    return *this;
}

ForwardList::~ForwardList(){
    Clear();
}

int32_t ForwardList::Front() const{
    if(head_ == nullptr){
        throw std::out_of_range("empty");
    }

    return head_->value_;
}

size_t ForwardList::Size() const{
    return size_;
}

void ForwardList::PushFront(int32_t value){
    Node* new_node = new Node(value);

    new_node->next_ = head_;
    head_ = new_node;

    size_++;
}

void ForwardList::PopFront(){
    if(head_ == nullptr){
        return;
    }

    Node* temp = head_;
    head_ = head_->next_;
    delete temp;
    size_--;
}

void ForwardList::Remove(int32_t value) {
    Node* current = head_;
    Node* previous = nullptr;

    while (current != nullptr) {
        if (current->value_ == value) {
            Node* temp = current;

            if (previous == nullptr) {
                head_ = current->next_;
            }
            else {
                previous->next_ = current->next_;
            }

            current = current->next_;

            delete temp;
            size_--;
        }
        else {
            previous = current;
            current = current->next_;
        }
    }
}


void ForwardList::Clear() {
    Node* current = head_;

    while (current != nullptr) {
        Node* temp = current;

        current = current->next_;

        delete temp;
    }

    head_ = nullptr;
    size_ = 0;
}


bool ForwardList::FindByValue(int32_t value) {
    Node* current = head_;

    while (current != nullptr) {
        if (current->value_ == value) {
            return true;
        }

        current = current->next_;
    }

    return false;
}


void ForwardList::Print(std::ostream& out) {
    Node* current = head_;

    while (current != nullptr) {
        out << current->value_;

        if (current->next_ != nullptr) {
            out << " ";
        }

        current = current->next_;
    }
}



void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (this == &other || other.head_ == nullptr) {
        return;
    }

    Node* last = other.head_;

    while (last->next_ != nullptr) {
        last = last->next_;
    }

    if (pos.position_ == nullptr) {
        last->next_ = head_;
        head_ = other.head_;
    }
    else {
        last->next_ = pos.position_->next_;
        pos.position_->next_ = other.head_;
    }

    size_ += other.size_;

    other.head_ = nullptr;
    other.size_ = 0;
}


void ForwardList::SpliceAfter(
    ConstIterator pos,
    ForwardList& other,
    ConstIterator it
) {
    Node* previous = it.position_;

    Node* moving = (previous == nullptr)
        ? other.head_
        : previous->next_;

    if (moving == nullptr) {
        return;
    }

    if (this == &other &&
        (pos.position_ == previous || pos.position_ == moving)) {
        return;
    }

    if (previous == nullptr) {
        other.head_ = moving->next_;
    }
    else {
        previous->next_ = moving->next_;
    }

    if (pos.position_ == nullptr) {
        moving->next_ = head_;
        head_ = moving;
    }
    else {
        moving->next_ = pos.position_->next_;
        pos.position_->next_ = moving;
    }

    if (this != &other) {
        size_++;
        other.size_--;
    }
}


void ForwardList::SpliceAfter(
    ConstIterator pos,
    ForwardList& other,
    ConstIterator first,
    ConstIterator last_it
) {
    Node* first_node = (first.position_ == nullptr)
        ? other.head_
        : first.position_->next_;

    if (first_node == nullptr || first_node == last_it.position_) {
        return;
    }

    Node* last = first_node;
    size_t count = 1;

    while (last->next_ != last_it.position_) {
        last = last->next_;

        if (last == nullptr) {
            return;
        }

        count++;
    }

    if (this == &other) {
        if (pos.position_ == first.position_) {
            return;
        }

        Node* current = first_node;

        while (true) {
            if (current == pos.position_) {
                return;
            }

            if (current == last) {
                break;
            }

            current = current->next_;
        }
    }

    if (first.position_ == nullptr) {
        other.head_ = last_it.position_;
    }
    else {
        first.position_->next_ = last_it.position_;
    }

    if (pos.position_ == nullptr) {
        last->next_ = head_;
        head_ = first_node;
    }
    else {
        last->next_ = pos.position_->next_;
        pos.position_->next_ = first_node;
    }

    if (this != &other) {
        size_ += count;
        other.size_ -= count;
    }
}
