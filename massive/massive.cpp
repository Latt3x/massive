#include <iostream>

class Vector {
private:
    unsigned int size = 0;
    int* dynamicArray = nullptr;

public:
    // Конструктор: виділяє пам'ять під масив заданого розміру
    Vector(int sizeOfArray) {
        if (sizeOfArray < 0) sizeOfArray = 0;
        size = static_cast<unsigned int>(sizeOfArray);
        dynamicArray = new int[size] {}; // {} заповнює масив нулями
    }

    // Деструктор: звільняє виділену пам'ять
    ~Vector() {
        delete[] dynamicArray;
    }

    // Зміна розміру масиву з перевиділенням пам'яті
    void resize(int newSize) {
        if (newSize < 0) return;

        unsigned int newSizeUnsigned = static_cast<unsigned int>(newSize);

        // 1. Створюємо новий динамічний масив
        int* newArray = new int[newSizeUnsigned] {};

        // 2. Копіюємо стільки елементів, скільки поміщається в новий масив
        unsigned int elementsToCopy = (size < newSizeUnsigned) ? size : newSizeUnsigned;
        for (unsigned int i = 0; i < elementsToCopy; ++i) {
            newArray[i] = dynamicArray[i];
        }

        // 3. Видаляємо старий масив з пам'яті
        delete[] dynamicArray;

        // 4. Оновлюємо вказівник та розмір
        dynamicArray = newArray;
        size = newSizeUnsigned;
    }

    // Сетер
    void set(int index, int newValue) {
        if (index >= 0 && static_cast<unsigned int>(index) < size) {
            dynamicArray[index] = newValue;
        }
        else {
            std::cout << "error: index " << index << " overmass!\n";
        }
    }

    // Гетер
    int get(int index) const {
        if (index >= 0 && static_cast<unsigned int>(index) < size) {
            return dynamicArray[index];
        }
        std::cout << "error: index " << index << " overmass!\n";
        return 0;
    }

    // Допоміжний гетер для отримання розміру
    unsigned int getSize() const {
        return size;
    }
};

int main() {
    // 1. Створюємо динамічний масив на 3 елементи
    Vector myVector(3);

    // Заповнюємо даними
    myVector.set(0, 10);
    myVector.set(1, 20);
    myVector.set(2, 30);

    std::cout << "starter element (size " << myVector.getSize() << "): ";
    for (unsigned int i = 0; i < myVector.getSize(); ++i) {
        std::cout << myVector.get(i) << " ";
    }
    std::cout << "\n\n";

    // 2. Збільшуємо розмір масиву до 5
    myVector.resize(5);
    myVector.set(3, 40);
    myVector.set(4, 50);

    std::cout << "after resize(5) (size " << myVector.getSize() << "): ";
    for (unsigned int i = 0; i < myVector.getSize(); ++i) {
        std::cout << myVector.get(i) << " ";
    }
    std::cout << "\n";

    return 0;
}