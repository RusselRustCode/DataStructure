#include <functional>
#include <iostream>
#include <list>
#include <stdexcept>
#include <string>
#include <vector>

template <typename Key, typename Value, typename Hash = std::hash<Key>>
class HashTable{
private:
    struct Pair{
        Key key;
        Value value;

        Pair(const Key& k, const Value& val) : key(k), value(val) {}
    };

    using Bucket = std::list<Pair>;
    std::vector<Bucket> buckets;
    Hash hashFunc;
    size_t numElements;
    size_t capacity;

    static constexpr double MAX_LOAD_COEFF = 0.75;

    size_t getBucketIndex(const Key& key) const{
        return hashFunc(key) % capacity;
    }

    void rehash(){
        size_t newCapacity = capacity * 2;
        if(newCapacity < 8) newCapacity = 8;

        std::vector<std::list<Pair>> newBuckets(newCapacity);
        for(auto& bucket : buckets){
          for(auto& pair : bucket){
              size_t newIndex = hashFunc(pair.key) % newCapacity;
              newBuckets[newIndex].push_back(std::move(pair));
          }
        }

        buckets = std::move(newBuckets);
        capacity = newCapacity;
    }




public:
    explicit HashTable(size_t initCapacity = 8) : capacity(initCapacity), numElements(0) {
        buckets.resize(capacity);
    }
    
    void insert(const Key& key, const Value& val){
        if(static_cast<double>(numElements) / capacity > MAX_LOAD_COEFF){
          rehash();
        }

        size_t index = getBucketIndex(key);
        auto& bucket = buckets[index];

        for(auto& pair : bucket){
          if(pair.key == key){
            pair.value = val;
            return;
          }
        }
        bucket.emplace_back(key, val);
        numElements++;
    }


    const Value* Find(const Key& key) const{
        size_t index = getBucketIndex(key);
        for(const auto& pair : buckets[index]){
          if(pair.key == key){
              return &pair.value;
          }
        }
        return nullptr;
    }

    Value& operator[](const Key& key){
        size_t index = getBucketIndex(key);
        auto& bucket = buckets[index];

        for(auto& pair : bucket){
          if(pair.key == key){
              return pair.value;
          }
        }

        if(static_cast<double>(numElements) / capacity > MAX_LOAD_COEFF){
          rehash();
          index = getBucketIndex(key);
        }

        bucket.emplace_back(key, Value{});
        numElements++;
        return bucket.back().value;
    }


    bool erase(const Key& key){
        size_t index = getBucketIndex(key);
        auto& bucket = buckets[index];

        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->key == key) {
                bucket.erase(it);
                numElements--;
                return true;
            }
        }
        return false;
    }

    bool contains(const Key& key) const {
        return Find(key) != nullptr;
    }

    size_t size() const { return numElements; }
    bool empty() const { return numElements == 0; }
    size_t bucket_count() const { return capacity; }

    double load_factor() const {
        return static_cast<double>(numElements) / capacity;
    }

    void print() const {
        std::cout << "HashTable (size=" << numElements 
                  << ", buckets=" << capacity 
                  << ", load=" << load_factor() << "):\n";
        
        for (size_t i = 0; i < capacity; ++i) {
            if (!buckets[i].empty()) {
                std::cout << "  [" << i << "]: ";
                for (const auto& p : buckets[i]) {
                    std::cout << "(" << p.key << " → " << p.value << ") ";
                }
                std::cout << "\n";
            }
        }
    }

};

int main(){
  HashTable<std::string, int> table;

    table.insert("Alice", 25);
    table.insert("Bob", 30);
    table["Charlie"] = 35;
    table["Alice"] = 26;        // обновление

    table.print();

    std::cout << "\nBob's age: " << *table.Find("Bob") << "\n";
    
    if (table.contains("David")) {
        std::cout << "David found\n";
    } else {
        std::cout << "David not found\n";
    }

    table.erase("Bob");
    std::cout << "After erasing Bob, size = " << table.size() << "\n";

    return 0;
}