#include <iostream>
#include <cstring> // для std::strlen, std::strcpy, std::strstr

class MyString {
public:
    // Конструктор по умолчанию
    MyString() : data_(nullptr), length_(0) {
        data_ = new char[1];
        data_[0] = '\0';
    }

    // Конструктор с параметром (explicit)
    explicit MyString(const char* str) {
        if (str) {
            length_ = std::strlen(str);
            data_ = new char[length_ + 1];
            std::strcpy(data_, str);
        }
        else {
            data_ = new char[1];
            data_[0] = '\0';
            length_ = 0;
        }
    }

    // Конструктор копирования
    MyString(const MyString& other) {
        length_ = other.length_;
        data_ = new char[length_ + 1];
        std::strcpy(data_, other.data_);
    }

    // Оператор присваивания
    MyString& operator=(const MyString& other) {
        if (this != &other) {
            delete[] data_;
            length_ = other.length_;
            data_ = new char[length_ + 1];
            std::strcpy(data_, other.data_);
        }
        return *this;
    }

    // Деструктор
    ~MyString() {
        delete[] data_;
    }

    // Метод получения длины строки
    size_t Length() const {
        return length_;
    }

    // Метод поиска подстроки (возвращает индекс начала или -1, если не найден)
    int Find(const MyString& substring) const {
        if (substring.length_ == 0 || substring.data_ == nullptr) {
            return -1; // пустая подстрока
        }
        const char* pos = std::strstr(this->data_, substring.data_);
        if (pos) {
            return static_cast<int>(pos - this->data_);
        }
        else {
            return -1; // не найдено
        }
    }

    // Метод для вывода строки
    void Print() const {
        std::cout << data_ << std::endl;
    }

private:
    char* data_;
    size_t length_;
};

// Тестирование класса
int main() {
    MyString str1("Hello, World!");
    MyString str2("World");
    MyString str3;

    std::cout << "String 1: ";
    str1.Print();

    std::cout << "String 2: ";
    str2.Print();

    std::cout << "Length of String 1: " << str1.Length() << std::endl;

    int index = str1.Find(str2);
    if (index != -1) {
        std::cout << "Substring '" << str2 << "' found at index: " << index << std::endl;
    }
    else {
        std::cout << "Substring not found." << std::endl;
    }

    // Проверка конструктора копирования
    MyString str4 = str1;
    std::cout << "Copied String: ";
    str4.Print();

    // Проверка присваивания
    str3 = str2;
    std::cout << "Assigned String: ";
    str3.Print();

    return 0;
}

