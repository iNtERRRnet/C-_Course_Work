#pragma once
#include "Being.h"
#include "Enemy.h"
#include "Ability.h"
#include <iostream>
#include <string>
#include <vector>

class Player : public Being
{
	int maxHP;
	int maxMP;
	vector<Ability> abilityList;

	public:
		Player(string name, int HP, int MP, int armour, int strength, int level, vector<Ability> abilities) : Being(name, HP, MP, armour, strength, level)
		{
			maxHP = HP;
			maxMP = MP;
			abilityList = abilities;
		}

		~Player()
		{
			abilityList.clear();
		}

		//getters for specific abilites in player's abilityList
		string getAbilityName(int i)
		{
			return abilityList[i].getName();
		}

		double getAbilityDamageMult(int i)
		{
			return abilityList[i].getDamageMult();
		}

		int getAbilityCost(int i)
		{
			return abilityList[i].getMPCost();
		}

		string getAbilityDescription(int i)
		{
			return abilityList[i].getDescription();
		}

		Effect getEffect(int i)
		{
			return abilityList[i].getEffect();
		}

		void rest()
		{
			HP = maxHP;
			MP = maxMP;
			cout << name << " has rested. HP and MP restored." << endl;
		}
};