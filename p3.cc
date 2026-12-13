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
    T* mElements;
    size_type mSize;

public:
    Dynarray() : mElements{nullptr}, mSize{0} {}

    explicit Dynarray(size_type n) : mElements{new T[n]{}}, mSize{n} {}

    Dynarray(size_type n, const_reference x) : mElements{new T[n]}, mSize{n} {
        for (size_type i = 0; i < n; ++i)
            mElements[i] = x;
    }

    template <typename ForwardIter,
              typename = std::enable_if_t<std::is_base_of_v<
                  std::forward_iterator_tag,
                  typename std::iterator_traits<ForwardIter>::iterator_category>>>
    Dynarray(ForwardIter begin, ForwardIter end)
        : mElements{nullptr},
          mSize{static_cast<size_type>(std::distance(begin, end))} {
        mElements = new T[mSize];
        size_type i = 0;
        for (auto it = begin; it != end; ++it, ++i)
            mElements[i] = *it;
    }

    Dynarray(const Dynarray& other) : mElements{new T[other.mSize]}, mSize{other.mSize} {
        for (size_type i = 0; i < mSize; ++i)
            mElements[i] = other.mElements[i];
    }

    Dynarray& operator=(const Dynarray& other) {
        if (this != &other) {
            delete[] mElements;
            mSize = other.mSize;
            mElements = new T[mSize];
            for (size_type i = 0; i < mSize; ++i)
                mElements[i] = other.mElements[i];
        }
        return *this;
    }

    Dynarray(Dynarray&& other) noexcept : mElements{other.mElements}, mSize{other.mSize} {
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
        for (size_type i = 0; i < mSize; ++i)
            mElements[i] = value;
    }
    void swap(Dynarray& other) noexcept {
        std::swap(mElements, other.mElements);
        std::swap(mSize, other.mSize);
    }
};

template <typename T>
bool operator==(const Dynarray<T>& lhs, const Dynarray<T>& rhs) {
    if (lhs.size() != rhs.size()) return false;
    for (std::size_t i = 0; i < lhs.size(); ++i)
        if (!(lhs[i] == rhs[i])) return false;
    return true;
}

template <typename T>
bool operator!=(const Dynarray<T>& lhs, const Dynarray<T>& rhs) {
    return !(lhs == rhs);
}

template <typename T>
bool operator<(const Dynarray<T>& lhs, const Dynarray<T>& rhs) {
    std::size_t minSize = std::min(lhs.size(), rhs.size());
    for (std::size_t i = 0; i < minSize; ++i) {
        if (lhs[i] < rhs[i]) return true;
        if (rhs[i] < lhs[i]) return false;
    }
    return lhs.size() < rhs.size();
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