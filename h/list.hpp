#ifndef LIST_HPP
#define LIST_HPP

#include "MemoryAllocator.hpp"

template<typename T>
class List {
private:
    struct Elem {
        T* data;
        Elem* next;

        Elem(T* data, Elem* next): data(data), next(next) {}
    };

    Elem* head;
    Elem* tail;

    Elem* allocElem(T* data) {
        MemoryAllocator* alloc = MemoryAllocator::getInstance();
        Elem* e = (Elem*) alloc->memAlloc((sizeof(Elem)+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
        if (!e) return nullptr;
        e->data = data;
        e->next = nullptr;
        //Elem *e = (Elem*) new Elem(data, nullptr);
        return e;
    }

public:
    List() : head(nullptr), tail(nullptr) {}

    List(const List&) = delete;
    List& operator=(const List&) = delete;

    bool empty() const { return head == nullptr; }

    // Add element to the end of the list
    void addLast(T* data) {
        Elem* e = allocElem(data);
        if (!e) return;  // Allocation failed
        if (tail) {
            tail->next = e;
            tail = e;
        } else {
            head = tail = e;
        }
    }

    // Add element to the start of the list
    void addFirst(T* data) {
        Elem* e = allocElem(data);
        if (!e) return;
        e->next = head;
        head = e;
        if (!tail) tail = e;
    }

    // Remove the first element and return its data
    T* removeFirst() {
        if (!head) return nullptr;
        Elem* e = head;
        head = head->next;
        if (!head) tail = nullptr;

        T* result = e->data;
        //delete e;
        MemoryAllocator::getInstance()->memFree(e);
        return result;
    }

    // Peek the first element without removing it
    T* peekFirst() const {
        return head ? head->data : nullptr;
    }

    // Remove the last element and return its data
    T* removeLast() {
        if (!head) return nullptr;

        Elem* prev = nullptr;
        Elem* curr = head;
        while (curr->next) {
            prev = curr;
            curr = curr->next;
        }

        if (prev) prev->next = nullptr;
        else head = nullptr;

        tail = prev;
        T* result = curr->data;
        MemoryAllocator::getInstance()->memFree(curr);
        return result;
    }

    // Peek the last element without removing it
    T* peekLast() const {
        return tail ? tail->data : nullptr;
    }

    // Optional: clear all elements (use with caution)
    void clear() {
        while (head) {
            Elem* tmp = head;
            head = head->next;
            MemoryAllocator::getInstance()->memFree(tmp);
        }
        tail = nullptr;
    }
};

#endif // LIST_HPP
/*
//
// Created by marko on 20.4.22..
//

#ifndef OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_LIST_HPP
#define OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_LIST_HPP

#include "MemoryAllocator.hpp"

template<typename T>
class List
{
private:
    struct Elem
    {
        T *data;
        Elem *next;

        Elem(T *data, Elem *next) : data(data), next(next) {}
    };

    Elem *head, *tail;

public:
    List() : head(0), tail(0) {}

    List(const List<T> &) = delete;

    List<T> &operator=(const List<T> &) = delete;

    void addFirst(T *data)
    {
        MemoryAllocator* myMem = MemoryAllocator::getInstance();
        Elem *elem =  (Elem*) myMem->memAlloc(sizeof(Elem));
        elem->next =head;
        elem->data= data;
        //Elem *elem = new Elem(data, head);
        head = elem;
        if (!tail) { tail = head; }
    }

    void addLast(T *data)
    {
        //mmmm
        MemoryAllocator* myMem = MemoryAllocator::getInstance();
        Elem *elem =  (Elem*) myMem->memAlloc(sizeof(Elem));
        elem->next =0;
        elem->data= data;
        if (tail)
        {
            tail->next = elem;
            tail = elem;
        } else
        {
            head = tail = elem;
        }
    }

    T *removeFirst()
    {
        if (!head) { return 0; }

        Elem *elem = head;
        head = head->next;
        if (!head) { tail = 0; }

        T *ret = elem->data;
        MemoryAllocator::getInstance()->memFree(elem);
        return ret;
    }

    T *peekFirst()
    {
        if (!head) { return 0; }
        return head->data;
    }

    T *removeLast()
    {
        if (!head) { return 0; }

        Elem *prev = 0;
        for (Elem *curr = head; curr && curr != tail; curr = curr->next)
        {
            prev = curr;
        }

        Elem *elem = tail;
        if (prev) { prev->next = 0; }
        else { head = 0; }
        tail = prev;

        T *ret = elem->data;
        MemoryAllocator::getInstance()->memFree(elem);
        return ret;
    }

    T *peekLast()
    {
        if (!tail) { return 0; }
        return tail->data;
    }
};

#endif //OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_LIST_HPP
*/