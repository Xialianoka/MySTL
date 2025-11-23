#include <iostream>
#include <algorithm>
#include <sstream>
#include <string>
#include <stdexcept>

template <typename T>
class MyVector {
 public:
  MyVector() : Data(nullptr), Size(0), Capacity(0) {}

  ~MyVector() { delete[] Data; }

  MyVector(const MyVector& other) : Size(other.Size), Capacity(other.Capacity) {
    delete[] Data;
    Data = new T[Capacity];
    std::copy(other.Data, other.Data + Size, Data);
  }

  MyVector& operator=(const MyVector& other) {
    if (this != &other) {
      delete[] Data;
      Size = other.Size;
      Capacity = other.Capacity;
      Data = new T[Capacity];
      std::copy(other.Data, other.Data + Size, Data);
    }
    return this;
  }

  void push_back(T& element) {
    if (Size == Capacity) {
      reserve(Capacity == 0 ? 1 : 2 * Capacity);
    }
    Data[Size++] = element;
  }

  size_t get_size() { return Size; }

  size_t get_capacity() { return Capacity; }

  T& operator[](size_t index) {
    if (index >= Size) {
      throw std::out_of_range("Index out of range.");
    }
    return Data[index];
  }

  void insert(size_t index, const T& element) {
    if (index > Size) {
      throw std::out_of_range("Index out of range.");
    }
    if (Size == Capacity) {
      reserve(Capacity == 0 ? 1 : 2 * Capacity);
    }
    for (size_t i = Size; i > index; --i) {
      Data[i] = Data[i - 1];
    }
    Data[index] = element;
    ++Size;
  }

  void pop_back() {
    if (Size > 0) {
      --Size;
    }
  }

  void clear() { Size = 0; }

  T* begin() { return Data; }

  T* end() { return Data + Size; }

  void printElements() {
    for (int i = 0; i < Size; ++i) {
      std::cout << Data[i] << " ";
    }
    std::cout << std::endl;
  }

 private:
  void reserve(size_t newCapacity) {
    T* newData = new T[newCapacity];
    std::copy(Data, Data + Size, newData);
    delete[] Data;
    Data = newData;
    Capacity = newCapacity;
  }

 private:
  T* Data;
  size_t Size;
  size_t Capacity;
};
