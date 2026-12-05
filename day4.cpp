#include <iostream>
#include "day4.h"
#include "reader.h"
#include <sstream>

void day4::Main() 
{
	std::string input = Read("day4.txt");
	//loop through characters
	//add patterns with each characters 
	//rgbrgbrgbr
	// loop 1 - r || lowest is rrrr... check if line is continous rrrr...? if not
	// loop 2 - g || lowest is rgrgrg check if available it can be rgrgrg or rg?gr?
	// loop 3 - b || lowest is rgbrgb. check if hmm can be so lowest is 3

    std::stringstream stream(input);
    std::string line;

    while (std::getline(stream, line))
    {
        std::cout << line << std::endl;
        std::string linePart = "";
        for (int i = 0; i < line.size(); i++)
        {
            linePart += line[i];

            if (IsRepeated(line, linePart)) {
                break;
            }
        }

        std::cout << "lowest : " << linePart.size() << std::endl;
    }
}


bool IsRepeated(const std::string& input, const std::string& pattern)
{
    if (pattern.empty())
        return false;

    for (size_t i = 0; i < input.size(); i++)
    {
        char expected = pattern[i % pattern.size()];

        if (expected != '?' && expected != input[i])
            return false;
    }

    return true;
}