#include <string>

#pragma once
class day5 {
public:
	void Main();
};

void Do(std::string& base, std::string* input, int index);

void Add(std::string& base, const std::string& add);

void Multiply(std::string& base, const std::string& multiple);

void Divide(std::string& base, const std::string& division);

void Convert(std::string& base, const char from, const char to);

void Octal(std::string& base);

void Remove(std::string& base);
