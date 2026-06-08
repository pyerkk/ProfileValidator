#pragma once
#include <string>

class ProfileValidator {
public:
    bool validateLogin(const std::string& login);
    bool validatePassword(const std::string& password);
    bool validateAge(int age);
};
