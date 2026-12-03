#pragma once

//from https://stackoverflow.com/questions/79839478/including-windows-h-is-producing-errors-of-byte-ambiguous-symbol
#ifdef _WIN32
// Windows has a symbol byte that conflicts with Standard C++17 or newer
// std::byte if you've used "using namespace std".  If you're not willing
// to entirely change your software to eliminate the using, one solution
// is to define this flag before Windows.h might be included.
#define WIN32_LEAN_AND_MEAN 0
#endif

//from https://www.3dgep.com/Audio/
#include <Audio/Audio.hpp>

#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include "Effect.h"
#include <Windows.h>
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
			//from https://www.geeksforgeeks.org/cpp/how-to-delete-multiple-elements-from-vector-in-cpp/
			effectsList.clear();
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
			int DoTTimes = 0;

			for(int i = 0; i < effectsList.size(); i++)
			{
				if(effectsList[i].getName() == "Poison")
				{
					//Bubbling.wav by romulofs -- https://freesound.org/s/127540/ -- License: Creative Commons 0
					Audio::playSound("sound_files/poison.wav");
					DoTTimes++;
					Sleep(100);
				}
				else if(effectsList[i].getName() == "Frostbite")
				{
					//Ice Frost Spell Skill by EminYILDIRIM -- https://freesound.org/s/550266/ -- License: Attribution 4.0
					Audio::playSound("sound_files/freeze.wav");
					DoTTimes++;
					Sleep(100);
				}
				else if(effectsList[i].getName() == "Burning")
				{
					//Matches burning_01.WAV by Leandri140029 -- https://freesound.org/s/437547/ -- License: Creative Commons 0
					Audio::playSound("sound_files/burn.wav");
					DoTTimes++;
					Sleep(100);
				}
				cout << effectsList[i].getName() << " dealt " << effectsList[i].getDamage() << " damage to " << name << endl;
				takeDamage(effectsList[i].getDamage());

				if(DoTTimes >= 3)
				{
					cout << name << " suffered from Overload, dealing 100 extra damage." << endl;
					takeDamage(100);
				}
			}
		}
};