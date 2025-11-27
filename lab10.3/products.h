#ifndef PRODUCTS_H
#define PRODUCTS_H

#include <string>
// СПИСОК ТОВАРІВ
struct Product {
    std::string name;
    double price;
    int quantity;
    std::string unit;
};

// Базові функції
Product createProduct();
Product* createArray(int size);
void fillArray(Product* arr, int size);
void printArray(const Product* arr, int size);
void saveToFile(const Product* arr, int size);
void loadFromFile(Product*& arr, int& size);
void cleanMemory(Product*& arr);
void addProduct(Product*& arr, int& size);      // Додати елемент
void removeProduct(Product*& arr, int& size);   // Видалити елемент
void editProduct(Product* arr, int size);       // Редагувати існуючий

// Сортування
void sortProducts(Product* arr, int size);

// Пошук та фільтрація
void findByName(const Product* arr, int size);
void filterByPriceRange(const Product* arr, int size);

#endif