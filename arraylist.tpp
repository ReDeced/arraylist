#include "arraylist.hpp"

template <typename T>
ArrayList<T>::ArrayList() : value(), next(nullptr) {}

template <typename T>
ArrayList<T>::ArrayList(const T& val, ArrayList<T>* nextNode) : value(val), next(nextNode) {}

template <typename T>
ArrayList<T>::ArrayList(std::initializer_list<T> init) : value(), next(nullptr) {
    ArrayList<T>* current = this;
    for (const T& val : init) {
        current->next = new ArrayList<T>(val, nullptr);
        current = current->next;
    }
}

template <typename T>
size_t ArrayList<T>::size() const {
    size_t count = 0;
    const ArrayList<T>* current = next;
    while (current != nullptr) {
        ++count;
        current = current->next;
    }
    return count;
}

template <typename T>
void ArrayList<T>::append(const T& val) {
    ArrayList<T>* current = this;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = new ArrayList<T>(val, nullptr);
}

template <typename T>
void ArrayList<T>::insert(const T& val, size_t index) {
    ArrayList<T>* prev = this;
    size_t i = 0;
    while (i < index && prev->next != nullptr) {
        prev = prev->next;
        ++i;
    }
    if (i != index) {
        throw std::out_of_range("Index out of range");
    }
    ArrayList<T>* newNode = new ArrayList<T>(val, prev->next);
    prev->next = newNode;
}

template <typename T>
void ArrayList<T>::remove(size_t index) {
    ArrayList<T>* prev = this;
    size_t i = 0;
    while (i < index && prev->next != nullptr) {
        prev = prev->next;
        ++i;
    }
    if (i != index || prev->next == nullptr) {
        throw std::out_of_range("Index out of range");
    }
    ArrayList<T>* temp = prev->next;
    prev->next = temp->next;
    temp->next = nullptr; // отсоединяем перед delete, чтобы избежать каскадного удаления
    delete temp;
}

template <typename T>
void ArrayList<T>::empty() {
    ArrayList<T>* current = next;
    while (current != nullptr) {
        ArrayList<T>* temp = current;
        current = current->next;
        temp->next = nullptr; // предотвращаем рекурсивное удаление в деструкторе temp
        delete temp;
    }
    next = nullptr;
}

template <typename T>
T& ArrayList<T>::operator[](size_t index) {
    ArrayList<T>* current = next;
    size_t i = 0;
    while (current != nullptr && i < index) {
        current = current->next;
        ++i;
    }
    if (current == nullptr) {
        throw std::out_of_range("Index out of range");
    }
    return current->value;
}

template <typename T>
const T& ArrayList<T>::operator[](size_t index) const {
    const ArrayList<T>* current = next;
    size_t i = 0;
    while (current != nullptr && i < index) {
        current = current->next;
        ++i;
    }
    if (current == nullptr) {
        throw std::out_of_range("Index out of range");
    }
    return current->value;
}

template <typename T>
typename ArrayList<T>::iterator ArrayList<T>::begin() {
    return iterator(next);
}

template <typename T>
typename ArrayList<T>::iterator ArrayList<T>::end() {
    return iterator(nullptr);
}

template <typename T>
typename ArrayList<T>::const_iterator ArrayList<T>::begin() const {
    return const_iterator(next);
}

template <typename T>
typename ArrayList<T>::const_iterator ArrayList<T>::end() const {
    return const_iterator(nullptr);
}

template <typename T>
typename ArrayList<T>::const_iterator ArrayList<T>::cbegin() const {
    return begin();
}

template <typename T>
typename ArrayList<T>::const_iterator ArrayList<T>::cend() const {
    return end();
}

// реализации iterator
template <typename T>
ArrayList<T>::iterator::iterator(ArrayList<T>* ptr) : node(ptr) {}

template <typename T>
typename ArrayList<T>::iterator::reference ArrayList<T>::iterator::operator*() const {
    return node->value;
}

template <typename T>
typename ArrayList<T>::iterator::pointer ArrayList<T>::iterator::operator->() const {
    return &node->value;
}

template <typename T>
typename ArrayList<T>::iterator& ArrayList<T>::iterator::operator++() {
    if (node) node = node->next;
    return *this;
}

template <typename T>
typename ArrayList<T>::iterator ArrayList<T>::iterator::operator++(int) {
    iterator tmp(*this);
    ++(*this);
    return tmp;
}

template <typename T>
bool ArrayList<T>::iterator::operator==(const iterator& other) const { return node == other.node; }

template <typename T>
bool ArrayList<T>::iterator::operator!=(const iterator& other) const { return node != other.node; }

// реализации const_iterator
template <typename T>
ArrayList<T>::const_iterator::const_iterator(const ArrayList<T>* ptr) : node(ptr) {}

template <typename T>
typename ArrayList<T>::const_iterator::reference ArrayList<T>::const_iterator::operator*() const {
    return node->value;
}

template <typename T>
typename ArrayList<T>::const_iterator::pointer ArrayList<T>::const_iterator::operator->() const {
    return &node->value;
}

template <typename T>
typename ArrayList<T>::const_iterator& ArrayList<T>::const_iterator::operator++() {
    if (node) node = node->next;
    return *this;
}

template <typename T>
typename ArrayList<T>::const_iterator ArrayList<T>::const_iterator::operator++(int) {
    const_iterator tmp(*this);
    ++(*this);
    return tmp;
}

template <typename T>
bool ArrayList<T>::const_iterator::operator==(const const_iterator& other) const { return node == other.node; }

template <typename T>
bool ArrayList<T>::const_iterator::operator!=(const const_iterator& other) const { return node != other.node; }

template <typename T>
ArrayList<T>::~ArrayList() {
    ArrayList<T>* current = next;
    while (current != nullptr) {
        ArrayList<T>* temp = current;
        current = current->next;
        temp->next = nullptr; // отсоединяем, чтобы вложенные деструкторы не удаляли цепочку
        delete temp;
    }
}
