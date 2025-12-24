#pragma once
#include <vector>
#include <string>
#include <map>
#include <locale>
#include <stdexcept>
#include <algorithm>

/**
 * @brief Класс исключений для шифра Гронсфельда
 * @details Наследуется от std::invalid_argument для обработки ошибок шифрования
 */
class cipher_error : public std::invalid_argument {
public:
    /**
     * @brief Конструктор с std::string
     * @param what_arg Сообщение об ошибке
     */
    explicit cipher_error(const std::string& what_arg) :
        std::invalid_argument(what_arg) {}
    
    /**
     * @brief Конструктор с const char*
     * @param what_arg Сообщение об ошибке
     */
    explicit cipher_error(const char* what_arg) :
        std::invalid_argument(what_arg) {}
};

/**
 * @brief Класс для шифрования методом Гронсфельда
 * @details Реализует шифрование и дешифрование текста методом Гронсфельда
 *          для русского алфавита. Ключ устанавливается в конструкторе.
 * @warning Реализация только для русского языка
 */
class modAlphaCipher
{
private:
    std::wstring numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Алфавит для шифрования
    std::map<wchar_t, int> alphaNum; ///< Отображение буква -> число
    std::vector<int> key; ///< Ключ шифрования в числовом формате

    /**
     * @brief Преобразование строки в вектор чисел
     * @param s Строка для преобразования
     * @return Вектор числовых значений букв
     */
    std::vector<int> convert(const std::wstring& s);
    
    /**
     * @brief Преобразование вектора чисел в строку
     * @param v Вектор числовых значений
     * @return Строка из букв
     */
    std::wstring convert(const std::vector<int>& v);
    
    /**
     * @brief Валидация ключа шифрования
     * @param s Исходный ключ
     * @return Валидированный ключ в верхнем регистре
     * @throw cipher_error Если ключ пустой, содержит небуквенные символы или вырожден
     */
    std::wstring getValidKey(const std::wstring& s);
    
    /**
     * @brief Валидация открытого текста
     * @param s Исходный открытый текст
     * @return Очищенный текст в верхнем регистре
     * @throw cipher_error Если текст не содержит букв после очистки
     */
    std::wstring getValidOpenText(const std::wstring& s);
    
    /**
     * @brief Валидация зашифрованного текста
     * @param s Исходный зашифрованный текст
     * @return Валидированный шифротекст
     * @throw cipher_error Если текст пустой или содержит недопустимые символы
     */
    std::wstring getValidCipherText(const std::wstring& s);

public:
    modAlphaCipher() = delete; ///< Удаленный конструктор по умолчанию
    
    /**
     * @brief Конструктор с ключом
     * @param skey Ключ для шифрования
     * @throw cipher_error Если ключ невалиден
     */
    modAlphaCipher(const std::wstring& skey);
    
    /**
     * @brief Шифрование открытого текста
     * @param open_text Открытый текст для шифрования
     * @return Зашифрованная строка
     * @throw cipher_error Если текст пустой или не содержит букв
     */
    std::wstring encrypt(const std::wstring& open_text);
    
    /**
     * @brief Дешифрование зашифрованного текста
     * @param cipher_text Зашифрованный текст
     * @return Расшифрованная строка
     * @throw cipher_error Если текст пустой или содержит недопустимые символы
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};
