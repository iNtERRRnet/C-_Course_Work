#include "Level.h"
#include "Tile.h"
#include <vector>
#include <iostream>
using namespace std;

class Level1 : public Level
{
	public:
		Level1(int width, int height, int monsterLevel, int startX, int startY) : Level(width, height, monsterLevel, startX, startY)
		{
			
		}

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
					map[i][j] = tile;
				}
			}
		}

		void bossEncounter(Enemy * enemy)
		{
			*enemy = Enemy("Orc", 500, 0, 3, 15, 3);
		}
};
