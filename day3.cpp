#include "reader.h"
#include "day3.h"
#include <iostream>
#include <tuple>


char tree = '#';
char ground = '.';

void day3::Main() {
	std::string input = Read("day3.txt");

	int squareCount = 0;
	int squareCountPart1 = 0;
	int squareCountPart2 = 0;
	int rows = 141;
	int cols = 142;

	for (int y = 0; y < rows; y++) {
		for (int x = 0; x < cols; x++) {
			char current = input[y * cols + x];

			//std::cout << y * cols + x << current << std::endl;

			if (current == tree) {
				auto squareCount = CheckPossibleTrees(y, x, cols, rows, input);
				squareCountPart1 += std::get<0>(squareCount);
				squareCountPart2 += std::get<1>(squareCount);

				squareCount = { 0,0 };
			}
		}
	}

	std::cout << "Part1, Square: " << squareCountPart1 << std::endl;
	std::cout << "Part2, Square: " << squareCountPart2 << std::endl;
}

//.A...
//....B   A(0,1)  B(1,4) C(4,3) D(3,0) 
//.....      --> (1,3) -> (3,-1) -> (-1,-3) -> (-3,1)
//D....            (x,y) --> (y,-x) -> (-x,-y) -> (-y,x) -> (x,y)
//...C.
std::tuple<int,int> CheckPossibleTrees(int y, int x, int cols, int rows, std::string& input) {
	
	std::tuple<int, int> totalTree = { 0,0 };
	for (int j = y; j < rows; j++)
	{
		for (int i = x + 1; i < rows; i++) 
		{
			//std::cout << y * cols + i << std::endl;
			if (input[j * cols + i] == tree) {

			    // A(x,y) B(i,j) C(i + j - y, j + x - i), D(j - y + x, x - i + y)
				// A(0,1) B(1,4) C(
				int gapY = j - y;
				int gapX = i - x;

				int rotatedOnceY = i - x; //3
				int rotatedOnceX = y - j; //-1
				
				int onceY = j + rotatedOnceY;
				int onceX = i + rotatedOnceX;

				int rotatedTwiceY = y - j; //-1
				int rotatedTwiceX = x - i; //-3

				int twiceY = onceY + rotatedTwiceY;
				int twiceX = onceX + rotatedTwiceX;
				

				if (onceX < 0 || onceY < 0 || twiceX < 0 || twiceY < 0) continue;
				if (onceX >= rows || twiceX >= rows || onceY >= cols - 1 || twiceY >= cols - 1) continue;

				//std::cout << "(" << x << "," << y << ")" << std::endl;
				//std::cout << "(" << i << "," << j << ")" << std::endl;
				//std::cout << "(" << onceX << "," << onceY << ")" << std::endl;
				//std::cout << "(" << twiceX << "," << twiceY << ")" << std::endl;

				if (input[onceY * cols + onceX] == tree && input[twiceY * cols + twiceX] == tree)
				{
					std::cout << "Square found!" << std::endl;
					if (j == y)
						std::get<0>(totalTree)++;

					std::get<1>(totalTree)++;
				}
			}
		}
		
	}

	return totalTree;
}
