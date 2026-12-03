#include "Level.h"
#include "Tile.h"
#include <vector>
#include <iostream>
using namespace std;

class Level1 : public Level
{
	public:
		Level1(int width = 12, int height = 10, int monsterLevel = 1, int startX = 9, int startY = 9) : Level(width, height, monsterLevel, startX, startY)
		{
			
		}

		//used to easily create a level layout without the need to manually assign each and every tile
		void createLevel()
		{
			const char* layout[] =
				{
					"############",
					"######     #",
					"#        # #",
					"# ####   # #",
					"# ##### ## #",
					"# #   # #  #",
					"#X# # # # ##",
					"### # # # ##",
					"#O  #   # ##",
					"#########@##"
				};

			for(int i = 0; i < size(layout); i++)
			{
				for(int j = 0; j < 12; j++)
				{
					//creates an empty Tile object that will, depending on the layout, become a special tile or stay empty
					Tile tile("empty");

					if(layout[i][j] == '#')
					{
						tile.setName("Wall");
					}
					else if (layout[i][j] == '/')
					{
						tile.setName("Door");
					}
					else if(layout[i][j] == 'X')
					{
						tile.setName("Chest");
					}
					else if(layout[i][j] == 'O')
					{
						tile.setName("Stairs");
					}
					else if(layout[i][j] == '@')
					{
						tile.setName("Character");
					}
					//assigns created tile to the vector
					map[i][j] = tile;
				}
			}
		}

		void bossEncounter(Enemy * enemy)
		{
			*enemy = Enemy("Orc", 500, 0, 3, 5, 3);
		}

		void chest()
		{
			cout << "Inside the chest there is only a small note reading: 'I eated cement. It bad.'." << endl;
		}
};
