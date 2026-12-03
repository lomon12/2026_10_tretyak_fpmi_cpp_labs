#pragma once
#include <ostream>
#include <iostream>
#include <cstddef>
#include <initializer_list>

class Vector {
    public:

    Vector();
    explicit Vector(size_t size);
    Vector(std::initializer_list<int> list);
    Vector(const Vector& other);
    Vector& operator=(const Vector& other);
    ~Vector();

    void Swap (Vector& other) noexcept;
    int& operator[](size_t index);
    const int& operator[](size_t index) const;
    int& At(size_t index);
    const int& At(size_t index) const;
    size_t Size() const noexcept;
    size_t Capacity() const noexcept;

    void PushBack(int value);
    void PopBack();
    void Clear() noexcept;
    void Reserve(size_t new_capacity);

    private:
    int* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;

};

std::ostream& operator<<(std::ostream& out, const Vector& Vector);