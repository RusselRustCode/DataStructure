template <typename T>
class Deque {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        
        Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };
    
    Node* frontNode;
    Node* backNode;
    size_t count;

public:
    Deque() : frontNode(nullptr), backNode(nullptr), count(0) {}
    
    ~Deque() {
        clear();
    }
    
    // Добавление в начало (O(1))
    void push_front(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = frontNode;
        
        if (frontNode) {
            frontNode->prev = newNode;
        } else {
            backNode = newNode;   // был пуст
        }
        
        frontNode = newNode;
        count++;
    }
    
    // Добавление в конец (O(1))
    void push_back(const T& value) {
        Node* newNode = new Node(value);
        newNode->prev = backNode;
        
        if (backNode) {
            backNode->next = newNode;
        } else {
            frontNode = newNode;  // был пуст
        }
        
        backNode = newNode;
        count++;
    }
    
    // Удаление с начала (O(1))
    void pop_front() {
        if (empty()) throw std::runtime_error("Deque is empty");
        
        Node* temp = frontNode;
        frontNode = frontNode->next;
        
        if (frontNode) {
            frontNode->prev = nullptr;
        } else {
            backNode = nullptr;
        }
        
        delete temp;
        count--;
    }
    
    // Удаление с конца (O(1))
    void pop_back() {
        if (empty()) throw std::runtime_error("Deque is empty");
        
        Node* temp = backNode;
        backNode = backNode->prev;
        
        if (backNode) {
            backNode->next = nullptr;
        } else {
            frontNode = nullptr;
        }
        
        delete temp;
        count--;
    }
    
    T& front() {
        if (empty()) throw std::runtime_error("Deque is empty");
        return frontNode->data;
    }
    
    T& back() {
        if (empty()) throw std::runtime_error("Deque is empty");
        return backNode->data;
    }
    
    const T& front() const {
        if (empty()) throw std::runtime_error("Deque is empty");
        return frontNode->data;
    }
    
    const T& back() const {
        if (empty()) throw std::runtime_error("Deque is empty");
        return backNode->data;
    }
    
    void clear() {
        while (!empty()) {
            pop_front();
        }
    }
    
    size_t size() const { return count; }
    bool empty() const { return count == 0; }
    
    void print() const {
        Node* current = frontNode;
        while (current) {
            std::cout << current->data << " <-> ";
            current = current->next;
        }
        std::cout << "nullptr" << std::endl;
    }
};