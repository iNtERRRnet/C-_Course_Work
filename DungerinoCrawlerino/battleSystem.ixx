module;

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

#include "Enemy.h"
#include "Player.h"
#include <iostream>
#include <iomanip>
#include <windows.h>
using namespace std;

export module BattleSystem;

int delay = 500;

export void battleSystem(Player& player, Enemy& enemy)
{
    cout << "-------------------------------" << endl;
    cout << player.getName() << " encountered a " << enemy.getName() << endl;

	while(player.getHP() > 0 && enemy.getHP() > 0)
	{
        cout << "-------------------------------" << endl;
        //from https://www.geeksforgeeks.org/cpp/setw-function-in-cpp-with-examples/
        cout << left << setw(15) << enemy.getName() << " | " << player.getName() << endl
            << "HP: " << left << setw(11) << enemy.getHP() << " | " << "HP: " << player.getHP() << endl
            << "MP: " << left << setw(11) << enemy.getMP() << " | " << "MP: " << player.getMP() << endl
            << "Armour: " << left << setw(7) << enemy.getArmour() << " | " << "Armour: " << player.getArmour() << endl;

        cout << "-------------------------------" << endl;

        cout << "Abilities: " << endl
            << "1: " << "Basic Hit, MP: 0, Multiplier: 1, Gently hit you foe, does damage equal to your strength" << endl;
        //Prints player's ability list
        for(int i = 0; i < 3; i++)
        {
            cout << i + 2 << ": " << player.getAbilityName(i) << ", MP: " << player.getAbilityCost(i) << ", Multiplier: " << player.getAbilityDamageMult(i) << ", " << player.getAbilityDescription(i) << endl;
        }
        cout << "-------------------------------" << endl;

        //from https://coderslegacy.com/c/detect-key-presses-cpp/
        while(true)
        {
            if(GetKeyState('1') & 0x8000)
            {
                //plays different attack sounds for each character
                if(player.getName() == "Selene")
                {
                    //Large sword swing by Squirrel_404 -- https://freesound.org/s/737748/ -- License: Attribution 4.0
                    Audio::playSound("sound_files/swordswing.wav");
                }
                else if(player.getName() == "Leda")
                {
                    //thump2 by theshaggyfreak -- https://freesound.org/s/274942/ -- License: Attribution NonCommercial 4.0
                    Audio::playSound("sound_files/thump.mp3");
                }
                else if(player.getName() == "Ninae")
                {
                    //Glass Shatter 3 by lurpsis -- https://freesound.org/s/444136/ -- License: Creative Commons 0
                    Audio::playSound("sound_files/glassshater.flac");
                }
                player.dealDamage(enemy);
                Sleep(delay);
                break;
            }
            else if(GetKeyState('2') & 0x8000)
            {
                if(player.getMP() < player.getAbilityCost(0))
                {
                    cout << "Not enough MP." << endl;
                    Sleep(delay);
                    continue;
                }

                if (player.getName() == "Selene")
                {
                    //Large sword swing by Squirrel_404 -- https://freesound.org/s/737748/ -- License: Attribution 4.0
                    Audio::playSound("sound_files/swordswing.wav");
                }
                else if (player.getName() == "Leda")
                {
                    //SFX_MAGIC_FIREBALL_001.wav by JoelAudio -- https://freesound.org/s/77691/ -- License: Attribution 4.0
                    Audio::playSound("sound_files/fireball.wav");
                }
                else if (player.getName() == "Ninae")
                {
                    //Glass Shatter 3 by lurpsis -- https://freesound.org/s/444136/ -- License: Creative Commons 0
                    Audio::playSound("sound_files/glassshater.flac");
                }
                //deals damage to enemy
                player.dealDamage(enemy, player.getAbilityDamageMult(0));
                //subtracts MP from ability use
                player.setMP(player.getMP() - player.getAbilityCost(0));
                //applies damage over time effects if applicable
                player.applyDoT(enemy, player.getEffect(0));
                //used to prevent the conition firing multiple times during a key press
                Sleep(delay);
                break;
            }
            else if(GetKeyState('3') & 0x8000)
            {
                if(player.getMP() < player.getAbilityCost(0))
                {
                    cout << "Not enough MP." << endl;
                    Sleep(delay);
                    continue;
                }

                if (player.getName() == "Selene")
                {
                    //Large sword swing by Squirrel_404 -- https://freesound.org/s/737748/ -- License: Attribution 4.0
                    Audio::playSound("sound_files/swordswing.wav");
                    Sleep(100);
                    Audio::playSound("sound_files/swordswing.wav");
                }
                else if (player.getName() == "Leda")
                {
                    //OneThunder.wav by marcosdegodoy -- https://freesound.org/s/372880/ -- License: Attribution NonCommercial 3.0
                    Audio::playSound("sound_files/thunderbolt.wav");
                }
                else if (player.getName() == "Ninae")
                {
                    //Glass Shatter 3 by lurpsis -- https://freesound.org/s/444136/ -- License: Creative Commons 0
                    Audio::playSound("sound_files/glassshater.flac");
                }
                player.dealDamage(enemy, player.getAbilityDamageMult(1));
                player.setMP(player.getMP() - player.getAbilityCost(1));
                player.applyDoT(enemy, player.getEffect(1));
                Sleep(delay);
                break;
            }
            else if(GetKeyState('4') & 0x8000)
            {
                if(player.getMP() < player.getAbilityCost(0))
                {
                    cout << "Not enough MP." << endl;
                    Sleep(delay);
                    continue;
                }

                if (player.getName() == "Selene")
                {
                    //Heal (Pixel SFX Free) by heyheytheree -- https://freesound.org/s/871892/ -- License: Attribution 4.0
                    Audio::playSound("sound_files/heal.wav");
                }
                else if (player.getName() == "Leda")
                {
                    //Rock_Thrown_at_Wooden_House.wav by Tdude9000 -- https://freesound.org/s/138306/ -- License: Attribution 3.0
                    Audio::playSound("sound_files/rock.wav");
                }
                else if (player.getName() == "Ninae")
                {
                    //Glass Shatter 3 by lurpsis -- https://freesound.org/s/444136/ -- License: Creative Commons 0
                    Audio::playSound("sound_files/glassshater.flac");
                }
                //used for Selene's healing ability
                if(player.getAbilityDamageMult(2) == 0)
                {
                    int newHP = player.getHP() + 50;

                    if(newHP > 100)
                    {
                        newHP = 100;
                    }

                    player.setHP(newHP);
                    player.setMP(player.getMP() - player.getAbilityCost(2));
                    cout << player.getName() << " healed herself." << endl;
                }
                else
                {
                    player.dealDamage(enemy, player.getAbilityDamageMult(2));
                    player.setMP(player.getMP() - player.getAbilityCost(2));
                    player.applyDoT(enemy, player.getEffect(2));
                }
                Sleep(delay);
                break;
            }
        }

        //goes through enemy's effectsList and applies each effects DoT damage
        enemy.takeDoTDamage();

        //checks for enemy defeat
        if(enemy.getHP() <= 0)
        {
            //Jingle_Win_01.wav by LittleRobotSoundFactory -- https://freesound.org/s/270545/ -- License: Attribution 4.0
            Audio::playSound("sound_files/win.wav");
            cout << player.getName() << " has defeated " << enemy.getName() << endl;
            cout << "-------------------------------" << endl;
            cout << "-------------------------------" << endl;
            break;
        }

        //thump2 by theshaggyfreak -- https://freesound.org/s/274942/ -- License: Attribution NonCommercial 4.0
        Audio::playSound("sound_files/thump.mp3");
        enemy.dealDamage(player);
	}
}