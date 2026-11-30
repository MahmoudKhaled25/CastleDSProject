#include "Battle.h"

#include <iostream>




Battle::Battle()
{
	TotalEnemiesCount =0;

	for (int i = 0; i < NoOfRegions; i++)
		KilledCount[i] = 0;
}

void Battle::AddEnemy(Enemy* Ptr)
{
	if (TotalEnemiesCount < MaxEnemyCount)
		BEnemiesForDraw[TotalEnemiesCount++] = Ptr;

	// Note that this function doesn't allocate any enemy objects
	// It only makes the first free pointer in the array
	// points to the same enemy pointed to by "Ptr"
}



//int* Battle::GetRandomIDs(LinkedList<Enemy>* list, int& selectedCount)
//{
//	mt19937 gen(
//		chrono::high_resolution_clock::now().time_since_epoch().count()
//	);
//	selectedCount = 0;
//
//	if (list == nullptr)
//		return nullptr;
//
//	int size = list->GetCount();
//
//	uniform_int_distribution<int> countDist(1, 4);
//
//	selectedCount = countDist(gen);
//
//	int* ids = list->GetAllIds();
//	if (ids == NULL) {
//		selectedCount = 0;
//		return NULL;
//	}
//
//	shuffle(ids, ids + size, gen);
//
//	int* killedArr = new int[selectedCount];
//
//	for (int i = 0; i < selectedCount; i++)
//	{
//		killedArr[i] = ids[i];
//	}
//
//	delete[] ids;
//
//	return killedArr;
//}							

//void Battle::KillRandomEnemies()
//{
//	if (ActiveEnemies.GetCount() <= 5)
//		return;
//	int selectedCount;
//	int* ids = GetRandomIDs(&ActiveEnemies, selectedCount);
//	for (int i = 0; i < selectedCount; i++) {
//		Enemy* killed = ActiveEnemies.RemoveWithID(ids[i]);
//		if (killed)
//		{
//			killed->SetEnemyState(KILLED);
//			KilledCount[killed->GetRegion()]++;
//			KilledEnemies.Enqueue(killed);
//		}
//	}
//	delete[] ids;
//}			
		

int Battle::GetTotalEnemiesCount() {
	return (ActiveEnemies_RegA.GetCount() + ActiveEnemies_RegB.GetCount() + ActiveEnemies_RegC.GetCount() + ActiveEnemies_RegD.GetCount());
}


bool Battle::LoadEnemiesFromFile(const std::string& fileName)
{
	TowerData tower;
	EnemyData enemies[MaxEnemyCount];
	int count = 0;

	// Step 1: Read data from file
	if (!ReadInputFile(fileName, tower, enemies, count))
		return false;

	// Step 2: Initialize Castle
	BCastle.SetAllTowersData(
		tower.health,
		tower.maxAttack,
		tower.power
	);

	// Step 3: Create Enemy objects and enqueue them
	for (int i = 0; i < count; i++)
	{
		Enemy* enemy = CreateEnemy(enemies[i]);

		if (enemy == nullptr)
			return false;

		InactiveEnemies.Enqueue(enemy);
	}

	return true;
}

void Battle::MoveArrivedEnemies(int currentTime)
{
	Enemy* enemy = nullptr;

	while (InactiveEnemies.Peek(enemy))
	{
		if (enemy->GetArrivalTime() > currentTime)
			break;

		InactiveEnemies.Dequeue(enemy);

		enemy->SetEnemyState(ACTIVE);

		switch (enemy->GetRegion()) {
		case A_REG:
			ActiveEnemies_RegA.Insert(enemy);
			break;
		case B_REG:
			ActiveEnemies_RegB.Insert(enemy);
			break;
		case C_REG:
			ActiveEnemies_RegC.Insert(enemy);
			break;
		case D_REG:
			ActiveEnemies_RegD.Insert(enemy);
			break;
		default: break;
		}
	}
}

void Battle::UpdateEnemiesForDraw()
{

	int i = 0;
	for (int j = 0; j < ActiveEnemies_RegA.GetCount(); j++)
	{

		if (!ActiveEnemies_RegA.GetAt(j, BEnemiesForDraw[i]))
		{
			break;
		}
		i++;
	}
	for (int j = 0; j < ActiveEnemies_RegB.GetCount(); j++)
	{

		if (!ActiveEnemies_RegB.GetAt(j, BEnemiesForDraw[i]))
		{
			break;
		}
		i++;
	}
	for (int j = 0; j < ActiveEnemies_RegC.GetCount(); j++)
	{

		if (!ActiveEnemies_RegC.GetAt(j, BEnemiesForDraw[i]))
		{
			break;
		}
		i++;
	}
	for (int j = 0; j < ActiveEnemies_RegD.GetCount(); j++)
	{

		if (!ActiveEnemies_RegD.GetAt(j, BEnemiesForDraw[i]))
		{
			break;
		}
		i++;
	}
}

void Battle::MoveEnemies()
{
	Enemy* pEnemy = nullptr;
	EnemyCount_RegA = ActiveEnemies_RegA.GetCount();
	EnemyCount_RegB = ActiveEnemies_RegB.GetCount();
	EnemyCount_RegC = ActiveEnemies_RegC.GetCount();
	EnemyCount_RegD = ActiveEnemies_RegD.GetCount();

	for (int j = 0; j < EnemyCount_RegA; j++)
	{

		if (ActiveEnemies_RegA.GetAt(j, pEnemy) && pEnemy != nullptr)
		{
			pEnemy->Move();
		}
	}
	for (int j = 0; j < EnemyCount_RegB; j++)
	{

		if (ActiveEnemies_RegB.GetAt(j, pEnemy) && pEnemy != nullptr)
		{
			pEnemy->Move();
		}
	}
	for (int j = 0; j < EnemyCount_RegC; j++)
	{

		if (ActiveEnemies_RegC.GetAt(j, pEnemy) && pEnemy != nullptr)
		{
			pEnemy->Move();
		}
	}
	for (int j = 0; j < EnemyCount_RegD; j++)
	{

		if (ActiveEnemies_RegD.GetAt(j, pEnemy) && pEnemy != nullptr)
		{
			pEnemy->Move();
		}
	}
}

Castle* Battle::GetCastle()
{
	return &BCastle;
}





void Battle::PrintStatus(GUI* pGUI, int currentTime)
{
	// count active enemies per region
	int activeCount[NoOfRegions] = { ActiveEnemies_RegA.GetCount(), ActiveEnemies_RegB.GetCount(), ActiveEnemies_RegC.GetCount(), ActiveEnemies_RegD.GetCount() };
	Enemy* pEnemy = nullptr;
	const char names[NoOfRegions] = { 'A', 'B', 'C', 'D' };
	string lines[NoOfRegions + 1];

	lines[0] = "Time step: " + to_string(currentTime);

	for (int r = 0; r < NoOfRegions; r++)
	{
		REGION reg = (REGION)r;
		lines[r + 1] = string("Region ") + names[r]
			+ " | Tower HP: " + to_string((int)BCastle.GetTowerHealth(reg))
			+ " | Power: " + to_string((int)BCastle.GetTowerPower(reg))
			+ " | N: " + to_string(BCastle.GetTowerMaxEnemies(reg))
			+ " | Active: " + to_string(activeCount[r])
			+ " | Killed: " + to_string(KilledCount[r]);
	}

	pGUI->PrintLines(lines, NoOfRegions + 1);
}

void Battle::RunSimulation()
{
	GUI* pGUI = new GUI;

	// Step 1: Load enemies from input file
	if (!LoadEnemiesFromFile("TestFiles/TestFile1.txt"))
	{
		pGUI->PrintMessage("Error loading input file!");
		delete pGUI;
		return;
	}

	int currentTime = 0;
	int endTime = 500 ; // Temporary
	Point p;
	

	// Step 2: 	Loop until no inactive and no active enemies are left
	while ((!InactiveEnemies.IsEmpty() || GetTotalEnemiesCount() > 0) && currentTime <= endTime)
	{
		MoveArrivedEnemies(currentTime);

		// Step 3: Prepare enemies for GUI
		UpdateEnemiesForDraw();

		// Step 4: Draw current battle state + status bar
		pGUI->DrawBattle(BEnemiesForDraw, GetTotalEnemiesCount());
		PrintStatus(pGUI, currentTime);


		// Step 5: wait for mouse click to go to the next time stmp
		pGUI->GetPointClicked(p);

		// Step 6: move enemies to the next step
		MoveEnemies();
		currentTime++;



	}

	delete pGUI;
}



Enemy* Battle::CreateEnemy(const EnemyData& data)
{
	switch (data.type)
	{
	case 1:
		return new Fighter(data.id, data.region,
			MaxDistance, data.health, data.power,
			data.reload, data.arrival);

	case 2:
		return new Healer(data.id, data.region,
			MaxDistance, data.health, data.power,
			data.reload, data.arrival);

	case 3:
		return new Freezer(data.id, data.region,
			MaxDistance, data.health, data.power,
			data.reload, data.arrival);

	default:
		return nullptr;
	}
}