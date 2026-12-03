#pragma once

//from https://www.3dgep.com/Audio/
#include <Audio/Audio.hpp>

#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include "Effect.h"
using namespace std;

class Being
{
	protected:
		string name;
		int HP;
		int MP;
		int armour;
		int strength;
		int level;
		vector<Effect> effectsList;

	public:
		Being(string name, int HP, int MP, int armour, int strength, int level)
		{
			this->name = name;
			this->HP = level > 1 ? HP * (1.2 * level) : HP;
			this->MP = level > 1 ? MP * (1.5 * level) : MP;
			this->armour = armour;
			this->strength = level > 1 ? strength * (1.2 * level) : strength;
			this->level = level;
		}

		~Being()
		{

		}

		string getName()
		{
			return this->name;
		}

		int getHP()
		{
			return this->HP;
		}

		void setHP(int newHP)
		{
			this->HP = newHP;
		}

		int getMP()
		{
			return this->MP;
		}

		void setMP(int newMP)
		{
			this->MP = newMP;
		}

		int getArmour()
		{
			return this->armour;
		}

		void takeDamage(int damage)
		{
			HP -= damage;
		}

		//damage dealing function with a default modifier value, so both players and enemies could use it
		void dealDamage(Being& target, double modifier = 1)
		{
			double damage = floor((strength - target.armour) * modifier);
			target.takeDamage(damage);

			cout << target.name << " took " << damage << endl;
		}

		//adds player attack effect to the targets effectList
		void applyDoT(Being& target, Effect effect)
		{
			if(effect.getName() != "none")
			{
				target.effectsList.push_back(effect);
			}
		}

		//goes through the being's effectsList and triggers every damage over time effect in there
		void takeDoTDamage()
		{
			for(int i = 0; i < effectsList.size(); i++)
			{
				if(effectsList[i].getName() == "Poison")
				{
					//
					Audio::playSound("sound_files/");
				}
				else if(effectsList[i].getName() == "Frostbite")
				{
					//
					Audio::playSound("sound_files/");
				}
				else if(effectsList[i].getName() == "Burning")
				{
					//Matches burning_01.WAV by Leandri140029 -- https://freesound.org/s/437547/ -- License: Creative Commons 0
					Audio::playSound("sound_files/burn.wav");
				}
				cout << effectsList[i].getName() << " dealt " << effectsList[i].getDamage() << " damage to " << name << endl;
				takeDamage(effectsList[i].getDamage());
			}
		}
};