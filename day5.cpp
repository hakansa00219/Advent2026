#include "day5.h"
#include "reader.h"
#include <sstream>
#include <string>
#include <iostream>
#include <unordered_set>

void day5::Main() {
	//[9] [bksp] [*9] [/2] [*5] [oct] [1->9] [0->2] [3]
	//std::string test[] = { "9", "*9", "/2", "1->9", "oct", "bksp" };
	std::string input[] = { "9", "bksp", "*9", "/2", "*5", "oct", "1->9", "0->2", "3"};
	
	int base = sizeof(input) / sizeof(input[0]);

	std::unordered_set<int> uniqueNumbers;

	for (int i = 0; i < base * base * base; i++) {
		int a = i / (base * base);
		int b = (i / base) % base;
		int c = i % base;

		
		std::string base = "0";
		Do(base, input, a);
		Do(base, input, b);
		Do(base, input, c);

		std::cout << a << b << c << ": " << base << '\n';

		uniqueNumbers.insert(std::stoi(base));

		base = "0";
	}

	int total = 0;

	for (int num : uniqueNumbers) {
		total += num;
	}

	std::cout << "Total Added: " << total << "\n";
	
}
void Do(std::string& base, std::string* input, int index) {
	switch (index) {
		case 0:
			Add(base, input[index]);
			break;
		case 1:
			Remove(base);
			//Multiply(base, input[index].substr(1, 1));
			break;
		case 2:
			//Divide(base, input[index].substr(1, 1));
			Multiply(base, input[index].substr(1, 1));
			break;
		case 3:
			Divide(base, input[index].substr(1, 1));
			//Convert(base, input[index][0], input[index][3]);
			break;
		case 4:
			Multiply(base, input[index].substr(1, 1));
			//Octal(base);
			break;
		case 5:
			Octal(base);
			//Remove(base);
		case 6:
			Convert(base, input[index][0], input[index][3]);
			break;
		case 7:
			Convert(base, input[index][0], input[index][3]);
			break;
		case 8:
			Add(base, input[index]);
			break;

		default:
			break;
	}
}

void Add(std::string& base, const std::string& add) {
	if (base == "0")
		base = add;
	else
		base += add;
}
void Multiply(std::string& base, const std::string& multiple) {
	base = std::to_string(std::stoi(base) * std::stoi(multiple));
}
void Divide(std::string& base, const std::string& division) {
	base = std::to_string(std::stoi(base) / std::stoi(division));
}
void Convert(std::string& base, const char from, const char to) {
	for (int i = 0; i < base.size(); i++) {
		if (base[i] == from)
			base[i] = to;
	}
}

void Octal(std::string& base) {
	std::stringstream ss;
	ss << std::oct << stoi(base);
	base = ss.str();
}

void Remove(std::string& base) {
	if (base.length() == 1)
		base = "0";
	else
		base.pop_back();
}