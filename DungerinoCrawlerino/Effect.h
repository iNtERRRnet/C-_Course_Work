#pragma once
#include <string>
using namespace std;

class Effect
{
	string name;
	int damage;

	public:
		Effect(string name = "none", int damage = 0)
		{
			this->name = name;
			this->damage = damage;
		}

		string getName()
		{
			return this->name;
		}

		int getDamage()
		{
			return this->damage;
		}
};

