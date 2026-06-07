#include <iostream>

template <typename T>
class SimpleUniquePtr {
private:
    T* m_ptr; 

public:
  
    explicit SimpleUniquePtr(T* ptr = nullptr) : m_ptr(ptr) {}

  
    ~SimpleUniquePtr() {
        delete m_ptr;
    }

    
    SimpleUniquePtr(const SimpleUniquePtr&) = delete;

    
    SimpleUniquePtr& operator=(const SimpleUniquePtr&) = delete;

   
    T& operator*() const {
        return *m_ptr;
    }

   
    T* operator->() const {
        return m_ptr;
    }

    
    T* release() {
        T* temp = m_ptr;
        m_ptr = nullptr;
        return temp;
    }

    
    T* get() const {
        return m_ptr;
    }
};


struct Item {
    int value;
    Item(int val) : value(val) { std::cout << "Item created\n"; }
    ~Item() { std::cout << "Item destroyed\n"; }
};

int main() {
    {
      
        SimpleUniquePtr<Item> ptr(new Item(42));

        
        std::cout << "Value: " << (*ptr).value << std::endl;

        
        Item* raw = ptr.release();
        std::cout << "Released value: " << raw->value << std::endl;

        delete raw;
    }

    return 0;
}