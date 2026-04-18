#include <iostream>
#include <stdexcept>
using namespace std;


template <typename T> 
class linkedlist
{
private:
    struct Node {
        T data;
        Node* next;

        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t count;
public:
    linkedlist() : head(nullptr), tail(nullptr), count(0) {};
    ~linkedlist(){
        clear();
    };


    void push_front(const T& value);
    void push_back(const T& value);
    void insert(size_t index, const T& value);
    void erase(size_t index);
    bool contains(const T& value) const;
    T& operator[](size_t index);
    void clear();
    size_t size() const;
    bool empty() const;
    void print() const;
};

template <typename T> 
void linkedlist<T>::push_front(const T& value){
    Node* newNode = new Node(value);
    newNode->next = head;
    head = newNode;
    if(tail == nullptr){
        tail = head;
    }
    count++;
}

template <typename T>
void linkedlist<T>::push_back(const T& value){
    Node* newNode = new Node(value);
    if(tail == nullptr){
        tail = head = newNode;
    }
    else{
        tail->next = newNode;
        tail = newNode;
    }
    count++;
}

template <typename T>
void linkedlist<T>::insert(size_t index, const T& value){
    if(index > count){
        throw std::out_of_range("Index out of range");
    }

    if(index == 0){
        push_front(value);
        return;
    }

    if(index == count){
        push_back(value);
        return;
    }

    Node* newNode = new Node(value);
    Node* current = head;

    for(size_t i = 0; i < index - 1; i++){
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;

    count++;
}

template <typename T> 
void linkedlist<T>::erase(size_t index){
    if(index >= count){
        throw std::out_of_range("Index out of range");
    }

    if(index == 0){
        Node* temp = head;
        head = head->next;
        delete temp;

        if(head == nullptr){
            tail = nullptr;
        }
        count--;
        return;
    }

    Node* current = head;
    for(size_t i = 0; i < index - 1; i++){
        current = current->next;
    }

    Node* temp = current->next;
    current->next = temp->next;

    if(temp == tail){
        tail = current;
    }

    delete temp;
    count--;

}

template <typename T> 
bool linkedlist<T>::contains(const T& value) const{
    Node* current = head;
    while(current){
        if(current->data == value){
            return true;
        }
        current = current->next;
    }
    return false;
}

template <typename T>
T& linkedlist<T>::operator[](size_t index){
    if(index >= count){
        throw std::out_of_range("Index out of range");
    }
    Node* current = head;
    for(size_t i = 0; i < index; i++){
        current = current->next;
    }
    return current->data;
}

template <typename T> 
void linkedlist<T>::clear(){
    while(head){
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    head = tail = nullptr;
    count = 0;
}

template <typename T> 
size_t linkedlist<T>::size() const{
    return count;
}

template <typename T> 
bool linkedlist<T>::empty() const{
    return count == 0 ? true : false;
}

template <typename T> 
void linkedlist<T>::print() const{
    Node* current = head;
    for(int i = 0; i < count; i++){
        cout << current->data << " ";
        current = current->next; 
    }
    cout << endl;
}

int main(){
    return 0;
}