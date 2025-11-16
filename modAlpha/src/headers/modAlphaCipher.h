#pragma once
#include <map>
#include <string>
#include <vector>
#include <locale>
#include <codecvt>
#include <stdexcept>

class cipher_error : public std::invalid_argument {
public:
    explicit cipher_error(const std::string& what_arg) : 
        std::invalid_argument(what_arg) {}
    explicit cipher_error(const char* what_arg) : 
        std::invalid_argument(what_arg) {}
};

class modAlphaCipher
{
private:
    std::wstring numAlpha = L"ABCDEFGHIJKLMNOPQRSTUVWXYZАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; // Английский + русский алфавит
    std::map<wchar_t, int> alphaNum;
    std::vector<int> key;
    std::vector<int> convert(const std::wstring& s);
    std::wstring convert(const std::vector<int>& v);
    
    // Вспомогательные методы для проверки символов
    bool isValidChar(wchar_t c);
    bool isUpperChar(wchar_t c);
    wchar_t toUpperChar(wchar_t c);
    
    // Прототипы методов валидации с inline
    inline std::wstring getValidKey(const std::wstring& s);
    inline std::wstring getValidOpenText(const std::wstring& s);
    inline std::wstring getValidCipherText(const std::wstring& s);
    
public:
    modAlphaCipher() = delete;
    modAlphaCipher(const std::wstring& skey);
    std::wstring encrypt(const std::wstring& open_text);
    std::wstring decrypt(const std::wstring& cipher_text);
};

// Реализация inline методов после объявления класса

inline bool modAlphaCipher::isValidChar(wchar_t c) {
    // Проверяем английские и русские буквы
    return (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') ||
           (c >= L'А' && c <= L'Я') || (c >= L'а' && c <= L'я') || 
           c == L'Ё' || c == L'ё';
}

inline bool modAlphaCipher::isUpperChar(wchar_t c) {
    // Проверяем прописные английские и русские буквы
    return (c >= L'A' && c <= L'Z') || (c >= L'А' && c <= L'Я') || c == L'Ё';
}

inline wchar_t modAlphaCipher::toUpperChar(wchar_t c) {
    // Преобразуем в прописные буквы
    if (c >= L'a' && c <= L'z') return c - L'a' + L'A';
    if (c >= L'а' && c <= L'я') return c - L'а' + L'А';
    if (c == L'ё') return L'Ё';
    return c;
}

inline std::wstring modAlphaCipher::getValidKey(const std::wstring& s)
{
    if (s.empty())
        throw cipher_error("Empty key");
    
    std::wstring tmp(s);
    for (auto & c:tmp) {
        if (!isValidChar(c))
            throw cipher_error("Invalid key");
        c = toUpperChar(c);
    }
    return tmp;
}

inline std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s)
{
    std::wstring tmp;
    for (auto c:s) {
        if (isValidChar(c)) {
            tmp.push_back(toUpperChar(c));
        }
    }
    if (tmp.empty())
        throw cipher_error("Empty open text");
    return tmp;
}

inline std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s)
{
    if (s.empty())
        throw cipher_error("Empty cipher text");
    
    for (auto c:s) {
        if (!isUpperChar(c))
            throw cipher_error("Invalid cipher text");
    }
    return s;
}
