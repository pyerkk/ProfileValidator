#include "ProfileValidator.h"
#include <iostream>
#include <string>
#include <vector>
#include <fcntl.h>
#include <io.h>

struct TestResult {
    std::wstring name;
    bool passed;
};

std::vector<TestResult> results;

void runTest(const std::wstring& testName, bool condition) {
    if (condition) {
        std::wcout << L"[ УСПЕХ ] " << testName << L"\n";
        results.push_back({testName, true});
    } else {
        std::wcout << L"[ СБОЙ  ] " << testName << L"\n";
        results.push_back({testName, false});
    }
}

int main() {
    _setmode(_fileno(stdout), _O_U16TEXT);

    ProfileValidator validator;

    runTest(L"Логин: Корректное имя 'user123' должно пройти", validator.validateLogin("user123") == true);
    runTest(L"Логин: Слишком короткий 'abc' должен выдать сбой", validator.validateLogin("abc") == false);
    runTest(L"Логин: Слишком длинный 'verylongusername' должен выдать сбой", validator.validateLogin("verylongusername") == false);
    runTest(L"Логин: Спецсимволы 'user@!' должны выдать сбой", validator.validateLogin("user@!") == false);

    runTest(L"Пароль: Корректный 'Secured1' должен пройти", validator.validatePassword("Secured1") == true);
    runTest(L"Пароль: Слишком короткий 'Short1' должен выдать сбой", validator.validatePassword("Short1") == false);
    runTest(L"Пароль: Отсутствие цифр 'NoDigits' должно выдать сбой", validator.validatePassword("NoDigits") == false);
    runTest(L"Пароль: Отсутствие заглавных букв 'noupper123' должно выдать сбой", validator.validatePassword("noupper123") == false);

    runTest(L"Возраст: Корректный 25 лет должен пройти", validator.validateAge(25) == true);
    runTest(L"Возраст: Несовершеннолетний 17 лет должен выдать сбой", validator.validateAge(17) == false);
    runTest(L"Возраст: Слишком старый 121 год должен выдать сбой", validator.validateAge(121) == false);

    std::wcout << L"\n========================================\n";
    int passedCount = 0;
    for (const auto& res : results) {
        if (res.passed) passedCount++;
    }
    std::wcout << L"ВСЕГО ТЕСТОВ: " << results.size() << L" | ПРОШЛО: " << passedCount << L" | ОШИБОК: " << (results.size() - passedCount) << L"\n";
    std::wcout << L"========================================\n";

    return passedCount == static_cast<int>(results.size()) ? 0 : 1;
}
