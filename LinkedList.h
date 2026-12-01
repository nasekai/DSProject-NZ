//
// Created by mmani on 11/11/2026.
//

#ifndef LINKEDLISTV2_LINKEDLIST_H
#define LINKEDLISTV2_LINKEDLIST_H

using namespace std; 

template <class T>
struct Node {
    T obj;
    Node<T> * next;
};

template <class T>
class LinkedList {
public:
    LinkedList() { head = curr = nullptr; }

    bool getFirst(T & el);                  // O(1)
    bool getNext(T & el);                   // O(1)

    void insert(const T & el);              // O(1)
    bool find(const T & el);                // O(n)
    bool retrieve(T & el);                  // O(n)
    bool replace(const T & el);             // O(1)
    bool remove(T & el);                    // O(n)
    bool display();

    bool isEmpty() { return (head == nullptr); }
    void makeEmpty();

    // big 3
    LinkedList(const LinkedList<T> & other) { deepCopy(other); }
    LinkedList<T> & operator=(const LinkedList<T> & other) {
        if (this == &other) return *this;
        makeEmpty(); deepCopy(other); return (*this);
    }
    ~LinkedList() { makeEmpty(); }

private:
    Node<T> * head;
    Node<T> * curr;
    void deepCopy (const LinkedList<T> & other);
};

template <class T>
bool LinkedList<T>::getFirst(T & el) {
    if (head == nullptr) return false;
    el = head->obj;
    curr = head;
    return true;
}

template <class T>
bool LinkedList<T>::getNext(T & el) {
    if (curr == nullptr) return false;
    curr=curr->next;
    if (curr == nullptr) return false;
    el=curr->obj;
    return true;
}

template<class T>
bool LinkedList<T>::display(){
    T current;
    if (!getFirst(current)) return false; 
    cout << curr->obj;
    while (getNext(current)){
        cout << " -> "<< curr->obj;
    }
    cout << "\n";
    return true; 
}

template <class T>
void LinkedList<T>::insert(const T & el) {
    Node<T> * newNode = new Node<T>;
    newNode -> obj= el;
    newNode -> next= head;
    head= newNode;
    curr = nullptr;
}

template <class T>
bool LinkedList<T>::find(const T & el) {
    T currEl;
    if (!getFirst(currEl))  return false;
    if (currEl == el) return true;
    while (getNext(currEl))
        if (currEl == el) return true;
    return false;
}

template <class T>
bool LinkedList<T>::retrieve(T & el) {
    if (find(el)) {
        el = curr->obj; return true;
    }
    return false;
}

template <class T>
bool LinkedList<T>::replace(const T & el) {
    if (curr == nullptr) return false;
    curr->obj = el; return true;
}

template <typename T>
bool LinkedList<T>::remove (T & el) {
    if (head == nullptr) return false;
    curr = head;
    if (head->obj == el) {
        el = head->obj;
        head = head->next;
        delete curr;
        curr = nullptr;
        return true;
    }
    while (curr->next != nullptr) {
        if (curr->next->obj == el) {
            Node<T> * temp = curr->next;
            el = temp->obj;
            curr->next = temp->next;
            delete temp;
            curr = nullptr;
            return true;
        }
        curr = curr->next;
    }
    curr = nullptr;
    return false;
}

template <typename T>
void LinkedList<T>::makeEmpty() {
    curr = head;
    while (curr != nullptr) {
        Node<T> * temp = curr;
        curr = curr->next;
        delete temp;
    }
    head = nullptr;
}

template <typename T>
void LinkedList<T>::deepCopy (const LinkedList<T> & other) {
    if (other.head == nullptr) { head = curr = nullptr; return; }
    Node<T> * prev = new Node<T>;
    head = prev;
    Node<T> * currOld = other.head;
    prev->obj = currOld->obj;
    if (other.curr == currOld) curr = head;
    currOld = currOld->next;
    while (currOld != nullptr) {
        Node<T> * newNode = new Node<T>;
        newNode->obj = currOld->obj;
        if (other.curr == currOld) curr = newNode;
        prev->next = newNode;
        prev = newNode;
        currOld = currOld->next;
    }
    prev->next = nullptr;
    if (other.curr == nullptr) curr = nullptr;
}


#endif //LINKEDLISTV2_LINKEDLIST_H
