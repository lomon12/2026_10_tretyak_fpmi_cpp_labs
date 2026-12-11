#include "vector_impl.h"
#include <algorithm>
#include <utility>


Vector::Vector() = default;

Vector::Vector(size_t size) : data_(nullptr), size_(size), capacity_(size) {
    if (size_ > 0) {
        data_ = new int[size_](); 
    }
}
Vector::Vector(std::initializer_list<int> list) 
    : data_(nullptr), size_(list.size()), capacity_(list.size()) {
    if (size_ > 0) {
        data_ = new int[size_];
        std::copy(list.begin(), list.end(), data_); 
    }
}
Vector::Vector(const Vector& other) 
    : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ > 0) {
        data_ = new int[capacity_]; 
        if (size_ > 0) {
            std::copy(other.data_, other.data_ + size_, data_); 
        }
    }
}

Vector& Vector::operator=(const Vector& other){
    if(this != &other){
        Vector temp(other);
        Swap(temp);
    }
    return *this;
}

Vector::~Vector(){
    delete[] data_;
}

void Vector::Swap(Vector& other) noexcept{
std::swap(data_, other.data_);
std::swap(size_, other.size_);
std::swap(capacity_, other.capacity_);
}

int& Vector::operator[](size_t index){
    return data_[index];    
}

const int& Vector::operator[](size_t index) const{
    return data_[index];
}

int& Vector::At(size_t index){
    if(index >= size_){
        throw std::out_of_range("index is out of range");
    }
    return data_[index];
}

const int& Vector::At(size_t index) const{
    if(index >= size_){
        throw std::out_of_range("index is out of range");
    }
    return data_[index];
}

size_t Vector::Size() const noexcept{
    return size_;
}


size_t Vector::Capacity() const noexcept{
    return capacity_;
}

void Vector::PushBack(int value){
    if(size_ == capacity_){
        size_t new_capacity;
        if(capacity_ == 0){
            new_capacity = 1;
        }else
        {
            new_capacity = 2* capacity_;
        }
        Reserve(new_capacity);
    }

    data_[size_] = value;
    size_++;
};

void Vector::PopBack(){
    if(size_ > 0){
        --size_;
    }
}

void Vector::Clear() noexcept{
    size_ = 0;
}

void Vector::Reserve(size_t new_capacity){
    if(new_capacity <= capacity_){
        return;
    }

    int* new_data = new int[new_capacity];
    if(size_ > 0){
        std::copy(data_, data_ + size_, new_data);
    }
    delete[] data_;

    data_ = new_data;
    capacity_ = new_capacity;
};

std::ostream& operator<<(std::ostream& out, const Vector& vector){
    out << '[';
    for(int i = 0; i < vector.Size(); i++){
        if(i > 0){
            out << ", ";
        }
        out << vector[i];
    }
    out << ']';
    return out;
}


