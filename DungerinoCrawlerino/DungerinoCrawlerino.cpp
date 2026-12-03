//from https://github.com/3dgep/Audio
#include <Audio/Audio.hpp>

//from https://stackoverflow.com/questions/79839478/including-windows-h-is-producing-errors-of-byte-ambiguous-symbol
#ifdef _WIN32
// Windows has a symbol byte that conflicts with Standard C++17 or newer
// std::byte if you've used "using namespace std".  If you're not willing
// to entirely change your software to eliminate the using, one solution
// is to define this flag before Windows.h might be included.
#define WIN32_LEAN_AND_MEAN 0
#endif

#include <iostream>
#include <vector>
#include "Level1.h"
#include "Player.h"
#include "Effect.h"
#include <windows.h>
import BattleSystem;
using namespace std;

int flag = 1;
int delay = 500;

string name;
int HP;
int MP;
int armour;
int strength;
vector<Ability> abilities;

Effect burn("Burning", 20);
Effect frost("Frostbite", 20);
Effect poison("Poison", 20);

int main()
{
    cout << "Choose a character: " << endl
        << "1: Selene, knight. High HP, armour, low MP" << endl
        << "2: Leda, mage. High MP, low HP and armour" << endl
        << "3: Ninae, alchemist. Middling stats, but uses damage over time effects to fight" << endl
        << "-------------------------------" << endl;
                  
    //character selection and stat definition for Player object creation
    while(flag)
    {
        if(GetKeyState('1') & 0x8000)
        {
            name = "Selene";
            HP = 100;
            MP = 10;
            armour = 5;
            strength = 20;
            abilities =
            {
                Ability("Slash", 1.5, 2, "A slightly stronger basic attack"),
                Ability("Double slash", 3, 3, "Stronger and more efficient slash"),
                Ability("Heal", 0, 5, "Restore some HP")
            };

            break;
        }
        if(GetKeyState('2') & 0x8000)
        {
            name = "Leda";
            HP = 50;
            MP = 100;
            armour = 1;
            strength = 5;
            abilities =
            {
                Ability("Fireball", 8, 10, "Cheap but reliable"),
                Ability("Lightning Bolt", 14, 15, "Pretty much a better Fireball"),
                Ability("Rock", 10, 12, "Tear off a piece of the wall and throw it at your enemy")
            };

            break;
        }
        if(GetKeyState('3') & 0x8000)
        {
            name = "Ninae";
            HP = 75;
            MP = 50;
            armour = 2;
            strength = 10;
            abilities =
            {
                Ability("Poison Potion", 2, 5, "Applies Poison to the enemy", poison),
                Ability("Frost Potion", 2, 5, "Applies Frostbite to the enemy", frost),
                Ability("Fire Potion", 2, 5, "Applies Burning to the enemy", burn)
            };

            break;
        }
    }

    //Player object creation
    Player player(name, HP, MP, armour, strength, 1, abilities);
    //Dummy enemy object creation that will be overwritten later
    Enemy enemy("aa", 1, 0, 1, 1, 1);

    //Level object creation and drawing
    Level1 level1;
    level1.createLevel();
    level1.printLevelMap();

    //A loop that "listens" for specific key input
    //from https://coderslegacy.com/c/detect-key-presses-cpp/
    while(flag && player.getHP() > 0) 
    {
        bool battleFinished = false;

        //keycodes from https://learn.microsoft.com/en-us/windows/win32/inputdev/virtual-key-codes
        if(GetKeyState('W') & 0x8000)
        {
            try
            {
                level1.move('W');
                //rolls for an enemy encounter and the returns that enemy into the prevously defined Enemy object
                if(level1.enemyEncounter(&enemy))
                {
                    battleSystem(player, enemy);
                    battleFinished = true;
                }
                //used to prevent the conition firing multiple times during a key press
                Sleep(delay);
            }
            //used to prevent rolling for an enemy encounter if certain conditions in move() are met
            catch(int errorCode)
            {
                Sleep(delay);
            }
        }
        else if(GetKeyState('A') & 0x8000)
        {
            try
            {
                level1.move('A');
                if(level1.enemyEncounter(&enemy))
                {
                    battleSystem(player, enemy);
                    battleFinished = true;
                }
                Sleep(delay);
            }
            catch (int errorCode)
            {
                Sleep(delay);
            }
        }
        else if(GetKeyState('S') & 0x8000)
        {
            try
            {
                level1.move('S');
                if(level1.enemyEncounter(&enemy))
                {
                    battleSystem(player, enemy);
                    battleFinished = true;
                }
                Sleep(delay);
            }
            catch(int errorCode)
            {
                Sleep(delay);
            }
        }
        else if(GetKeyState('D') & 0x8000)
        {
            try
            {
                level1.move('D');
                if(level1.enemyEncounter(&enemy))
                {
                    battleSystem(player, enemy);
                    battleFinished = true;
                }
                Sleep(delay);
            }
            catch (int errorCode)
            {
                Sleep(delay);
            }
        }
        else if(GetKeyState('R') & 0x8000)
        {
            player.rest();
            Sleep(delay);
        }
        //breaks the loop if esc is pressed
        else if(GetKeyState(VK_ESCAPE) & 0x8000)
        {
            flag = 0;
        }

        if(battleFinished)
        {
            level1.printLevelMap();
        }
    }

    //print if player gets defeated
    if(player.getHP() <= 0)
    {
        //Jingle_Lose_00.wav by LittleRobotSoundFactory -- https://freesound.org/s/270529/ -- License: Attribution 4.0
        Audio::playSound("sound_files/lose.wav");
        cout << enemy.getName() << " has defeated " << player.getName() << endl;
        cout << "-------------------------------" << endl;
        Sleep(delay);
    }

    return 0;
}