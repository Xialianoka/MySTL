#include <iostream>
#include <stdexcept>
#include <iostream>
#include <algorithm>
#include <sstream>
#include <string>

template <typename T>
class MyList {
 public:
  template <typename L>
  friend std::ostream& operator<<(std::ostream& os, const MyList<L>& pt) {
    for (Node* current = pt.head; current; current = current->next) {
      os << current->Data << " ";
    }
    os << std::endl;
    return os;
  }

 private:
  struct Node {
    T Data;
    Node* prev;
    Node* next;

    Node(const T& value, Node* prevNode = nullptr, Node* nextNode = nullptr)
        : Data(value), prev(prevNode), next(nextNode) {}
  };
  Node* head;
  Node* tail;
  size_t size;

 public:
  MyList() : head(nullptr), tail(nullptr), size(0) {}

  ~MyList() { clear(); }

  void push_back(const T& element) {
    Node* newNode = new Node(element, tail, nullptr);
    if (tail != nullptr) {
      tail->next = newNode;
    } else {
      head = newNode;
    }
    tail = newNode;
    ++size;
  }

  void push_front(const T& element) {
    Node* newNode = new Node(element, nullptr, head);
    if (head != nullptr) {
      head->prev = newNode;
    } else {
      tail = newNode;
    }
    head = newNode;
    ++size;
  }

  size_t get_size() { return size; }

  void pop_back() {
    if (size > 0) {
      Node* newTail = tail->prev;
      delete tail;
      tail = newTail;
      if (tail != nullptr) {
        tail->next = nullptr;
      } else {
        head = nullptr;
      }
      --size;
    }
  }

  void pop_front() {
    if (size > 0) {
      Node* newHead = head->next;
      delete head;
      head = newHead;
      if (head != nullptr) {
        head->prev = nullptr;
      } else {
        tail = nullptr;
      }
      --size;
    }
  }

  void remove(const T& value) {
    Node* node = head;
    while (node != nullptr && node->Data != value) {
      node = node->next;
    }
    if (node == nullptr) return;
    if (node != head && node != tail) {
      node->prev->next = node->next;
      node->next->prev = node->prev;
    } else if (node == head && node == tail) {
      head = nullptr;
      tail = nullptr;
    } else if (node == head) {
      head = node->next;
      head->prev = nullptr;
    } else {
      tail = tail->prev;
      tail->next = nullptr;
    }
    delete node;
    node = nullptr;
    --size;
  }

  T& operator[](size_t index) {
    Node* current = head;
    for (size_t i = 0; i < index; i++) {
      if (current == nullptr) {
        throw std::out_of_range("Index out of range!");
      }
      current = current->next;
    }
    return current->Data;
  }

  void printElements() {
    for (Node* current = head; current; current = current->next) {
      std::cout << current->Data << " ";
    }
    std::cout << std::endl;
  }

  void clear() {
    while (head) {
      Node* tmp = head;
      head = head->next;
      delete tmp;
    }
    tail = nullptr;
    size = 0;
  }
};
