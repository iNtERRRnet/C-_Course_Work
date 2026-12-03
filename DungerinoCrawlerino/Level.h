#pragma once

// from https ://stackoverflow.com/questions/79839478/including-windows-h-is-producing-errors-of-byte-ambiguous-symbol
#ifdef _WIN32
// Windows has a symbol byte that conflicts with Standard C++17 or newer
// std::byte if you've used "using namespace std".  If you're not willing
// to entirely change your software to eliminate the using, one solution
// is to define this flag before Windows.h might be included.
#define WIN32_LEAN_AND_MEAN 0
#endif

#include <windows.h>
#include "Tile.h"
#include "Enemy.h"
#include <vector>
#include <iostream>
#include <stdexcept>
#include <random>
#include <string>
using namespace std;

class Level
{
	//from https://cplusplus.com/reference/random/
	mt19937 generator{ random_device{}() };
	uniform_int_distribution<int> distribution{ 1, 100 };

	protected:
		int width;
		int height;
		int monsterLevel;
		vector<vector<Tile>> map;
		int startX;
		int startY;
		int currentX;
		int currentY;
		int safeX;
		int safeY;
		int counter = 0;
		string enemyNames[4] = { "Slime", "Goblin", "Skeleton", "Bandit" };

	public:
		Level(int width, int height, int monsterLevel, int startX, int startY)
		{
			this->width = width;
			this->height = height;
			this->monsterLevel = monsterLevel;
			//from https://stackoverflow.com/questions/17663186/initializing-a-two-dimensional-stdvector
			this->map = vector<vector<Tile>>(height, vector<Tile>(width, Tile("empty")));
			this->startX = startX;
			this->startY = startY;
			this->currentX = startX;
			this->currentY = startY;
		}

		~Level()
		{
			//from https://www.geeksforgeeks.org/cpp/how-to-delete-multiple-elements-from-vector-in-cpp/
			map.clear();
		}

		virtual void bossEncounter(Enemy* enemy)
		{

		}

		virtual void chest()
		{

		}

		//uses RNG to determine enemy encounters and then returns 2 values: a bool and an Eenemy object
		bool enemyEncounter(Enemy * enemy)
		{
			double dice_roll = distribution(generator);

			//first two check for bosses or chests
			if(currentX == 1 && currentY == 8)
			{
				bossEncounter(enemy);
				return true;
			}
			else if(currentX == 1 && currentY == 6)
			{
				chest();
				return false;
			}
			//uses two condition: one for randon encounters and one for forced after the player hasn't encountered one in a while
			else if((dice_roll >= 75 && counter >= 3) || counter == 7)
			{
				counter = 0;
				//from https://cplusplus.com/reference/random/
				static uniform_int_distribution<size_t> enemyNameDistribution{ 0, 3 };
				//defines the returnable enemy object
				*enemy = Enemy(enemyNames[enemyNameDistribution(generator)], 100, 0, 1, 10, monsterLevel);
				return true;
			}
			else
			{
				counter++;
				return false;
			}
		}

		void printLevelMap()
		{
			for(int i = -1; i < 2; i++)
			{
				for(int j = -1; j < 2; j++)
				{
					try
					{
						//from https://www.geeksforgeeks.org/cpp/vector-at-in-cpp-stl/
						map.at(currentY + i).at(currentX + j).setHasVisited(true);
					}
					//catches out of bounds exceptions if at() throws them
					catch(const out_of_range&)
					{
						continue;
					}
				}
			}

			//prints the map tiles in the console depending on the name of the tiles in the vector
			for(int y = 0; y < map.size(); y++)
			{
				for(int x = 0; x < map[y].size(); x++)
				{
					if(map[y][x].getName() == "Character")
					{
						cout << "[@]";
					}
					else if(map[y][x].getHasVisited() == false)
					{
						cout << "[?]";
					}
					else if(map[y][x].getName() == "Wall")
					{
						cout << "[#]";
					}
					else if(map[y][x].getName() == "Door")
					{
						cout << "[/]";
					}
					else if(map[y][x].getName() == "Chest")
					{
						cout << "[X]";
					}
					else if (map[y][x].getName() == "Stairs")
					{
						cout << "[O]";
					}
					else
					{
						cout << "[ ]";
					}
				}
				cout << endl;
			}
			cout << "-------------------------------" << endl
				<< "W/A/S/D - move" << endl
				<< "R - restore HP and MP" << endl
				<< "-------------------------------" << endl;
		}

		void move(char key)
		{
			try
			{
				//defines safe X and Y values to return to if out of bounds is thrown
				safeX = currentX;
				safeY = currentY;

				if(key == 'W')
				{
					if(map[currentY - 1][currentX].getName() == "Wall")
					{
						//throws an exception that is cought in the main() function to prevent enemy encounters
						throw 1;
					}
					else
					{
						map[currentY][currentX].setName("empty");
						currentY--;
						map[currentY][currentX].setName("Character");
					}
				}
				else if(key == 'A')
				{
					if(map[currentY][currentX - 1].getName() == "Wall")
					{
						throw 1;
					}
					else
					{
						map[currentY][currentX].setName("empty");
						currentX--;
						map[currentY][currentX].setName("Character");
					}
				}
				else if(key == 'S')
				{
					if(map.at(currentY + 1).at(currentX).getName() == "Wall")
					{
						throw 1;
					}
					else
					{
						map.at(currentY).at(currentX).setName("empty");
						currentY++;
						map.at(currentY).at(currentX).setName("Character");
					}
				}
				else if(key == 'D')
				{
					if(map[currentY][currentX + 1].getName() == "Wall")
					{
						throw 1;
					}
					else
					{
						map[currentY][currentX].setName("empty");
						currentX++;
						map[currentY][currentX].setName("Character");
					}
				}
			}
			catch(const out_of_range&)
			{
				//returns the player character to in bound X and Y values
				currentX = safeX;
				currentY = safeY;
				//throws an exception that is cought in the main() function to prevent enemy encounters
				throw 1;
			}
			//Footsteps_Stiletto_Stone_Walk01.wav by marb7e -- https://freesound.org/s/620343/ -- License: Attribution 4.0
			Audio::playSound("sound_files/walk.wav");
			Sleep(100);
			Audio::playSound("sound_files/walk.wav");
			printLevelMap();
		}
};