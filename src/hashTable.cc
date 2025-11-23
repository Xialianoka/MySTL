#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <list>
#include <utility>
#include <vector>
#include <sstream>
#include <string>

template <typename Key, typename Value, typename Hash = std::hash<Key>>
class MyHashTable {
  class MyHashNode {
   public:
    Key key;
    Value val;

    MyHashNode(const Key& key) : key(key), val() {}

    MyHashNode(const Key& key, const Value& val) : key(key), val(val) {}

    bool operator==(const MyHashNode& other) { return key == other.key; }

    bool operator!=(const MyHashNode& other) { return key != other.key; }

    bool operator>(const MyHashNode& other) { return key > other.key; }

    bool operator<(const MyHashNode& other) { return key < other.key; }

    bool operator==(const Key& otherKey) { return key == otherKey; }

    void print() { std::cout << key << " " << val << " "; }
  };

 private:
  using Bucket = std::list<MyHashNode>;
  std::vector<Bucket> buckets;
  Hash hashFunction;
  size_t tableSize;
  size_t elementsNum;
  float loadFactor = 0.75;

 private:
  size_t hash(const Key& key) { return hashFunction(key) % tableSize; }

  void rehash(size_t newSize) {
    std::vector<Bucket> newBuckets(newSize);

    for (Bucket& bucket : buckets) {
      for (MyHashNode node : bucket) {
        size_t newIndex = hashFunction(node.key) % newSize;
        newBuckets[newIndex].push_back(node);
      }
    }
    buckets = std::move(newBuckets);
    tableSize = newSize;
  }

 public:
  MyHashTable(size_t size = 0, const Hash& hashFunc = Hash())
      : buckets(size),
        hashFunction(hashFunc),
        tableSize(size),
        elementsNum(0) {}

  void insert(const Key& key, const Value& val) {
    if (elementsNum + 1 > loadFactor * tableSize) {
      if (tableSize == 0) {
        tableSize = 1;
      }
      rehash(2 * tableSize);
    }
    size_t index = hash(key);
    Bucket& bucket = buckets[index];
    if (std::find(bucket.begin(), bucket.end(), key) == bucket.end()) {
      bucket.push_back(MyHashNode(key, val));
      ++elementsNum;
    }
  }

  void insertKey(Key& key) { insert(key, Value()); }

  void erase(Key& key) {
    size_t index = hash(key);
    Bucket& bucket = buckets[index];
    auto it = std::find(bucket.begin(), bucket.end(), key);
    if (it != bucket.end()) {
      bucket.erase(it);
      elementsNum--;
    }
  }

  Value* find(Key& key) {
    size_t index = hash(key);
    Bucket& bucket = buckets[index];
    auto it = std::find(bucket.begin(), bucket.end(), key);
    if (it != bucket.end()) {
      return &it->val;
    }
    return nullptr;
  }

  size_t getSize() { return elementsNum; }

  void print() {
    for (int i = 0; i < buckets.size(); i++) {
      for (MyHashNode& node : buckets[i]) {
        node.print();
      }
    }
    std::cout << std::endl;
  }

  void clear() {
    buckets.clear();
    tableSize = 0;
    elementsNum = 0;
  }
};

