#include <iostream>  
#include <stdexcept> 

template <typename T>
class MyVector {
private:
    T* data;          
    int m_size;       
    int m_capacity;   

public:
  
    MyVector() {
        data = nullptr;      
        m_size = 0;          
        m_capacity = 0;      
    }

  
    ~MyVector() {
        delete[] data;       
    }

 
    T& at(int index) {
       
        if (index < 0 || index >= m_size) {
            throw std::out_of_range("Индекс за пределами вектора!");
        }
        return data[index];  
    }

 
    void push_back(T value) {

        if (m_size >= m_capacity) {
      
            int new_capacity = (m_capacity == 0) ? 1 : m_capacity * 2;

         
            T* new_data = new T[new_capacity];

            
            for (int i = 0; i < m_size; i++) {
                new_data[i] = data[i];
            }

         
            delete[] data;

            data = new_data;
            m_capacity = new_capacity;
        }

        data[m_size] = value;
        m_size++;  
    }

    int size() {
        return m_size;
    }

  
    int capacity() {
        return m_capacity;
    }
};

// Пример использования
int main() {
    setlocale(LC_ALL, "RUS");
    MyVector<int> numbers;

    std::cout << "Добавляем числа 10, 20, 30, 40, 50\n\n";

    numbers.push_back(10);
    numbers.push_back(20);
    numbers.push_back(30);
    numbers.push_back(40);
    numbers.push_back(50);

    std::cout << "Размер (size): " << numbers.size() << std::endl;
    std::cout << "Вместимость (capacity): " << numbers.capacity() << std::endl;
    std::cout << "\nВсе элементы:\n";

    // Выводим все элементы
    for (int i = 0; i < numbers.size(); i++) {
        std::cout << "numbers.at(" << i << ") = " << numbers.at(i) << std::endl;
    }

    // Проверка защиты от выхода за границы
    std::cout << "\nПробуем получить элемент с индексом 100:\n";
    try {
        std::cout << numbers.at(100) << std::endl;
    }
    catch (std::out_of_range& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }

    return 0;
}