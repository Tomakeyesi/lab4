#include "modAlphaCipher.h"
#include <locale>
#include <codecvt>
#include <algorithm>
#include <cwctype>

std::locale loc("ru_RU.UTF-8");

/**
 * @brief Конструктор с валидацией ключа
 * @param skey Ключ шифрования
 * @throw cipher_error Если ключ невалиден
 */
modAlphaCipher::modAlphaCipher(const std::wstring& skey)
{
    // Инициализация алфавита
    for (size_t i = 0; i < numAlpha.size(); i++) {
        alphaNum[numAlpha[i]] = i;
    }
    
    // Валидация и установка ключа
    key = convert(getValidKey(skey));
}

/**
 * @brief Валидация ключа
 * @param s Исходный ключ
 * @return Валидированный ключ
 * @throw cipher_error Если ключ пустой, содержит небуквенные символы или вырожден
 */
std::wstring modAlphaCipher::getValidKey(const std::wstring& s)
{
    if (s.empty())
        throw cipher_error("Empty key");
    
    std::wstring tmp(s);
    for (auto& c : tmp) {
        if (!isalpha(c, loc)) {
            throw cipher_error("Invalid key character");
        }
        if (islower(c, loc)) {
            c = toupper(c, loc);
        }
    }
    
    // Проверка на вырожденный ключ (только для ключей длиной > 1)
    if (tmp.size() > 1) {
        bool all_same = true;
        for (size_t i = 1; i < tmp.size(); i++) {
            if (tmp[i] != tmp[0]) {
                all_same = false;
                break;
            }
        }
        if (all_same) {
            throw cipher_error("Weak key - all characters are the same");
        }
    }
    
    return tmp;
}

/**
 * @brief Валидация открытого текста
 * @param s Исходный открытый текст
 * @return Очищенный текст
 * @throw cipher_error Если текст не содержит букв
 */
std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s)
{
    std::wstring tmp;
    for (auto c : s) {
        if (isalpha(c, loc)) {
            if (islower(c, loc))
                tmp.push_back(toupper(c, loc));
            else
                tmp.push_back(c);
        }
        // Игнорируем пробелы и другие символы
    }
    
    if (tmp.empty())
        throw cipher_error("Empty open text after removing non-alphabetic characters");
    
    return tmp;
}

/**
 * @brief Валидация зашифрованного текста
 * @param s Исходный зашифрованный текст
 * @return Валидированный шифротекст
 * @throw cipher_error Если текст пустой или содержит недопустимые символы
 */
std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s)
{
    if (s.empty())
        throw cipher_error("Empty cipher text");
    
    for (auto c : s) {
        if (!isupper(c, loc)) {
            throw cipher_error("Invalid cipher text - must contain only uppercase Russian letters");
        }
    }
    return s;
}

/**
 * @brief Шифрование открытого текста
 * @param open_text Текст для шифрования
 * @return Зашифрованная строка
 * @throw cipher_error Если текст невалиден
 */
std::wstring modAlphaCipher::encrypt(const std::wstring& open_text)
{
    std::vector<int> work = convert(getValidOpenText(open_text));
    
    for (size_t i = 0; i < work.size(); i++) {
        work[i] = (work[i] + key[i % key.size()]) % numAlpha.size();
    }
    
    return convert(work);
}

/**
 * @brief Дешифрование зашифрованного текста
 * @param cipher_text Текст для дешифрования
 * @return Расшифрованная строка
 * @throw cipher_error Если текст невалиден
 */
std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text)
{
    std::vector<int> work = convert(getValidCipherText(cipher_text));
    
    for (size_t i = 0; i < work.size(); i++) {
        work[i] = (work[i] + numAlpha.size() - key[i % key.size()]) % numAlpha.size();
    }
    
    return convert(work);
}

/**
 * @brief Преобразование строки в вектор чисел
 * @param s Строка для преобразования
 * @return Вектор числовых значений
 */
std::vector<int> modAlphaCipher::convert(const std::wstring& s)
{
    std::vector<int> result;
    for (wchar_t c : s) {
        if (c == L' ') {
            continue;
        }
        if (alphaNum.find(c) != alphaNum.end()) {
            result.push_back(alphaNum[c]);
        } else {
            // В этом месте не должно быть невалидных символов
            result.push_back(0);
        }
    }
    return result;
}

/**
 * @brief Преобразование вектора чисел в строку
 * @param v Вектор числовых значений
 * @return Строка из букв
 */
std::wstring modAlphaCipher::convert(const std::vector<int>& v)
{
    std::wstring result;
    for (int i : v) {
        if (i >= 0 && i < (int)numAlpha.size()) {
            result += numAlpha[i];
        } else {
            result += L'?';
        }
    }
    return result;
}
