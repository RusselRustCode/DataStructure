#include <iostream>
#include <stdexcept>
#include <vector>
template <typename T> 
class CircularBuffer{
private:
    std::vector<T> buffer;
    size_t head;
    size_t tail;
    size_t count;
    size_t capacity;


public:
    explicit CircularBuffer(size_t capacity) : buffer(capacity), capacity(capacity) {};

    void push_back(const T& value){
        if(full()){
            throw std::overflow_error("Buffer is overflow");
        }
        buffer[tail] = value;
        tail = (tail + 1) % capacity;
        count++;
    }

    void push_back_owerwrite(const T& value){
        buffer[tail] = value;
        tail = (tail + 1) % capacity;

        if(full()){
            head = (head + 1) % capacity;
        }else{
            count++;
        }
        //[20, 30, 40, 50] - 20, 30, 40, 50
        //После добавления 999 в заполненый буффер head сдвигается на 1, чтобы сохранить логический порядок
        //[999, 20, 30, 40] - 20, 30, 40, 999
    }

    void pop_front(){
        if(empty()){
            throw std::underflow_error("Buffer is empty");
        }
        head = (head + 1) % capacity;
        count--;
    }

    T& front(){
        if(empty()){
            throw std::underflow_error("Buffer is empty");
            return buffer[head];
        }
    }

    const T& front() const{
        if(empty()){
            throw std::underflow_error("Buffer is empty");
            return buffer[head];
        }
    }

    T& back(){
        if(empty()){
            throw std::underflow_error("Buffer is empty");
        }
        return buffer[(tail + capacity - 1) % capacity];
    }

    const T& back() const{
        if(empty()){
            throw std::underflow_error("Buffer is empty");
        }
        return buffer[(tail + capacity - 1) % capacity];
    }

    T& operator[](size_t index){
        if(index > count){
            throw std::out_of_range("index out of range");
        }
        return buffer[(head + index) % capacity];
    }

    const T& operator[](size_t index) const {
        if(index > count){
            throw std::out_of_range("index out of range");
        }
        return buffer[(head + index) % capacity];
    }

    bool empty() const{
        return count == 0;
    }

    bool full() const{
        return count == capacity;
    }

    size_t size() const{
        return count;
    }

    size_t cap() const{
        return capacity
    }

    void print() const {
        std::cout << "Buffer: [";
        for (size_t i = 0; i < count; ++i) {
            std::cout << buffer[(head + i) % capacity];
            if (i < count - 1) std::cout << ", ";
        }
        std::cout << "]  (size=" << count << "/" << capacity 
                  << ", head=" << head << ", tail=" << tail << ")\n";
    }
    


};