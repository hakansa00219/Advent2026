#pragma once

#include <string>
#include <unordered_map>

class day2 {
	public:
		void Main();

};

int CalculateDistance(char c1, char c2, std::unordered_map<char, short>& table);
int GetTotalDistance(std::string& input);