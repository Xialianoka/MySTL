#include <iostream>
#include <stdexcept>
#include <iostream>
#include <algorithm>
#include <sstream>
#include <string>

template <typename T>
class MyDeque {
 private:
  T* Data;
  size_t FrontIndex;
  size_t BackIndex;
  size_t Capacity;
  size_t Size;

 private:
  void resize() {
    size_t newCapacity = (Capacity == 0 ? 1 : 2 * Capacity);
    T* newData = new T[newCapacity];
    size_t index = FrontIndex;
    for (int i = 0; i < Capacity; i++) {
      newData[i] = Data[FrontIndex];
      FrontIndex = (FrontIndex + 1) % Capacity;
    }
    delete[] Data;
    Data = newData;
    FrontIndex = 0;
    BackIndex = Size;
    Capacity = newCapacity;
  }

 public:
  MyDeque()
      : Data(nullptr), FrontIndex(0), BackIndex(0), Capacity(0), Size(0) {}

  ~MyDeque() { delete[] Data; }

  void push_back(const T& val) {
    if (Size == Capacity) {
      resize();
    }
    Data[BackIndex] = val;
    BackIndex = (BackIndex + 1 + Capacity) % Capacity;
    Size++;
  }

  void push_front(const T& val) {
    if (Size == Capacity) {
      resize();
    }
    FrontIndex = (FrontIndex - 1 + Capacity) % Capacity;
    Data[FrontIndex] = val;
    Size++;
  }

  void pop_back() {
    if (Size == 0) {
      throw std::out_of_range("0 element.");
    }
    BackIndex = (BackIndex - 1) % Capacity;
    Size--;
  }

  void pop_front() {
    if (Size == 0) {
      throw std::out_of_range("0 element");
    }
    FrontIndex = (FrontIndex + 1) % Capacity;
    Size--;
  }

  int get_size() { return Size; }

  void clear() {
    delete[] Data;
    Data = nullptr;
    FrontIndex = 0;
    BackIndex = 0;
    Capacity = 0;
    Size = 0;
  }

  void printElements() {
    if (Size == 0) {
      return;
    }

    size_t index = FrontIndex;
    for (int i = 0; i < Size; i++) {
      std::cout << Data[index] << " ";
      index = (index + 1) % Capacity;
    }
    std::cout << std::endl;
  }

  T& operator[](size_t index) {
    if (index < 0 || index >= Size) {
      throw std::out_of_range("Index out of range.");
    }
    return Data[(index + FrontIndex) % Capacity];
  }
};