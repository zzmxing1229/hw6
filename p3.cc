#ifndef DYNARRAY_HPP
#define DYNARRAY_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <memory>
#include <type_traits>
#include <utility>

template <typename T>
class Dynarray {
    static_assert(!std::is_reference_v<T>, "T cannot be a reference type");
    static_assert(!std::is_const_v<T> && !std::is_volatile_v<T>,
                  "T cannot be const or volatile");

public:
    using value_type = T;
    using pointer = T*;
    using reference = T&;
    using const_pointer = const T*;
    using const_reference = const T&;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using iterator = T*;
    using const_iterator = const T*;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

private:
    size_type mSize;
    T* mElements;

    template <typename ForwardIter>
    static T* copyFromIter(ForwardIter begin, ForwardIter end, size_type n) {
        T* ptr = new T[n];
        std::copy(begin, end, ptr);
        return ptr;
    }

public:
    Dynarray() : mSize{0}, mElements{nullptr} {}

    explicit Dynarray(size_type n) : mSize{n}, mElements{new T[n]{}} {}

    Dynarray(size_type n, const_reference x) : mSize{n}, mElements{new T[n]} {
        std::fill(mElements, mElements + n, x);
    }

    template <typename ForwardIter,
              typename = std::enable_if_t<std::is_base_of_v<
                  std::forward_iterator_tag,
                  typename std::iterator_traits<ForwardIter>::iterator_category>>>
    Dynarray(ForwardIter begin, ForwardIter end)
        : mSize{static_cast<size_type>(std::distance(begin, end))},
          mElements{copyFromIter(begin, end, mSize)} {}

    Dynarray(const Dynarray& other) : mSize{other.mSize}, mElements{new T[other.mSize]} {
        std::copy(other.mElements, other.mElements + mSize, mElements);
    }

    Dynarray& operator=(const Dynarray& other) {
        if (this != &other) {
            delete[] mElements;
            mSize = other.mSize;
            mElements = new T[mSize];
            std::copy(other.mElements, other.mElements + mSize, mElements);
        }
        return *this;
    }

    Dynarray(Dynarray&& other) noexcept : mSize{other.mSize}, mElements{other.mElements} {
        other.mElements = nullptr;
        other.mSize = 0;
    }

    Dynarray& operator=(Dynarray&& other) noexcept {
        if (this != &other) {
            delete[] mElements;
            mElements = other.mElements;
            mSize = other.mSize;
            other.mElements = nullptr;
            other.mSize = 0;
        }
        return *this;
    }

    ~Dynarray() {
        delete[] mElements;
    }

    iterator begin() { return mElements; }
    const_iterator begin() const { return mElements; }
    iterator end() { return mElements + mSize; }
    const_iterator end() const { return mElements + mSize; }
    const_iterator cbegin() const { return mElements; }
    const_iterator cend() const { return mElements + mSize; }
    reverse_iterator rbegin() { return reverse_iterator(end()); }
    const_reverse_iterator rbegin() const { return const_reverse_iterator(cend()); }
    reverse_iterator rend() { return reverse_iterator(begin()); }
    const_reverse_iterator rend() const { return const_reverse_iterator(cbegin()); }
    const_reverse_iterator crbegin() const { return const_reverse_iterator(cend()); }
    const_reverse_iterator crend() const { return const_reverse_iterator(cbegin()); }

    size_type size() const { return mSize; }
    bool empty() const { return mSize == 0; }

    reference operator[](size_type index) { return mElements[index]; }
    const_reference operator[](size_type index) const { return mElements[index]; }
    reference at(size_type index) {
        assert(index < mSize);
        return mElements[index];
    }
    const_reference at(size_type index) const {
        assert(index < mSize);
        return mElements[index];
    }
    reference front() { return mElements[0]; }
    const_reference front() const { return mElements[0]; }
    reference back() { return mElements[mSize - 1]; }
    const_reference back() const { return mElements[mSize - 1]; }
    pointer data() { return mElements; }
    const_pointer data() const { return mElements; }

    void fill(const_reference value) {
        std::fill(mElements, mElements + mSize, value);
    }
    void swap(Dynarray& other) noexcept {
        std::swap(mElements, other.mElements);
        std::swap(mSize, other.mSize);
    }
};

template <typename T>
bool operator==(const Dynarray<T>& lhs, const Dynarray<T>& rhs) {
    return lhs.size() == rhs.size() && std::equal(lhs.begin(), lhs.end(), rhs.begin());
}

template <typename T>
bool operator!=(const Dynarray<T>& lhs, const Dynarray<T>& rhs) {
    return !(lhs == rhs);
}

template <typename T>
bool operator<(const Dynarray<T>& lhs, const Dynarray<T>& rhs) {
    return std::lexicographical_compare(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
}

template <typename T>
bool operator<=(const Dynarray<T>& lhs, const Dynarray<T>& rhs) {
    return !(rhs < lhs);
}

template <typename T>
bool operator>(const Dynarray<T>& lhs, const Dynarray<T>& rhs) {
    return rhs < lhs;
}

template <typename T>
bool operator>=(const Dynarray<T>& lhs, const Dynarray<T>& rhs) {
    return !(lhs < rhs);
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const Dynarray<T>& arr) {
    os << "{";
    for (std::size_t i = 0; i < arr.size(); ++i) {
        if (i > 0) os << ", ";
        os << arr[i];
    }
    os << "}";
    return os;
}

template <typename ForwardIter>
Dynarray(ForwardIter, ForwardIter)
    -> Dynarray<typename std::iterator_traits<ForwardIter>::value_type>;

#endif // DYNARRAY_HPP