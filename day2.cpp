#include "day2.h"
#include <string>
#include "reader.h"
#include <unordered_map>
#include <iostream>
#include <algorithm>



std::unordered_map<char, short> colors =
{
	{ 'r', 1 },
	{ 'o', 2 },
	{ 'y', 3 },
	{ 'g', 4 },
	{ 'b', 5 },
	{ 'v', 6 },
};

void day2::Main()
{
	std::string input = Read("day2.txt");

	std::string repeatingPattern = "roygbv";


	int part1_totalDistance = GetTotalDistance(input);

	std::cout << "Part1, total dist: " << part1_totalDistance << std::endl;

	std::string input2 = input;

	std::sort(input2.begin(), input2.end(),[](char a, char b)
		{
			if (a == 'r' && b == 'r')
				return false;
			if (a == 'r')
				return true;
			if (b == 'r')
				return false;
			else
				return colors[a] > colors[b];
		});

	int part2_totalDistance = GetTotalDistance(input2);

	std::cout << "Part2, total dist: " << part2_totalDistance << std::endl;
}

int CalculateDistance(char c1, char c2, std::unordered_map<char,short>& table) {
	int dist = table[c2] - (table[c1] % 6);
	dist = (dist + 6) % 6;
	return dist == 0 ? 6 : dist;
}


int GetTotalDistance(std::string& input) {
	char startColor = 'r';
	char currentColor = startColor;
	int totalDistance = 0;

	for (size_t i = 0; i < input.size(); i++)
	{
		int nextDist = CalculateDistance(currentColor, input[i], colors);

		std::cout << input[i] << " next dist: " << nextDist << std::endl;

		totalDistance += nextDist;

		currentColor = input[i];
	}

	return totalDistance;
}

