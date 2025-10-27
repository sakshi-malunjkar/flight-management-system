#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <string>
#include <vector>

template<typename T>
class QueueNode {
public:
    T data;
    QueueNode* next;
    
    QueueNode(T d) : data(d), next(nullptr) {}
};

template<typename T>
class Queue {
private:
    QueueNode<T>* front;
    QueueNode<T>* rear;
    int size;

public:
    Queue() : front(nullptr), rear(nullptr), size(0) {}
    
    void enqueue(T data) {
        QueueNode<T>* newNode = new QueueNode<T>(data);
        if (rear == nullptr) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        size++;
    }
    
    T dequeue() {
        if (front == nullptr) {
            return T(); // Return default value if empty
        }
        
        QueueNode<T>* temp = front;
        T data = front->data;
        front = front->next;
        
        if (front == nullptr) {
            rear = nullptr;
        }
        
        delete temp;
        size--;
        return data;
    }
    
    T peek() {
        if (front == nullptr) {
            return T();
        }
        return front->data;
    }
    
    bool isEmpty() {
        return front == nullptr;
    }
    
    int getSize() {
        return size;
    }
    
    // New method: get all elements as vector for iteration
    std::vector<T> getAllElements() {
        std::vector<T> elements;
        QueueNode<T>* current = front;
        while (current != nullptr) {
            elements.push_back(current->data);
            current = current->next;
        }
        return elements;
    }
    
    void display() {
        QueueNode<T>* current = front;
        std::cout << "Queue: ";
        while (current != nullptr) {
            std::cout << current->data << " ";
            current = current->next;
        }
        std::cout << std::endl;
    }
};

#endif