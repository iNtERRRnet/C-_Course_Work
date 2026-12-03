#pragma once
#include "Being.h"

class Enemy : public Being
{
	public:
		Enemy(string name, int HP, int MP, int armour, int strength, int level) : Being(name, HP, MP, armour, strength, level)
		{

		}

        ~Enemy()
        {

        }

        Enemy(const Enemy& other) : Being(other)
        {

        }

        Enemy& operator=(const Enemy& other)
        {
            if(this != &other)
            {
                Being::operator=(other);
            }

            return *this;
        }
};

