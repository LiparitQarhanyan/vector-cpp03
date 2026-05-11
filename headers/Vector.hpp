#ifndef __VECTOR_HPP__
#define __VECTOR_HPP__

#include <iostream>
#include <cstddef>
#include <limits>
#include <cassert>

template <typename T>
class Vector;

template <typename T>
std::ostream& operator<<(std::ostream&, const Vector<T>&);

template <typename T>
class Vector {
    friend std::ostream& operator<< <>(std::ostream&, const Vector<T>&);

    typedef T                 value_type;
    typedef T*                pointer;
    typedef const T*          const_pointer;
    typedef T&                reference;
    typedef const T&          const_reference;
    typedef std::size_t       size_type;
    typedef std::ptrdiff_t    difference_type;

private:
    static const double GROWTH_COEF;

public:
    class const_iterator {
        friend class Vector<T>;
    public:
        const_iterator();
        const_iterator(const const_iterator& other);
        ~const_iterator();

        const_iterator&  operator=(const const_iterator& other);
        const_reference  operator*()  const;
        const T*         operator->() const;
        const_iterator&  operator++();
        const_iterator   operator++(int);
        const_iterator&  operator--();
        const_iterator   operator--(int);
        const_iterator   operator+(const difference_type n) const;
        const_iterator   operator-(const difference_type n) const;
        bool             operator==(const const_iterator& other) const;
        bool             operator!=(const const_iterator& other) const;

    protected:
        const T* getPtr() const;

    private:
        explicit const_iterator(const T* ptr);

    private:
        const T* ptr_;
    };

public:
    class iterator : public const_iterator {
        friend class Vector<T>;
    public:
        iterator();
        iterator(const iterator& other);
        ~iterator();

        reference  operator*()  const;
        T*         operator->() const;
        iterator   operator+(const difference_type n) const;
        iterator   operator-(const difference_type n) const;

    private:
        explicit iterator(T* ptr);
    };

public:
    class const_reverse_iterator {
        friend class Vector<T>;
    public:
        const_reverse_iterator();
        const_reverse_iterator(const const_reverse_iterator& other);
        ~const_reverse_iterator();

        const_reverse_iterator&  operator=(const const_reverse_iterator& other);
        const_reference          operator*()  const;
        const T*                 operator->() const;
        const_reverse_iterator&  operator++();
        const_reverse_iterator   operator++(int);
        const_reverse_iterator&  operator--();
        const_reverse_iterator   operator--(int);
        const_reverse_iterator   operator+(const difference_type n) const;
        const_reverse_iterator   operator-(const difference_type n) const;
        bool                     operator==(const const_reverse_iterator& other) const;
        bool                     operator!=(const const_reverse_iterator& other) const;

    protected:
        const T* getPtr() const;

    private:
        explicit const_reverse_iterator(const T* ptr);

    private:
        const T* ptr_;
    };

public:
    class reverse_iterator : public const_reverse_iterator {
        friend class Vector<T>;
    public:
        reverse_iterator();
        reverse_iterator(const reverse_iterator& other);
        ~reverse_iterator();

        reference  operator*()  const;
        T*         operator->() const;
        reverse_iterator   operator+(const difference_type n) const;
        reverse_iterator   operator-(const difference_type n) const;

    private:
        explicit reverse_iterator(T* ptr);
    };

public:
    explicit Vector(const size_type size = 0,
                    const_reference initialValue = value_type());
    Vector(const_iterator first, const_iterator last);
    Vector(const Vector<T>& other);
    ~Vector();

    Vector<T>& operator=(const Vector<T>& other);
    bool       operator==(const Vector<T>& other) const;

private:
    void copyElements(const Vector<T>& other);

public:
    reference       operator[](const size_type index);
    const_reference operator[](const size_type index) const;

    reference       at(const size_type index);
    const_reference at(const size_type index) const;

    iterator       begin();
    const_iterator begin() const;
    iterator       end();
    const_iterator end()   const;

    reverse_iterator       rbegin();
    const_reverse_iterator rbegin() const;
    reverse_iterator       rend();
    const_reverse_iterator rend()   const;

    void pushBack(const_reference value);
    void popBack();
    void insert(iterator pos, const_reference value);
    void erase(iterator pos);
    void reserve(const size_type n);
    void resize(const size_type n, const_reference value = value_type());
    void clear();

    size_type size()     const;
    size_type capacity() const;
    size_type maxSize()  const;
    bool      empty()    const;

private:
    T* begin_;
    T* end_;
    T* cap_;
};

#include "../templates/Vector.cpp"

#endif //__VECTOR_HPP__
