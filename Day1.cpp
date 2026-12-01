#include "Day1.h"
#include <iostream>
#include <sstream>
#include "reader.h"
#include <unordered_map>
#include <algorithm>

void Day1::Main()
{
	std::string input = Read("day1.txt");

	std::stringstream stream(input);
	std::string line;

	std::unordered_map<std::string, int> items;

	while (std::getline(stream, line))
	{
		std::cout << line << std::endl;
		items[line]++;
	}

	std::vector<std::pair<std::string, int>> sorted(items.begin(), items.end());

	std::sort(sorted.begin(), sorted.end(),
		[](auto& a, auto& b) {
			return a.second > b.second;
		});

	int counter = 1;
	int multipleFirstThree = 1;
	int multipleLastThree = 1;
	for (const auto& item : sorted)
	{
		std::cout << item.first << " : " << item.second << std::endl;

		if (counter <= 3) {
			multipleFirstThree *= stoi(item.first);	
		}
		if (counter > sorted.size() - 3) {
			std::cout << item.first << std::endl;
			multipleLastThree *= stoi(item.first);
		}
			

		counter++;
		
	}

	std::cout << "Part1: " << multipleFirstThree << std::endl;
	std::cout << "Part2: " << multipleLastThree << std::endl;

	//std::cout << items << std::endl;
}