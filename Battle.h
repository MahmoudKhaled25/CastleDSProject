#pragma once

#include "Enemies\Enemy.h"
#include "Enemies\fighter.h"
#include "Enemies\freezer.h"
#include "Enemies\healer.h"
#include "Castle\Castle.h"

#include "DSs\LinkedList.h"
#include "DSs\Queue.h"
#include "FileReading.h"
#include "GUI\GUI.h"   
#include "ModeMenu\Menu.h"

#define ENABLE_reconstructionTowers 1


// it is the controller of the project
class Battle
{
private:
	Castle BCastle;
	int TotalEnemiesCount;
	int EnemyCount_RegA;	//the actual number of enemies in the game
	int EnemyCount_RegB;
	int EnemyCount_RegC;
	int EnemyCount_RegD;
	Enemy * BEnemiesForDraw[MaxEnemyCount]; // This Array of Pointers is used for drawing elements in the GUI
								  			// No matter what list type you are using to hold enemies, 
											// you must pass the enemies to the GUI function as an array of enemy pointers. 
											// At every time step, you should update those pointers 
											// to point to the current active enemies 
											// then pass the pointers list to the GUI function


	Queue<Enemy> InactiveEnemies;
	LinkedList<Enemy> ActiveEnemies_RegA;
	LinkedList<Enemy> ActiveEnemies_RegB;
	LinkedList<Enemy> ActiveEnemies_RegC;
	LinkedList<Enemy> ActiveEnemies_RegD;
	Queue<Enemy> KilledEnemies;
	int KilledCount[NoOfRegions];      // killed enemies so far, per region
	//
	// TODO: Add More Data Members As Needed
	//

	

public:

	LinkedList<Enemy>* allActiveEnemies[NoOfRegions];
	Enemy *enemiesShouldKill[NoOfRegions][mostEnemiesCanAttack];
		
	Battle();
	~Battle();
	void PrintStatus(GUI* pGUI, int currentTime);
	void AddEnemy(Enemy* Ptr);
	Castle * GetCastle();
	void RunSimulation();
	void MoveEnemies(Enemy* enemy);
	int GetTotalEnemiesCount();

	//int* GetRandomIDs(LinkedList<Enemy>* list, int& selectedCount);  // we don't need it anymore in phase 2


	Enemy* CreateEnemy(const EnemyData& data);			// to create a specific enemy due to its type chosen in the file

	bool LoadEnemiesFromFile(const std::string& fileName);  // to convert the data in file into real enemies and gives real values for towers

	void MoveArrivedEnemies(int currentTime); // to move inactive enemies to active state when their time is coming

	void UpdateEnemiesForDraw(int index, Enemy* enemy);

	void CalculatePriority( Enemy* enemy) ;



	void SimulateStep(int currentTime, int& drawCount);  // separated game logic from drawing
	int  CheckGameResult();  // 0 running, 1 WIN, 2 LOSS



	REGION GetNextRegion(REGION region); // gets the next region if the current tower region is destroyed
	bool FindAliveRegion(REGION start,REGION& result);
	bool AllTowersDestroyed();  // checks if all the towers are destroyed to check the loss condition
	void TransportEnemies(REGION from,REGION to);
	void HandleDestroyedTowers();



	void WriteOutputFile(const string& path, int result);   // result: 1 WIN, 2 LOSS
	string MakeOutputName(const string& inputPath);


	void RunInteractive(const string& fileName);  
	void RunSilent(const string& fileName);

	

	
};

