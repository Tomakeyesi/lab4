/**
 * @file
 * @brief Тестирование модуля шифра Гронсфельда
 * @author Чернышев Р.Р.
 * @version 1.0
 * @date 24.12.2025
 * @copyright ИБСТ ПГУ
 *
 * @details Программа демонстрирует работу шифра Гронсфельда для русского алфавита.
 *          Реализованы шифрование и дешифрование текста с использованием ключа.
 *          Программа поддерживает русские буквы, включая букву 'Ё'.
 * 
 * @note Для корректной работы необходима локаль ru_RU.UTF-8
 * @see modAlphaCipher
 */

#include "modAlphaCipher.h"
#include <locale>
#include <iostream>
#include <codecvt>
#include <string>

using namespace std;

/**
 * @brief Преобразует строку wstring в строку string с использованием UTF-8
 * @param wstr Строка в формате wstring (широкие символы)
 * @return Строка в формате string (UTF-8)
 * 
 * @details Используется для вывода результатов на консоль
 */
string wstring_to_string(const wstring& wstr) {
    wstring_convert<codecvt_utf8<wchar_t>> converter;
    return converter.to_bytes(wstr);
}

/**
 * @brief Преобразует строку string в строку wstring с использованием UTF-8
 * @param str Строка в формате string (UTF-8)
 * @return Строка в формате wstring (широкие символы)
 * 
 * @details Используется для преобразования пользовательского ввода
 */
wstring string_to_wstring(const string& str) {
    wstring_convert<codecvt_utf8<wchar_t>> converter;
    return converter.from_bytes(str);
}

/**
 * @brief Очищает экран консоли (кроссплатформенная реализация)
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
    wcout << L"    ШИФР ГРОНСФЕЛЬДА - ГЛАВНОЕ МЕНЮ      " << endl;
    wcout << L"==========================================" << endl;
    wcout << L"1. Зашифровать текст" << endl;
    wcout << L"2. Расшифровать текст" << endl;
    wcout << L"3. Показать пример работы" << endl;
    wcout << L"4. Выход" << endl;
    wcout << L"==========================================" << endl;
    wcout << L"Выберите действие: ";
    
    int choice;
    wcin >> choice;
    wcin.ignore(); // Очистка буфера
    return choice;
}

/**
 * @brief Запрашивает у пользователя ключ шифрования
 * @return Ключ в виде wstring
 * 
 * @details Проверяет ключ на валидность и перезапрашивает при ошибке
 */
wstring getKeyFromUser() {
    wstring key;
    while (true) {
        wcout << L"Введите ключ (только русские буквы): ";
        getline(wcin, key);
        
        try {
            modAlphaCipher testCipher(key); // Проверка ключа
            return key;
        } catch (const cipher_error& e) {
            wcout << L"Ошибка в ключе: " << string_to_wstring(e.what()) << endl;
            wcout << L"Пожалуйста, попробуйте снова." << endl;
        }
    }
}

/**
 * @brief Запрашивает у пользователя текст для шифрования
 * @return Текст в виде wstring
 */
wstring getOpenTextFromUser() {
    wstring text;
    wcout << L"Введите текст для шифрования: ";
    getline(wcin, text);
    return text;
}

/**
 * @brief Запрашивает у пользователя зашифрованный текст
 * @return Шифротекст в виде wstring
 */
wstring getCipherTextFromUser() {
    wstring text;
    wcout << L"Введите зашифрованный текст (только прописные русские буквы): ";
    getline(wcin, text);
    return text;
}

/**
 * @brief Демонстрирует пример работы шифра
 */
void showExample() {
    clearScreen();
    wcout << L"==========================================" << endl;
    wcout << L"        ПРИМЕР РАБОТЫ ШИФРА               " << endl;
    wcout << L"==========================================" << endl;
    
    // Пример 1
    wcout << endl << L"Пример 1:" << endl;
    wstring key1 = L"ПАРОЛЬ";
    wstring text1 = L"ПРИВЕТМИР";
    
    wcout << L"Ключ: " << key1 << endl;
    wcout << L"Исходный текст: " << text1 << endl;
    
    try {
        modAlphaCipher cipher1(key1);
        wstring encrypted1 = cipher1.encrypt(text1);
        wstring decrypted1 = cipher1.decrypt(encrypted1);
        
        wcout << L"Зашифрованный: " << encrypted1 << endl;
        wcout << L"Расшифрованный: " << decrypted1 << endl;
    } catch (const cipher_error& e) {
        wcout << L"Ошибка: " << string_to_wstring(e.what()) << endl;
    }
    
    // Пример 2
    wcout << endl << L"Пример 2:" << endl;
    wstring key2 = L"ШИФР";
    wstring text2 = L"СЕКРЕТНОЕСООБЩЕНИЕ";
    
    wcout << L"Ключ: " << key2 << endl;
    wcout << L"Исходный текст: " << text2 << endl;
    
    try {
        modAlphaCipher cipher2(key2);
        wstring encrypted2 = cipher2.encrypt(text2);
        wstring decrypted2 = cipher2.decrypt(encrypted2);
        
        wcout << L"Зашифрованный: " << encrypted2 << endl;
        wcout << L"Расшифрованный: " << decrypted2 << endl;
    } catch (const cipher_error& e) {
        wcout << L"Ошибка: " << string_to_wstring(e.what()) << endl;
    }
    
    wcout << endl << L"Нажмите Enter для продолжения...";
    wcin.get();
}

/**
 * @brief Основная функция программы
 * @return Код завершения программы
 * 
 * @details Управляет главным меню и вызывает соответствующие функции
 *          для шифрования, дешифрования и демонстрации примеров.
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
                
                wstring key = getKeyFromUser();
                wstring text = getOpenTextFromUser();
                
                try {
                    modAlphaCipher cipher(key);
                    wstring encrypted = cipher.encrypt(text);
                    
                    wcout << endl << L"Результат шифрования: " << endl;
                    wcout << L"Ключ: " << key << endl;
                    wcout << L"Исходный текст: " << text << endl;
                    wcout << L"Зашифрованный текст: " << encrypted << endl;
                } catch (const cipher_error& e) {
                    wcout << L"Ошибка при шифровании: " << string_to_wstring(e.what()) << endl;
                }
                
                wcout << endl << L"Нажмите Enter для продолжения...";
                wcin.get();
                break;
            }
            
            case 2: { // Дешифрование
                clearScreen();
                wcout << L"=== ДЕШИФРОВАНИЕ ТЕКСТА ===" << endl << endl;
                
                wstring key = getKeyFromUser();
                wstring cipherText = getCipherTextFromUser();
                
                try {
                    modAlphaCipher cipher(key);
                    wstring decrypted = cipher.decrypt(cipherText);
                    
                    wcout << endl << L"Результат дешифрования: " << endl;
                    wcout << L"Ключ: " << key << endl;
                    wcout << L"Зашифрованный текст: " << cipherText << endl;
                    wcout << L"Расшифрованный текст: " << decrypted << endl;
                } catch (const cipher_error& e) {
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
