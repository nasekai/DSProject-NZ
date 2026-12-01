
#ifndef DYNAMICARRAY_DYNAMICARRAY_H
#define DYNAMICARRAY_DYNAMICARRAY_H

#include <iostream>

using namespace std;

template<class T>
class DynamicArray {
public:
    DynamicArray() {      // We added a default constructor so you can do DynamicArray<DynamicArray<T>> and so dummy can be created with the default constructor
        int size = 1;
        els = new T[size];
        capacity = size; 
    }
    DynamicArray(int size) {
        if (size <= 0) size = 1;
        els = new T[size]; capacity = size;
    }
    T & operator [] (int index) {
        if (index < 0 || index >= capacity) return dummy;
        return els[index];
    };
    const T & operator [] (int index) const {
        if (index < 0 || index >= capacity) return dummy;
        return els[index];
    };

    void changeSize(int newSize);
    int length() const { return capacity; }

    DynamicArray (const DynamicArray<T> & other) { deepCopy(other); }
    DynamicArray<T> & operator = (const DynamicArray<T> & other) {
        if (this == &other) return (*this);
        makeEmpty();
        deepCopy(other);
        return (*this);
    }
    ~DynamicArray() { makeEmpty(); }

private:
    T * els;
    int capacity;
    T dummy;

    void makeEmpty() { delete [] els; }
    void deepCopy(const DynamicArray<T> & other) {
        capacity = other.capacity;
        els = new T[capacity];
        for (int i = 0; i < capacity; i++) {
            els[i] = other.els[i];
        }
    }
};

template<class T>
void DynamicArray<T>::changeSize(int newSize) {
    if (newSize <= 0) newSize = 1;
    T * newArray = new T[newSize];
    int limit = (capacity >= newSize ? newSize : capacity);
    for (int i = 0; i < limit; i++) {
        newArray[i] = els[i];
    }
    delete [] els;
    els = newArray;
    capacity = newSize;
}

#endif //DYNAMICARRAY_DYNAMICARRAY_H
