# DungerinoCrawlerino

DungerinoCrawlerino is a small and simple dungeon crawler style game played in the console. It sets the player character in a predetermined 2D grid and lets them walk in it. The goal is to reach the end of the dungeon.

The dungeon generation is handled in two parts: populating the 2D vector (Level1::createLevel()) and drawing it in the console (Level::printLevelMap()). Movement (Level::move()) moved the player character. It uses try/catch blocks to properly signify movement, block extra functions (like monster spawns) and catch out of bounds exceptions. Enemy encounters (Level::enemyEncounter()) use RNG to determine the name of the enemy and whether they'll spawn. It also returns an Enemy object for use in other functions.

Battles are handled by the BattleSystem module (battleSystem.ixx). It provides a battleSystem function that takes the existing Player object and the Enemy object returned by enemyEncounter(). While the enemy logic is simple, they only attack for a set amount of damage, the player has a choice of 4 abilities: a simple attack and 3 abilities unique to each character.

The library used in this project is Audio Library. It is a very minimalist audio playing library. It is used solely for playing sound effects, that are stored in the sound_files folder in the project. An external header file was also used: the Windows.h header. It is used to obtain user input by listening to key presses. It is extensively used for movement, selection and battle.
<img width="873" height="427" alt="screenshot showing the use of both the audio library and windows header file." src="https://github.com/user-attachments/assets/2ae74876-f3d3-46da-add2-6ae0b1eae532" />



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
