#include <iostream>
#include <stdexcept>
using namespace std;
template <typename T>
class Queue{
private:
    struct Node{
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    }

    Node* frontNode;
    Node* rearNode;
    size_t count;

public:
    Queue() : frontNode(nullptr), rearNode(nullptr), count(0);
    ~Queue(){
        clear();
    };

    void enqueue(const T& value);
    void dequeue();
    T& front();
    const T& front() const;
    T& back();
    void clear();
    size_t size() const;
    bool empty() const;
    void print() const;

};

template <typename T>
void Queue<T>::enqueue(const T& value){
    Node* newNode = new Node(value);
    if(rearNode == nullptr){
        rearNode = newNode;
        frontNode = rearNode
    }
    else{
        rearNode->next = newNode;
        rearNode = newNode;
    }

    count++;
}

template <typename T>
void Queue<T>::dequeue(){
    if(empty()){
        throw std::runtime_error("Queue is empty");
    }

    Node* temp = frontNode;
    frontNode = frontNode->next;

    if(frontNode == nullptr){
        rearNode = nullptr;
    }

    delete temp;
    count--;

}

template <typename T>
T& Queue<T>::front(){
    if(empty()) throw std::runtime_error("Queue is empty");
    return frontNode->data;
}

template <typename T>
const T& Queue<T>::front() const{
    if(empty()) throw std::runtime_error("Queue is empty");
    return frontNode->data;
}

template <typename T>
T& Queue<T>::back(){
    if(empty()) throw std::runtime_error("Queue is empty");
    return rearNode->data;
}

template <typename T> 
void Queue<T>::clear(){
    while(!empty()){
        dequeue()
    }
}

template <typename T>
size_t Queue<T>::size() const{
    return count;
}

template <typename T>
bool Queue<T>::empty() const{
    return count == 0;
}

template <typename T>
void Queue<T>::print() const{
    Node* current = frontNode;
    for(size_t i = 0; i < count; i++){
        cout << frontNode.data << " ";
        frontNode = frontNode->next;
    }
}