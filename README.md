# DungerinoCrawlerino

  DungerinoCrawlerino is a small and simple dungeon crawler style game played in the console. It sets the player character in a predetermined 2D grid and lets them walk in it. The goal is to reach the end of the dungeon.

  The dungeon generation is handled in two parts: populating the 2D vector (Level1::createLevel()) and drawing it in the console (Level::printLevelMap()). Movement (Level::move()) moved the player character. It uses try/catch blocks to properly signify movement, block extra functions (like monster spawns) and catch out of bounds exceptions. 
  <img width="755" height="415" alt="Screenshot of previously mentioned functionality" src="https://github.com/user-attachments/assets/e3c07448-48f2-4644-9100-7a00fd09515e" />
  Enemy encounters (Level::enemyEncounter()) use RNG to determine the name of the enemy and whether they'll spawn. It also returns an Enemy object for use in other functions.
  <img width="776" height="364" alt="Screenshot of enemy encounter logic" src="https://github.com/user-attachments/assets/5b5864b1-89a2-4a44-800b-f76c1d1df024" />

  Battles are handled by the BattleSystem module (battleSystem.ixx). It provides a battleSystem function that takes the existing Player object and the Enemy object returned by enemyEncounter(). While the enemy logic is simple, they only attack for a set amount of damage, the player has a choice of 4 abilities: a simple attack and 3 abilities unique to each character. Each ability deals a different amount of damage and may have different effects depending on the character. 
  <img width="484" height="382" alt="Screenshot of the 3rd character ability" src="https://github.com/user-attachments/assets/4941fb7b-115f-4af8-8cc3-9ea09f0b1670" /> 

  The library used in this project is Audio Library. It is a very minimalist audio playing library. It is used solely for playing sound effects, that are stored in the sound_files folder in the project. 
  <img width="870" height="290" alt="Screenshot of the Audio Library use" src="https://github.com/user-attachments/assets/8f9f3c20-226c-4348-8404-7d28bd198b23" />
  An external header file was also used: the Windows.h header. It is used to obtain user input by listening to key presses. It is extensively used for movement, selection and battle.
<img width="873" height="427" alt="screenshot showing the use of both the audio library and windows header file." src="https://github.com/user-attachments/assets/2ae74876-f3d3-46da-add2-6ae0b1eae532" />

# Test Cases

Enemy encounter:
- Pre-Conditions: Player has chosen a character.
- Test steps:
  1. Press W/A/S/D to move to the next map tile;
  2. Repeat 1.
- Expected results: In no more than 7 key presses, the player will encounter an enemy.

Health dropping to 0 ends the game:
- Pre-Condition: Player has chosen a character.
- Test steps:
  1. Press W/A/S/D to move to the next map tile;
  2. Repeat 1 until enemy encountered;
  3. Defeat the enemy;
  4. Start over from 1.
- Expected result: Eventually, the player's health will drop to 0 and the game will end.

Enemy suffering from at least 3 DoT effects suffers Overload.
- Pre-Condition: Ninae has been chosen as the player character.
- Test steps:
  1. Press W/A/S/D to move to the next map tile;
  2. Repeat 1 until enemy encountered;
  3. Use Poison Potion;
  4. Use Frost Potion;
  5. Use Fire Potion.
- Expected result: A line will be output to the console, which informs the player that the enemy has suffered from Overload.

# Demonstration



https://github.com/user-attachments/assets/810fbc6a-ee12-4843-a7c2-a9e8297d3f0d



# Bibliography
1. Sound file links are in the code;
2. Lecture presentations;
3. https://coderslegacy.com/c/detect-key-presses-cpp/ - windows.h use;
4. https://stackoverflow.com/questions/79839478/including-windows-h-is-producing-errors-of-byte-ambiguous-symbol - fixing a problem when both windows.h and namespace std is used;
5. https://github.com/3dgep/Audio - GitHub repository of the used library;
6. https://stackoverflow.com/questions/17663186/initializing-a-two-dimensional-stdvector - 2D vector initialization with default values;
7. https://cplusplus.com/reference/random/ - RNG library use;
8. https://www.geeksforgeeks.org/cpp/vector-at-in-cpp-stl/ - vector access with out of bounds checking;
9. https://learn.microsoft.com/en-us/windows/win32/inputdev/virtual-key-codes - Windows key codes;
10. https://www.geeksforgeeks.org/cpp/setw-function-in-cpp-with-examples/ - setw() use;
11. https://www.geeksforgeeks.org/cpp/how-to-delete-multiple-elements-from-vector-in-cpp/ - clear() use
