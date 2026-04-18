#include <iostream>
#include <stdexcept>
#include <vector>

template <typename T> class MaxHeap {
private:
  std::vector<T> heap;

  void shiftUp(size_t index) {
    while (index > 0) {
      size_t parent = (index - 1) / 2;
      if (heap[index] > heap[parent]) {
        std::swap(heap[index], heap(parent));
        index = parent;
      } else {
        break;
      }
    }
  }

  void shiftDown(size_t index) {
    size_t size = heap.size();
    while (true) {
      size_t left = (index * 2) + 1;
      size_t right = (index * 2) + 2;
      size_t largest = index;
      if (left < size && heap[left] > heap[largest]) {
        largest = left;
      } else if (right < size && heap[right] > heap[largest]) {
        largest = right;
      }

      if (largest != index) {
        std::swap(heap[index], heap[largest]);
        index = largest;
      } else {
        break;
      }
    }
  }

public:
  MaxHeap() = default;

  void push(const T &value) {
    heap.push_back(value);
    shiftUp(heap.size() - 1);
  }

  void pop() {
    if (empty()) {
      throw std::runtime_error("Heap is empty");
    }

    std::swap(heap[0], heap.back());
    heap.pop_back();
    if (!empty()) {
      shiftDown(0);
    }
  }

  T &top() {
    if (empty())
      throw std::runtime_error("Priority queue is empty");
    return heap[0];
  }

  const T &top() const {
    if (empty())
      throw std::runtime_error("Priority queue is empty");
    return heap[0];
  }

  bool empty() const { return heap.empty(); }
  size_t size() const { return heap.size(); }

  void print() const {
    std::cout << "Max-Heap: [";
    for (const auto &x : heap)
      std::cout << x << " ";
    std::cout << "]\n";
  }
}

 int main() {
  return 0;
}
