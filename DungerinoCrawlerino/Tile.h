#pragma once
#include <string>
using namespace std;

class Tile
{
	string name;
	bool hasVisited;

	public:
		Tile(string a)
		{
			name = a;
			hasVisited = false;
		}

		string getName()
		{
			return name;
		}

		void setName(string newName)
		{
			name = newName;
		}

		bool getHasVisited()
		{
			return hasVisited;
		}

		void setHasVisited(bool newHasVisited)
		{
			hasVisited = newHasVisited;
		}
};

