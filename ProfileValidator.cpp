#include "ProfileValidator.h"
#include <cctype>

bool ProfileValidator::validateLogin(const std::string& login) {
    if (login.length() < 4 || login.length() > 12) {
        return false;
    }
    for (char c : login) {
        if (!std::isalnum(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

bool ProfileValidator::validatePassword(const std::string& password) {
    if (password.length() < 8) {
        return false;
    }
    bool hasUpper = false;
    bool hasLower = false;
    bool hasDigit = false;
    for (char c : password) {
        if (std::isupper(static_cast<unsigned char>(c))) hasUpper = true;
        if (std::islower(static_cast<unsigned char>(c))) hasLower = true;
        if (std::isdigit(static_cast<unsigned char>(c))) hasDigit = true;
    }
    return hasUpper && hasLower && hasDigit;
}

bool ProfileValidator::validateAge(int age) {
    return age >= 18 && age <= 120;
}
