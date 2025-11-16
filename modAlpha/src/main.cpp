#include <iostream>
#include <locale>
#include <codecvt>
#include "modAlphaCipher.h"

using namespace std;

void check(const wstring& Text, const wstring& key, const wstring& testName, bool destructCipherText = false)
{
    try {
        wstring cipherText;
        wstring decryptedText;
        modAlphaCipher cipher(key);
        cipherText = cipher.encrypt(Text);
        
        if (destructCipherText && !cipherText.empty())
            cipherText[0] = tolower(cipherText[0], locale("en_US.UTF-8"));
            
        decryptedText = cipher.decrypt(cipherText);
        
        wcout << L"=== " << testName << L" ===" << endl;
        wcout << L"Ключ: " << key << endl;
        wcout << L"Исходный текст: " << Text << endl;
        wcout << L"Зашифрованный: " << cipherText << endl;
        wcout << L"Расшифрованный: " << decryptedText << endl;
        
        if (Text == decryptedText)
            wcout << L"✓ Тест пройден\n";
        else
            wcout << L"✗ Ошибка!\n";
            
    } catch (const cipher_error& e) {
        wcout << L"Ошибка cipher_error: " << e.what() << endl;
    } catch (const exception& e) {
        wcout << L"Ошибка: " << e.what() << endl;
    }
    wcout << endl;
}

int main()
{
    setlocale(LC_ALL, "en_US.UTF-8");
    locale::global(locale("en_US.UTF-8"));
    wcout.imbue(locale("en_US.UTF-8"));
    
    // Тесты на русском языке
    check(L"ПРИВЕТМИР", L"КЛЮЧ", L"Русский текст 1");
    check(L"ПРОГРАММИРОВАНИЕ", L"ШИФР", L"Русский текст 2");
    
    // Тесты на английском языке
    check(L"HELLOWORLD", L"KEY", L"Английский текст 1");
    check(L"PROGRAMMING", L"CODE", L"Английский текст 2");
    
    // Тесты исключений
    check(L"ПРИВЕТМИР", L"", L"Пустой ключ");
    check(L"123", L"KEY", L"Текст без букв");
    
    return 0;
}
