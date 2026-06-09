#include <iostream>
#include <stdexcept>

template <typename T>
class UniquePtr {
private:
    T* ptr_; 

public:
    
    explicit UniquePtr(T* ptr = nullptr) : ptr_(ptr) {}

    
    ~UniquePtr() {
        delete ptr_;
    }

    
    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

 
    T& operator*() const {
        if (ptr_ == nullptr) {
            throw std::runtime_error("Dereferencing a null pointer");
        }
        return *ptr_;
    }

  
    T* operator->() const {
        return ptr_;
    }

    
    T* release() {
        T* temp = ptr_;
        ptr_ = nullptr;
        return temp;
    }

    
    T* get() const {
        return ptr_;
    }
};


int main() {
    try {
        UniquePtr<int> p1(new int(42));
        std::cout << "Value: " << *p1 << std::endl;

        int* raw = p1.release();
        std::cout << "Released value: " << *raw << std::endl;
        delete raw; 
        UniquePtr<int> p2(nullptr);
        std::cout << *p2 << std::endl; 

    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}