#include <cstdlib>
#include <new>
#include <limits>
#include "headers/Vector.hpp"

template <typename T>
const double Vector<T>::GROWTH_COEF = 2.0;

template <typename T>
std::ostream& operator<<(std::ostream& output, const Vector<T>& vec)
{
    T* current = vec.begin_;
    while (vec.end_ > current) {
        output << *current;
        if (vec.end_ - 1 > current) {
            output << ' ';
        }
        ++current;
    }
    return output;
}

///=============CONST_ITERATOR=================

template <typename T>
Vector<T>::const_iterator::const_iterator()
    : ptr_(NULL)
{}

template <typename T>
Vector<T>::const_iterator::const_iterator(const const_iterator& other)
    : ptr_(other.ptr_)
{}

template <typename T>
Vector<T>::const_iterator::~const_iterator()
{}

template <typename T>
typename Vector<T>::const_iterator&
Vector<T>::const_iterator::operator=(const const_iterator& other)
{
    if (this != &other) {
        ptr_ = other.ptr_;
    }
    return *this;
}

template <typename T>
typename Vector<T>::const_reference
Vector<T>::const_iterator::operator*() const
{
    return *ptr_;
}

template <typename T>
const T*
Vector<T>::const_iterator::operator->() const
{
    return ptr_;
}

template <typename T>
typename Vector<T>::const_iterator&
Vector<T>::const_iterator::operator++()
{
    ++ptr_;
    return *this;
}

template <typename T>
typename Vector<T>::const_iterator
Vector<T>::const_iterator::operator++(int)
{
    const_iterator tmp(*this);
    ++ptr_;
    return tmp;
}

template <typename T>
typename Vector<T>::const_iterator&
Vector<T>::const_iterator::operator--()
{
    --ptr_;
    return *this;
}

template <typename T>
typename Vector<T>::const_iterator
Vector<T>::const_iterator::operator--(int)
{
    const_iterator tmp(*this);
    --ptr_;
    return tmp;
}

template <typename T>
typename Vector<T>::const_iterator
Vector<T>::const_iterator::operator+(const typename Vector<T>::difference_type n) const
{
    return const_iterator(ptr_ + n);
}

template <typename T>
typename Vector<T>::const_iterator
Vector<T>::const_iterator::operator-(const typename Vector<T>::difference_type n) const
{
    return const_iterator(ptr_ - n);
}

template <typename T>
bool Vector<T>::const_iterator::operator==(const const_iterator& other) const
{
    return ptr_ == other.ptr_;
}

template <typename T>
bool Vector<T>::const_iterator::operator!=(const const_iterator& other) const
{
    return ptr_ != other.ptr_;
}

template <typename T>
const T*
Vector<T>::const_iterator::getPtr() const
{
    return ptr_;
}

template <typename T>
Vector<T>::const_iterator::const_iterator(const T* ptr)
    : ptr_(ptr)
{}

///=============ITERATOR=================

template <typename T>
Vector<T>::iterator::iterator()
    : const_iterator()
{}

template <typename T>
Vector<T>::iterator::iterator(const iterator& other)
    : const_iterator(other)
{}

template <typename T>
Vector<T>::iterator::~iterator()
{}

template <typename T>
typename Vector<T>::reference
Vector<T>::iterator::operator*() const
{
    return *const_cast<T*>(this->getPtr());
}

template <typename T>
T*
Vector<T>::iterator::operator->() const
{
    return const_cast<T*>(this->getPtr());
}

template <typename T>
typename Vector<T>::iterator
Vector<T>::iterator::operator+(const typename Vector<T>::difference_type n) const
{
    return iterator(const_cast<T*>(this->getPtr() + n));
}

template <typename T>
typename Vector<T>::iterator
Vector<T>::iterator::operator-(const typename Vector<T>::difference_type n) const
{
    return iterator(const_cast<T*>(this->getPtr() - n));
}

template <typename T>
Vector<T>::iterator::iterator(T* ptr)
    : const_iterator(ptr)
{}

///=============CONST_REVERSE_ITERATOR=================

template <typename T>
Vector<T>::const_reverse_iterator::const_reverse_iterator()
    : ptr_(NULL)
{}

template <typename T>
Vector<T>::const_reverse_iterator::const_reverse_iterator(const const_reverse_iterator& other)
    : ptr_(other.ptr_)
{}

template <typename T>
Vector<T>::const_reverse_iterator::~const_reverse_iterator()
{}

template <typename T>
typename Vector<T>::const_reverse_iterator&
Vector<T>::const_reverse_iterator::operator=(const const_reverse_iterator& other)
{
    if (this != &other) {
        ptr_ = other.ptr_;
    }
    return *this;
}

template <typename T>
typename Vector<T>::const_reference
Vector<T>::const_reverse_iterator::operator*() const
{
    const T* tmp = ptr_;
    --tmp;
    return *tmp;
}

template <typename T>
const T*
Vector<T>::const_reverse_iterator::operator->() const
{
    return ptr_ - 1;
}

template <typename T>
typename Vector<T>::const_reverse_iterator&
Vector<T>::const_reverse_iterator::operator++()
{
    --ptr_;
    return *this;
}

template <typename T>
typename Vector<T>::const_reverse_iterator
Vector<T>::const_reverse_iterator::operator++(int)
{
    const_reverse_iterator tmp(*this);
    --ptr_;
    return tmp;
}

template <typename T>
typename Vector<T>::const_reverse_iterator&
Vector<T>::const_reverse_iterator::operator--()
{
    ++ptr_;
    return *this;
}

template <typename T>
typename Vector<T>::const_reverse_iterator
Vector<T>::const_reverse_iterator::operator--(int)
{
    const_reverse_iterator tmp(*this);
    ++ptr_;
    return tmp;
}

template <typename T>
typename Vector<T>::const_reverse_iterator
Vector<T>::const_reverse_iterator::operator+(const typename Vector<T>::difference_type n) const
{
    return const_reverse_iterator(ptr_ - n);
}

template <typename T>
typename Vector<T>::const_reverse_iterator
Vector<T>::const_reverse_iterator::operator-(const typename Vector<T>::difference_type n) const
{
    return const_reverse_iterator(ptr_ + n);
}

template <typename T>
bool Vector<T>::const_reverse_iterator::operator==(const const_reverse_iterator& other) const
{
    return ptr_ == other.ptr_;
}

template <typename T>
bool Vector<T>::const_reverse_iterator::operator!=(const const_reverse_iterator& other) const
{
    return ptr_ != other.ptr_;
}

template <typename T>
const T*
Vector<T>::const_reverse_iterator::getPtr() const
{
    return ptr_;
}

template <typename T>
Vector<T>::const_reverse_iterator::const_reverse_iterator(const T* ptr)
    : ptr_(ptr)
{}

///=============REVERSE_ITERATOR=================

template <typename T>
Vector<T>::reverse_iterator::reverse_iterator()
    : const_reverse_iterator()
{}

template <typename T>
Vector<T>::reverse_iterator::reverse_iterator(const reverse_iterator& other)
    : const_reverse_iterator(other)
{}

template <typename T>
Vector<T>::reverse_iterator::~reverse_iterator()
{}

template <typename T>
typename Vector<T>::reference
Vector<T>::reverse_iterator::operator*() const
{
    return *const_cast<T*>(this->getPtr() - 1);
}

template <typename T>
T*
Vector<T>::reverse_iterator::operator->() const
{
    return const_cast<T*>(this->getPtr() - 1);
}

template <typename T>
typename Vector<T>::reverse_iterator
Vector<T>::reverse_iterator::operator+(const typename Vector<T>::difference_type n) const
{
    return reverse_iterator(const_cast<T*>(this->getPtr() - n));
}

template <typename T>
typename Vector<T>::reverse_iterator
Vector<T>::reverse_iterator::operator-(const typename Vector<T>::difference_type n) const
{
    return reverse_iterator(const_cast<T*>(this->getPtr() + n));
}

template <typename T>
Vector<T>::reverse_iterator::reverse_iterator(T* ptr)
    : const_reverse_iterator(ptr)
{}

///=============VECTOR=================

template <typename T>
Vector<T>::Vector(const typename Vector<T>::size_type size,
                  const typename Vector<T>::const_reference initialValue)
    : begin_(NULL),
      end_(NULL),
      cap_(NULL)
{
    if (0 < size) {
        resize(size, initialValue);
    }
}

template <typename T>
Vector<T>::Vector(const typename Vector<T>::const_iterator first,
                  const typename Vector<T>::const_iterator last)
    : begin_(NULL),
      end_(NULL),
      cap_(NULL)
{
    const typename Vector<T>::size_type count =
        static_cast<typename Vector<T>::size_type>(last.getPtr() - first.getPtr());
    if (0 < count) {
        begin_ = static_cast<T*>(::operator new(count * sizeof(T)));
        cap_ = begin_ + count;
        end_ = begin_;
        typename Vector<T>::size_type index = 0;
        while (count > index) {
            new (end_) T(*(first.getPtr() + index));
            ++end_;
            ++index;
        }
    }
}

template <typename T>
Vector<T>::Vector(const Vector<T>& other)
    : begin_(NULL),
      end_(NULL),
      cap_(NULL)
{
    const typename Vector<T>::size_type otherSize = other.size();
    if (0 < otherSize) {
        begin_ = static_cast<T*>(::operator new(otherSize * sizeof(T)));
        cap_ = begin_ + otherSize;
        end_ = begin_;
        copyElements(other);
    }
}

template <typename T>
Vector<T>::~Vector()
{
    clear();
    ::operator delete(begin_);
    begin_ = NULL;
    end_ = NULL;
    cap_ = NULL;
}

template <typename T>
Vector<T>& Vector<T>::operator=(const Vector<T>& other)
{
    if (this == &other) {
        return *this;
    }
    if (other.size() > capacity()) {
        clear();
        ::operator delete(begin_);
        begin_ = static_cast<T*>(::operator new(other.size() * sizeof(T)));
        cap_ = begin_ + other.size();
        end_ = begin_;
    } else {
        clear();
    }
    copyElements(other);
    return *this;
}

template <typename T>
bool Vector<T>::operator==(const Vector<T>& other) const
{
    if (this == &other) {
        return true;
    }
    if (size() != other.size()) {
        return false;
    }
    const typename Vector<T>::size_type currentSize = size();
    typename Vector<T>::size_type index = 0;
    while (currentSize > index) {
        if (!(begin_[index] == other.begin_[index])) {
            return false;
        }
        ++index;
    }
    return true;
}

template <typename T>
void Vector<T>::copyElements(const Vector<T>& other)
{
    const typename Vector<T>::size_type otherSize = other.size();
    typename Vector<T>::size_type index = 0;
    while (otherSize > index) {
        new (end_) T(other.begin_[index]);
        ++end_;
        ++index;
    }
}

template <typename T>
typename Vector<T>::reference
Vector<T>::operator[](const typename Vector<T>::size_type index)
{
    assert(index < size());
    return begin_[index];
}

template <typename T>
typename Vector<T>::const_reference
Vector<T>::operator[](const typename Vector<T>::size_type index) const
{
    assert(index < size());
    return begin_[index];
}

template <typename T>
typename Vector<T>::reference
Vector<T>::at(const typename Vector<T>::size_type index)
{
    assert(index < size());
    return begin_[index];
}

template <typename T>
typename Vector<T>::const_reference
Vector<T>::at(const typename Vector<T>::size_type index) const
{
    assert(index < size());
    return begin_[index];
}

template <typename T>
typename Vector<T>::iterator
Vector<T>::begin()
{
    return iterator(begin_);
}

template <typename T>
typename Vector<T>::const_iterator
Vector<T>::begin() const
{
    return const_iterator(begin_);
}

template <typename T>
typename Vector<T>::iterator
Vector<T>::end()
{
    return iterator(end_);
}

template <typename T>
typename Vector<T>::const_iterator
Vector<T>::end() const
{
    return const_iterator(end_);
}

template <typename T>
typename Vector<T>::reverse_iterator
Vector<T>::rbegin()
{
    return reverse_iterator(end_);
}

template <typename T>
typename Vector<T>::const_reverse_iterator
Vector<T>::rbegin() const
{
    return const_reverse_iterator(end_);
}

template <typename T>
typename Vector<T>::reverse_iterator
Vector<T>::rend()
{
    return reverse_iterator(begin_);
}

template <typename T>
typename Vector<T>::const_reverse_iterator
Vector<T>::rend() const
{
    return const_reverse_iterator(begin_);
}

template <typename T>
void Vector<T>::pushBack(const typename Vector<T>::const_reference value)
{
    if (end_ == cap_) {
        const typename Vector<T>::size_type currentCapacity = capacity();
        const typename Vector<T>::size_type newCapacity = (0 == currentCapacity)
            ? 1
            : static_cast<typename Vector<T>::size_type>(currentCapacity * GROWTH_COEF);
        reserve(newCapacity);
    }
    new (end_) T(value);
    ++end_;
}

template <typename T>
void Vector<T>::popBack()
{
    assert(end_ != begin_);
    --end_;
    end_->~T();
}

template <typename T>
void Vector<T>::insert(typename Vector<T>::iterator pos,
                       const typename Vector<T>::const_reference value)
{
    const typename Vector<T>::size_type index =
        static_cast<typename Vector<T>::size_type>(pos.getPtr() - begin_);
    if (end_ == cap_) {
        const typename Vector<T>::size_type currentCapacity = capacity();
        const typename Vector<T>::size_type newCapacity = (0 == currentCapacity)
            ? 1
            : static_cast<typename Vector<T>::size_type>(currentCapacity * GROWTH_COEF);
        reserve(newCapacity);
    }
    T* const target = begin_ + index;
    new (end_) T(*(end_ - 1));
    ++end_;
    T* current = end_ - 2;
    while (current > target) {
        *current = *(current - 1);
        --current;
    }
    *target = value;
}

template <typename T>
void Vector<T>::erase(typename Vector<T>::iterator pos)
{
    T* const target = const_cast<T*>(pos.getPtr());
    assert(target >= begin_);
    assert(target < end_);
    target->~T();
    T* current = target;
    while (end_ - 1 > current) {
        new (current) T(*(current + 1));
        (current + 1)->~T();
        ++current;
    }
    --end_;
}

template <typename T>
void Vector<T>::reserve(const typename Vector<T>::size_type n)
{
    if (n <= capacity()) {
        return;
    }
    T* newBegin = static_cast<T*>(::operator new(n * sizeof(T)));
    const typename Vector<T>::size_type currentSize = size();
    typename Vector<T>::size_type index = 0;
    while (currentSize > index) {
        new (newBegin + index) T(begin_[index]);
        begin_[index].~T();
        ++index;
    }
    ::operator delete(begin_);
    begin_ = newBegin;
    end_ = begin_ + currentSize;
    cap_ = begin_ + n;
}

template <typename T>
void Vector<T>::resize(const typename Vector<T>::size_type n,
                       const typename Vector<T>::const_reference value)
{
    if (n < size()) {
        T* const target = begin_ + n;
        while (end_ > target) {
            --end_;
            end_->~T();
        }
        return;
    }
    if (n > capacity()) {
        reserve(n);
    }
    while (size() < n) {
        new (end_) T(value);
        ++end_;
    }
}

template <typename T>
void Vector<T>::clear()
{
    while (end_ > begin_) {
        --end_;
        end_->~T();
    }
}

template <typename T>
typename Vector<T>::size_type Vector<T>::size() const
{
    return static_cast<typename Vector<T>::size_type>(end_ - begin_);
}

template <typename T>
typename Vector<T>::size_type Vector<T>::capacity() const
{
    return static_cast<typename Vector<T>::size_type>(cap_ - begin_);
}

template <typename T>
typename Vector<T>::size_type Vector<T>::maxSize() const
{
    return std::numeric_limits<typename Vector<T>::size_type>::max() / sizeof(T);
}

template <typename T>
bool Vector<T>::empty() const
{
    return begin_ == end_;
}
