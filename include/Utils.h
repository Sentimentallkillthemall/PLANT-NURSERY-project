#pragma once

#include <string>
#include <string_view>
#include <vector>

// Текущая дата ПК в формате "YYYY-MM-DD"
std::string todayDate();

// Дата + n дней (n может быть отрицательным), формат "YYYY-MM-DD"
std::string addDays(std::string_view date, int n);

// true, если a < b (строковое сравнение корректно для "YYYY-MM-DD")
bool dateBefore(std::string_view a, std::string_view b);

// Разница в днях: to - from (может быть отрицательной)
int daysBetween(std::string_view from, std::string_view to);

// Международный телефон: +код страны (1-3 цифры, первая не 0), далее 1-5 групп по 1-4 цифры через дефис или пробел
bool isValidPhone(std::string_view phone);

// Разбиение строки по пробелам с учётом кавычек: "..." — один токен, "" внутри — экранированная кавычка
std::vector<std::string> tokenizeQuoted(std::string_view s);
