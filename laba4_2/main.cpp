/**
 * @file main.cpp
 * @brief Демонстрационная программа для шифра табличной перестановки
 * @author Чернышев Р.Р.
 * @version 1.0
 * @date 24.12.2025
 * @copyright ИБСТ ПГУ
 * @warning Это учебный пример
 * 
 * @details Программа реализует шифрование методом маршрутной перестановки.
 *          Текст записывается в таблицу по строкам, а читается по столбцам
 *          справа налево. Поддерживаются русские буквы.
 * 
 * @note Алгоритм работы:
 *       1. Пользователь вводит количество столбцов
 *       2. Вводится текст для шифрования
 *       3. Текст записывается в таблицу построчно
 *       4. Таблица читается по столбцам справа налево
 *       5. Результат выводится на экран
 */

#include "routeCipher.h"
#include <locale>
#include <iostream>
#include <string>
#include <limits>

using namespace std;

/**
 * @brief Очищает экран консоли
 */
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/**
 * @brief Отображает главное меню программы
 * @return Выбор пользователя (1-4)
 */
int showMenu() {
    clearScreen();
    wcout << L"==========================================" << endl;
    wcout << L"  ШИФР ТАБЛИЧНОЙ ПЕРЕСТАНОВКИ - МЕНЮ     " << endl;
    wcout << L"==========================================" << endl;
    wcout << L"1. Зашифровать текст" << endl;
    wcout << L"2. Расшифровать текст" << endl;
    wcout << L"3. Показать пример работы" << endl;
    wcout << L"4. Выход" << endl;
    wcout << L"==========================================" << endl;
    wcout << L"Выберите действие: ";
    
    int choice;
    wcin >> choice;
    wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
    return choice;
}

/**
 * @brief Запрашивает количество столбцов у пользователя
 * @return Количество столбцов (положительное целое число)
 * 
 * @details Проверяет ввод на валидность и перезапрашивает при ошибке
 */
int getColumnsFromUser() {
    int cols;
    while (true) {
        wcout << L"Введите количество столбцов (1-100): ";
        wcin >> cols;
        
        if (wcin.fail()) {
            wcin.clear();
            wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
            wcout << L"Ошибка: введите целое число!" << endl;
            continue;
        }
        
        wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
        
        try {
            // Создаем временный объект для проверки
            routeCipher testCipher(cols);
            return cols;
        } catch (const route_cipher_error& e) {
            wcout << L"Ошибка: " << string_to_wstring(e.what()) << endl;
            wcout << L"Пожалуйста, попробуйте снова." << endl;
        }
    }
}

/**
 * @brief Запрашивает текст для шифрования
 * @return Текст в виде wstring
 */
wstring getOpenTextFromUser() {
    wstring text;
    wcout << L"Введите текст для шифрования: ";
    getline(wcin, text);
    return text;
}

/**
 * @brief Запрашивает зашифрованный текст
 * @return Шифротекст в виде wstring
 */
wstring getCipherTextFromUser() {
    wstring text;
    wcout << L"Введите зашифрованный текст: ";
    getline(wcin, text);
    return text;
}

/**
 * @brief Преобразует строку string в строку wstring
 * @param str Строка в формате string
 * @return Строка в формате wstring
 */
wstring string_to_wstring(const string& str) {
    wstring result;
    for (char c : str) {
        result += static_cast<wchar_t>(c);
    }
    return result;
}

/**
 * @brief Демонстрирует пример работы шифра
 */
void showExample() {
    clearScreen();
    wcout << L"==========================================" << endl;
    wcout << L"        ПРИМЕР РАБОТЫ ШИФРА               " << endl;
    wcout << L"==========================================" << endl;
    
    wcout << endl << L"Описание алгоритма:" << endl;
    wcout << L"1. Текст записывается в таблицу по строкам" << endl;
    wcout << L"2. Таблица читается по столбцам справа налево" << endl;
    wcout << L"3. Дешифрование выполняет обратную операцию" << endl;
    
    wcout << endl << L"Пример 1 (4 столбца):" << endl;
    wcout << L"Текст: АБВГДЕЁЖ" << endl;
    wcout << L"Таблица 4x3:" << endl;
    wcout << L"А Б В Г" << endl;
    wcout << L"Д Е Ё Ж" << endl;
    wcout << L"Чтение справа налево: Г Ж В Ё Б Е А Д" << endl;
    
    try {
        routeCipher cipher1(4);
        wstring encrypted1 = cipher1.encrypt(L"АБВГДЕЁЖ");
        wstring decrypted1 = cipher1.decrypt(encrypted1);
        
        wcout << L"Результат шифрования: " << encrypted1 << endl;
        wcout << L"Результат дешифрования: " << decrypted1 << endl;
    } catch (const route_cipher_error& e) {
        wcout << L"Ошибка: " << string_to_wstring(e.what()) << endl;
    }
    
    wcout << endl << L"Пример 2 (3 столбца):" << endl;
    wcout << L"Текст: АБВГДЕ" << endl;
    wcout << L"Таблица 3x3:" << endl;
    wcout << L"А Б В" << endl;
    wcout << L"Г Д Е" << endl;
    wcout << L"Чтение справа налево: В Е Б Д А Г" << endl;
    
    try {
        routeCipher cipher2(3);
        wstring encrypted2 = cipher2.encrypt(L"АБВГДЕ");
        wstring decrypted2 = cipher2.decrypt(encrypted2);
        
        wcout << L"Результат шифрования: " << encrypted2 << endl;
        wcout << L"Результат дешифрования: " << decrypted2 << endl;
    } catch (const route_cipher_error& e) {
        wcout << L"Ошибка: " << string_to_wstring(e.what()) << endl;
    }
    
    wcout << endl << L"Нажмите Enter для продолжения...";
    wcin.get();
}

/**
 * @brief Основная функция программы
 * @return Код завершения программы
 * 
 * @details Управляет взаимодействием с пользователем через консольное меню.
 *          Обрабатывает ввод данных, вызов методов шифрования/дешифрования
 *          и вывод результатов.
 */
int main()
{
    // Настройка локали для поддержки русского языка
    std::locale::global(std::locale("ru_RU.UTF-8"));
    std::wcout.imbue(std::locale("ru_RU.UTF-8"));
    std::wcin.imbue(std::locale("ru_RU.UTF-8"));
    
    bool running = true;
    
    while (running) {
        int choice = showMenu();
        
        switch (choice) {
            case 1: { // Шифрование
                clearScreen();
                wcout << L"=== ШИФРОВАНИЕ ТЕКСТА ===" << endl << endl;
                
                int columns = getColumnsFromUser();
                wstring text = getOpenTextFromUser();
                
                try {
                    routeCipher cipher(columns);
                    wstring encrypted = cipher.encrypt(text);
                    
                    wcout << endl << L"Результат шифрования: " << endl;
                    wcout << L"Количество столбцов: " << columns << endl;
                    wcout << L"Исходный текст: " << text << endl;
                    wcout << L"Зашифрованный текст: " << encrypted << endl;
                    
                    // Показываем таблицу (упрощенная визуализация)
                    wcout << endl << L"Визуализация (первые 20 символов):" << endl;
                    int len = min(static_cast<int>(text.length()), 20);
                    for (int i = 0; i < len; i++) {
                        wcout << text[i] << L" ";
                        if ((i + 1) % columns == 0) {
                            wcout << endl;
                        }
                    }
                    if (len % columns != 0) wcout << endl;
                    
                } catch (const route_cipher_error& e) {
                    wcout << L"Ошибка при шифровании: " << string_to_wstring(e.what()) << endl;
                }
                
                wcout << endl << L"Нажмите Enter для продолжения...";
                wcin.get();
                break;
            }
            
            case 2: { // Дешифрование
                clearScreen();
                wcout << L"=== ДЕШИФРОВАНИЕ ТЕКСТА ===" << endl << endl;
                
                int columns = getColumnsFromUser();
                wstring cipherText = getCipherTextFromUser();
                
                try {
                    routeCipher cipher(columns);
                    wstring decrypted = cipher.decrypt(cipherText);
                    
                    wcout << endl << L"Результат дешифрования: " << endl;
                    wcout << L"Количество столбцов: " << columns << endl;
                    wcout << L"Зашифрованный текст: " << cipherText << endl;
                    wcout << L"Расшифрованный текст: " << decrypted << endl;
                } catch (const route_cipher_error& e) {
                    wcout << L"Ошибка при дешифровании: " << string_to_wstring(e.what()) << endl;
                }
                
                wcout << endl << L"Нажмите Enter для продолжения...";
                wcin.get();
                break;
            }
            
            case 3: { // Пример работы
                showExample();
                break;
            }
            
            case 4: { // Выход
                running = false;
                wcout << L"Выход из программы..." << endl;
                break;
            }
            
            default:
                wcout << L"Неверный выбор. Пожалуйста, выберите от 1 до 4." << endl;
                wcout << L"Нажмите Enter для продолжения...";
                wcin.get();
                break;
        }
    }
    
    return 0;
}
