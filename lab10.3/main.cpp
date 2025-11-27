#include <iostream>
#include <limits>
#include "products.h"
#include "utils.h"

#define NOMINMAX
#include <windows.h>


using namespace std;

//  МЕНЮ

void showMenu() {
    cout << "\n================================\n";
    cout << "1. Створити новий список\n";
    cout << "2. Показати всі товари\n";
    cout << "3. Зберегти у файл\n";
    cout << "4. Завантажити з файлу\n";
    cout << "--------------------------------\n";
    cout << "5. Додати товар\n";
    cout << "6. Видалити товар\n";
    cout << "7. Редагувати товар\n";
    cout << "--------------------------------\n";
    cout << "8. Сортувати список\n";
    cout << "9. Знайти за назвою\n";
    cout << "10. Фільтр за діапазоном цін\n";
    cout << "--------------------------------\n";
    cout << "0. Вихід\n";
    cout << "Ваш вибір: ";
}

int main() {
  SetConsoleCP(1251);
  SetConsoleOutputCP(1251);
    
    Product* products = nullptr;
    int count = 0;
    bool running = true;

    // меню

    while (running) {
        showMenu();
        int choice;
        while (!(cin >> choice)) {
            cout << "Введіть число: ";
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
        case 1:
            cleanMemory(products);
            count = getValidInt("Введіть кількість товарів: ");
            products = createArray(count);
            fillArray(products, count);
            break;
        case 2:
            printArray(products, count);
            break;
        case 3:
            if (products) saveToFile(products, count);
            else cout << "Список порожній.\n";
            break;
        case 4:
            loadFromFile(products, count);
            break;
        case 5: // Додавання
            addProduct(products, count);
            break;
        case 6: // Видалення
            removeProduct(products, count);
            break;
        case 7: // Редагування
            editProduct(products, count);
            break;
        case 8: // Сортування
            sortProducts(products, count);
            break;
        case 9: // Пошук
            if (products) findByName(products, count);
            else cout << "Список порожній.\n";
            break;
        case 10: // Фільтр
            if (products) filterByPriceRange(products, count);
            else cout << "Список порожній.\n";
            break;
        case 0:
            running = false;
            break;
        default:
            cout << "\n[!] Невірний вибір.\n";
        }
    }

    cleanMemory(products);
    return 0;
}