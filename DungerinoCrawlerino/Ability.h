#pragma once
#include <string>
#include "Effect.h"
using namespace std;

class Ability
{
	string name;
	double damageMult;
	int MPCost;
	string description;
	Effect effect;

	public:
		//sets the effect to a default none Effect object unless a different effect is specified
		Ability(string name, double damageMult, int MPCost, string description, Effect effect = Effect{})
		{
			this->name = name;
			this->damageMult = damageMult;
			this->MPCost = MPCost;
			this->description = description;
			this->effect = effect;
		}

		string getName()
		{
			return this->name;
		}

		double getDamageMult()
		{
			return this->damageMult;
		}

		int getMPCost()
		{
			return this->MPCost;
		}

		string getDescription()
		{
			return this->description;
		}

		Effect getEffect()
		{
			return this->effect;
		}

		int getEffectDamage()
		{
			return this->effect.getDamage();
		}
};

