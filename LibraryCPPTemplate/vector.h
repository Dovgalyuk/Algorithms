#ifndef VECTOR_TEMPLATE_H
#define VECTOR_TEMPLATE_H

#include <algorithm>
#include <cstddef>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

using namespace std;

template <typename Data>
class Vector {
   public:
    Vector() = default;

    explicit Vector(size_t size) : data_(make_unique<Data[]>(size)), size_(size), capacity_(size) {}

    Vector(const Vector& other) : Vector(other.size_) {
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    Vector(Vector&& other) noexcept { Swap(other); }

    Vector& operator=(Vector other) noexcept {
        Swap(other);
        return *this;
    }

    const Data& get(size_t index) const {
        CheckIndex(index);
        return data_[index];
    }

    Data& get(size_t index) {
        CheckIndex(index);
        return data_[index];
    }

    void set(size_t index, const Data& value) { get(index) = value; }

    size_t size() const { return size_; }

    void resize(size_t new_size) {
        if (new_size > capacity_) {
            const size_t capacity = capacity_ > numeric_limits<size_t>::max() / 2 ? new_size : max(new_size, capacity_ * 2);
            auto data = make_unique<Data[]>(capacity);
            for (size_t i = 0; i < size_; ++i) {
                data[i] = std::move(data_[i]);
            }
            data_ = std::move(data);
            capacity_ = capacity;
        }
        for (size_t i = new_size; i < size_; ++i) {
            data_[i] = Data{};
        }
        size_ = new_size;
    }

    void Erase(size_t index) {
        CheckIndex(index);
        for (size_t i = index + 1; i < size_; ++i) {
            data_[i - 1] = std::move(data_[i]);
        }
        resize(size_ - 1);
    }

   private:
    void CheckIndex(size_t index) const {
        if (index >= size_) {
            throw out_of_range("Invalid vector index");
        }
    }

    void Swap(Vector& other) noexcept {
        swap(data_, other.data_);
        swap(size_, other.size_);
        swap(capacity_, other.capacity_);
    }

    unique_ptr<Data[]> data_;
    size_t size_ = 0;
    size_t capacity_ = 0;
};

#endif
