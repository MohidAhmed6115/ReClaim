#pragma once
#include <string>

template <typename T>
struct DoubleNode {
    T data;
    DoubleNode *prev;
    DoubleNode *next;

    DoubleNode (T data) : prev(nullptr), next(nullptr), data(data) {}
};

template <typename T>
class DoubleLinkedList {
private:
    DoubleNode<T>* head;
    DoubleNode<T>* tail;
    int size;
public:
    
    DoubleLinkedList() : head(nullptr), tail(nullptr), size(0) {}

    ~DoubleLinkedList() {
		clear();
	}

    void clear () {
        DoubleNode<T> *currentNode = head;
		while( currentNode != nullptr) {
			DoubleNode<T> *del = currentNode;
			currentNode = currentNode->next;
			delete del;
		}

        head = tail = nullptr;
        size = 0;

    }

    DoubleNode<T>* getHead () const {
        return head;
    }

    void append(T data) {
        
        DoubleNode<T>* newDoubleNode = new DoubleNode(data);

        if (head == nullptr && tail == nullptr) {
            head = tail = newDoubleNode;
            size++;
            return;
        }

        tail->next = newDoubleNode;
        newDoubleNode->prev = tail;
        tail = newDoubleNode;

    }

};