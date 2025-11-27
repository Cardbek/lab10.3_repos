#include "products.h"
#include "utils.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>

using namespace std;

Product createProduct() {
    Product p;
    cout << "--- Введіть дані товару ---\n";
    p.name = getValidString("Назва товару: ");
    p.price = getValidDouble("Вартість одиниці (грн): ");

    while (true) {
        cout << "Кількість: ";
        if (cin >> p.quantity && p.quantity >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
        cout << "Помилка. Введіть ціле число.\n";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    p.unit = getValidString("Одиниця вимірювання: ");
    return p;
}
// СТВОРЕННЯ ДИН МАСИВУ
    Product* createArray(int size) {
    if (size == 0) return nullptr;
    return new Product[size];
}

void fillArray(Product* arr, int size) {
    for (int i = 0; i < size; ++i) {
        cout << "\nТовар #" << (i + 1) << endl;
        arr[i] = createProduct();
    }
}

void printArray(const Product* arr, int size) {
    if (size == 0 || arr == nullptr) {
        cout << "Список порожній.\n";
        return;
    }

    //Налаштування ширини колонок
    const int wNo = 4;
    const int wName = 20;
    const int wPrice = 12;
    const int wQty = 8;
    const int wTotal = 15;  
    const int wUnit = 15;  

 
    const int totalWidth = wNo + wName + wPrice + wQty + wTotal + wUnit + (6 * 3) + 1;

    // Вивід шапки
    cout << "\n" << setfill('-') << setw(totalWidth) << "-" << setfill(' ') << endl;

    cout << "| " << setw(wNo) << "No"
        << " | " << left << setw(wName) << "Назва"
        << " | " << right << setw(wPrice) << "Ціна"
        << " | " << setw(wQty) << "К-сть"
        << " | " << setw(wTotal) << "Сума"
        << " | " << left << setw(wUnit) << "Од.вим." << " |" << endl;

    cout << setfill('-') << setw(totalWidth) << "-" << setfill(' ') << endl;

    // Вивід рядків
    for (int i = 0; i < size; ++i) {
        double total = arr[i].price * arr[i].quantity;

        cout << "| " << right << setw(wNo) << (i + 1)
            << " | " << left << setw(wName) << arr[i].name
            << " | " << right << setw(wPrice) << fixed << setprecision(2) << arr[i].price
            << " | " << setw(wQty) << arr[i].quantity
            << " | " << setw(wTotal) << total
            << " | " << left << setw(wUnit) << arr[i].unit << " |" << endl;
    }
    cout << setfill('-') << setw(totalWidth) << "-" << setfill(' ') << endl;
}

// ЗБЕРЕГТИ ДО ФАЙЛУ
void saveToFile(const Product* arr, int size) {
    string filename = getValidString("Ім'я файлу для запису: ");
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "[Помилка] Не вдалося створити файл.\n";
        return;
    }
    file << size << endl;
    for (int i = 0; i < size; ++i) {
        file << arr[i].name << endl;
        file << arr[i].price << " " << arr[i].quantity << endl;
        file << arr[i].unit << endl;
    }
    file.close();
    cout << "[OK] Збережено.\n";
}

// ЗАГРУЗИТИ З ФАЙЛУ
    void loadFromFile(Product*& arr, int& size) {
    string filename = getValidString("Ім'я файлу для читання: ");
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "[Помилка] Файл не знайдено.\n";
        return;
    }
    int newSize;
    if (!(file >> newSize)) {
        cout << "[Помилка] Файл порожній.\n";
        return;
    }
    file.ignore(numeric_limits<streamsize>::max(), '\n');

    cleanMemory(arr); // Очищаємо стару пам'ять
    size = newSize;
    arr = createArray(size);

    for (int i = 0; i < size; ++i) {
        getline(file, arr[i].name);
        file >> arr[i].price >> arr[i].quantity;
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, arr[i].unit);
    }
    file.close();
    cout << "[OK] Завантажено.\n";
}

void cleanMemory(Product*& arr) {
    if (arr != nullptr) {
        delete[] arr;
        arr = nullptr;
    }
}


// 1. Додавання товару (розширення масиву)
void addProduct(Product*& arr, int& size) {
    Product* newArr = new Product[size + 1];

    // Копіюємо старі дані
    for (int i = 0; i < size; ++i) {
        newArr[i] = arr[i];
    }

    cout << "\nДодавання нового запису:\n";
    newArr[size] = createProduct();

    delete[] arr;
    arr = newArr;
    size++;
    cout << "[OK] Товар додано.\n";
}

// 2. Видалення товару (зменшення масиву)
void removeProduct(Product*& arr, int& size) {
    if (size == 0) {
        cout << "Список порожній.\n";
        return;
    }
    printArray(arr, size);
    int index = getValidInt("Введіть номер товару для видалення: ");

    if (index < 1 || index > size) {
        cout << "[Помилка] Невірний номер.\n";
        return;
    }
    index--;
    Product* newArr = new Product[size - 1];

    int j = 0;
    for (int i = 0; i < size; ++i) {
        if (i == index) continue;
        newArr[j] = arr[i];
        j++;
    }

    delete[] arr;
    arr = newArr;
    size--;
    cout << "[OK] Товар видалено.\n";
}

// 3. Редагування
void editProduct(Product* arr, int size) {
    if (size == 0) return;
    printArray(arr, size);
    int index = getValidInt("Введіть номер товару для редагування: ");
    if (index < 1 || index > size) {
        cout << "[Помилка] Невірний номер.\n";
        return;
    }
    // Перезаписуємо дані
    cout << "Введіть нові дані:\n";
    arr[index - 1] = createProduct();
    cout << "[OK] Оновлено.\n";
}

// 4. Сортування (Метод бульбашки)
void sortProducts(Product* arr, int size) {
    if (size < 2) return;

    cout << "Оберіть тип сортування:\n";
    cout << "1. За назвою (А-Я)\n";
    cout << "2. За загальною вартістю (ціна * кількість)\n";
    int choice = getValidInt("Ваш вибір: ");

    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            bool swapNeeded = false;

            if (choice == 1) {
                // Порівняння рядків
                if (arr[j].name > arr[j + 1].name) swapNeeded = true;
            }
            else if (choice == 2) {
                // Порівняння повної вартості
                double total1 = arr[j].price * arr[j].quantity;
                double total2 = arr[j + 1].price * arr[j + 1].quantity;
                if (total1 > total2) swapNeeded = true;
            }

            if (swapNeeded) {
                Product temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    cout << "[OK] Список відсортовано.\n";
}

// 5. Пошук за назвою
void findByName(const Product* arr, int size) {
    string searchName = getValidString("Введіть назву (або частину) для пошуку: ");
    bool found = false;

    cout << "\nРезультати пошуку:\n";
    for (int i = 0; i < size; ++i) {
        // Шукаємо, чи міститься введена назва у назві товару
        if (arr[i].name.find(searchName) != string::npos) {
            cout << "No " << (i + 1) << ". " << arr[i].name
                << " | " << arr[i].price << " грн | " << arr[i].quantity
                << " " << arr[i].unit << endl;
            found = true;
        }
    }
    if (!found) cout << "Нічого не знайдено.\n";
}

// 6. Фільтрація за ціною
void filterByPriceRange(const Product* arr, int size) {
    double minP = getValidDouble("Введіть мінімальну ціну: ");
    double maxP = getValidDouble("Введіть максимальну ціну: ");
    bool found = false;

    cout << "\nТовари в діапазоні [" << minP << " - " << maxP << "]:\n";
    for (int i = 0; i < size; ++i) {
        if (arr[i].price >= minP && arr[i].price <= maxP) {
            cout << "No " << (i + 1) << ". " << arr[i].name
                << " | " << arr[i].price << " грн\n";
            found = true;
        }
    }
    if (!found) cout << "Товарів у цьому діапазоні немає.\n";
}