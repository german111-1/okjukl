#include <iostream>
#include <stdexcept>

struct ArrayOperations {
    double* data;
    int size;

    ArrayOperations() : data(nullptr), size(0) {}

    ArrayOperations(int n) : size(n) {
        if (n < 0) throw std::invalid_argument("Размер не может быть отрицательным!");
        data = (n > 0) ? new double[n]() : nullptr;
    }

    ArrayOperations(const ArrayOperations& other) : size(other.size) {
        data = (size > 0) ? new double[size] : nullptr;
        for (int i = 0; i < size; i++) data[i] = other.data[i];
    }

    ArrayOperations& operator=(const ArrayOperations& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = (size > 0) ? new double[size] : nullptr;
            for (int i = 0; i < size; i++) data[i] = other.data[i];
        }
        return *this;
    }

    ~ArrayOperations() { delete[] data; }

    void checkEmpty() const {
        if (size == 0 || data == nullptr)
            throw std::runtime_error("Массив пуст!");
    }

    void checkNegative() const {
        for (int i = 0; i < size; i++)
            if (data[i] < 0) throw std::invalid_argument("Массив содержит отрицательные элементы!");
    }

    void multiplyByScalar(double scalar) {
        checkEmpty();
        if (scalar < 0) throw std::invalid_argument("Скаляр не может быть отрицательным!");
        for (int i = 0; i < size; i++) data[i] *= scalar;
    }

    ArrayOperations addArrays(const ArrayOperations& other) const {
        checkEmpty();
        other.checkEmpty();

        int maxSize = (size > other.size) ? size : other.size;
        ArrayOperations result(maxSize);

        for (int i = 0; i < maxSize; i++) {
            double a = (i < size) ? data[i] : 0;
            double b = (i < other.size) ? other.data[i] : 0;
            result.data[i] = a + b;
        }
        return result;
    }

    double calculateProduct() const {
        checkEmpty();
        checkNegative();
        double product = 1;
        for (int i = 0; i < size; i++) product *= data[i];
        return product;
    }

    double findMedian() const {
        checkEmpty();
        checkNegative();

        double* sorted = new double[size];
        for (int i = 0; i < size; i++) sorted[i] = data[i];

        for (int i = 0; i < size - 1; i++)
            for (int j = 0; j < size - i - 1; j++)
                if (sorted[j] > sorted[j + 1]) std::swap(sorted[j], sorted[j + 1]);

        double median = (size % 2 == 1) ? sorted[size / 2] : (sorted[size / 2 - 1] + sorted[size / 2]) / 2.0;
        delete[] sorted;
        return median;
    }

    void input() {
        checkEmpty();
        std::cout << "Введите " << size << " элементов (неотрицательные):\n";
        for (int i = 0; i < size; i++) {
            std::cout << "[" << i << "]: ";
            std::cin >> data[i];
            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                throw std::invalid_argument("Некорректное значение!");
            }
            if (data[i] < 0) throw std::invalid_argument("Отрицательное значение!");
        }
    }

    void print(const char* label = "Массив") const {
        std::cout << label << ": [";
        for (int i = 0; i < size; i++) {
            std::cout << data[i];
            if (i < size - 1) std::cout << ", ";
        }
        std::cout << "]\n";
    }

    double calculateSum() const {
        checkEmpty();
        checkNegative();
        double sum = 0;
        for (int i = 0; i < size; i++) sum += data[i];
        return sum;
    }
};

int main() {
    setlocale(0, "");

    try {
        int size1, size2;
        double scalar;

        std::cout << "Размер первого массива: ";
        std::cin >> size1;
        ArrayOperations array1(size1);
        array1.input();
        array1.print("Массив 1");

        std::cout << "\nРазмер второго массива: ";
        std::cin >> size2;
        ArrayOperations array2(size2);
        array2.input();
        array2.print("Массив 2");

        std::cout << "\nСкаляр для умножения: ";
        std::cin >> scalar;
        array1.multiplyByScalar(scalar);
        array1.print("После умножения");

        ArrayOperations sum = array1.addArrays(array2);
        sum.print("Сумма массивов");

        std::cout << "Произведение (массив 2): " << array2.calculateProduct() << std::endl;
        std::cout << "Медиана (массив 1): " << array1.findMedian() << std::endl;
        std::cout << "Медиана (массив 2): " << array2.findMedian() << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
