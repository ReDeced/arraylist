#pragma once

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <stdexcept>


template <typename T>
class ArrayList {
  protected:
    T value;
    ArrayList<T>* next;
    ArrayList(const T& val, ArrayList<T>* nextNode);

  public:
    class iterator {
      public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        iterator(ArrayList<T>* ptr = nullptr);

        reference operator*() const;
        pointer operator->() const;

        iterator& operator++();
        iterator operator++(int);

        bool operator==(const iterator& other) const;
        bool operator!=(const iterator& other) const;

      private:
        ArrayList<T>* node;
    };

    class const_iterator {
      public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        const_iterator(const ArrayList<T>* ptr = nullptr);

        reference operator*() const;
        pointer operator->() const;

        const_iterator& operator++();
        const_iterator operator++(int);

        bool operator==(const const_iterator& other) const;
        bool operator!=(const const_iterator& other) const;

      private:
        const ArrayList<T>* node;
    };

    ArrayList();
    ArrayList(std::initializer_list<T> init);

    size_t size() const;
    void append(const T& val);
    void insert(const T& val, size_t index);
    void remove(size_t index);
    void empty();

    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;
    const_iterator cbegin() const;
    const_iterator cend() const;

    T& operator[](size_t index);
    const T& operator[](size_t index) const;

    ~ArrayList();
};

#include "arraylist.tpp"
