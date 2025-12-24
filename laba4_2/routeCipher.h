#pragma once
#include <vector>
#include <string>
#include <stdexcept>
#include <locale>

/**
 * @brief Класс исключений для шифра табличной перестановки
 * @details Наследуется от std::invalid_argument
 */
class route_cipher_error : public std::invalid_argument {
public:
    /**
     * @brief Конструктор с std::string
     * @param what_arg Сообщение об ошибке
     */
    explicit route_cipher_error(const std::string& what_arg) :
        std::invalid_argument(what_arg) {}
    
    /**
     * @brief Конструктор с const char*
     * @param what_arg Сообщение об ошибке
     */
    explicit route_cipher_error(const char* what_arg) :
        std::invalid_argument(what_arg) {}
};

/**
 * @brief Класс для шифрования методом табличной перестановки
 * @details Реализует маршрутную перестановку с чтением по столбцам
 * @warning Реализация для русского алфавита
 */
class routeCipher
{
private:
    int columns; ///< Количество столбцов в таблице

    /**
     * @brief Валидация количества столбцов
     * @param cols Количество столбцов
     * @throw route_cipher_error Если количество столбцов невалидно
     */
    void validateColumns(int cols);
    
    /**
     * @brief Валидация открытого текста
     * @param s Исходный открытый текст
     * @return Очищенный текст в верхнем регистре
     * @throw route_cipher_error Если текст пустой или не содержит букв
     */
    std::wstring getValidOpenText(const std::wstring& s);
    
    /**
     * @brief Валидация зашифрованного текста
     * @param s Исходный зашифрованный текст
     * @return Валидированный шифротекст
     * @throw route_cipher_error Если текст невалиден
     */
    std::wstring getValidCipherText(const std::wstring& s);

public:
    routeCipher() = delete; ///< Удаленный конструктор по умолчанию
    
    /**
     * @brief Конструктор с параметром
     * @param cols Количество столбцов для перестановки
     * @throw route_cipher_error Если количество столбцов невалидно
     */
    routeCipher(int cols);

    /**
     * @brief Шифрование текста
     * @param text Текст для шифрования
     * @return Зашифрованная строка
     * @throw route_cipher_error Если текст невалиден
     */
    std::wstring encrypt(const std::wstring& text);
    
    /**
     * @brief Дешифрование текста
     * @param text Текст для дешифрования
     * @return Расшифрованная строка
     * @throw route_cipher_error Если текст невалиден
     */
    std::wstring decrypt(const std::wstring& text);
};
