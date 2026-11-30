#include <conio.h>
#include <Windows.h>
#include <cstdlib>

#include "Battle.h"

#include <iostream>

// color function
void textattr(int i) {
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), i);
}

int Battle::ShowModeMenu()
{
	int pos = 0;
	char ch;

	char* menu[2] = { "Interactive Mode","Silent Mode" };

	while (true)
	{
		system("cls");

		textattr(0x07);
		std::cout << "-------- Castle Battle: Select Mode --------" << std::endl;

		for (int i = 0; i < 2; i++) {
			textattr(0x07);

			if (i == pos)
				textattr(0x03);

			std::cout << menu[i] << std::endl;
		}

		textattr(0x07);

		ch = _getch();

		if (ch == -32)
		{
			ch = _getch();

			if (ch == 80)       // down
			{
				pos++;
				if (pos > 1)
					pos = 0;
			}

			if (ch == 72)       // up
			{
				pos--;
				if (pos < 0)
					pos = 1;
			}
		}

		if (ch == 13)           // Enter
		{
			system("cls");
			return pos;         // 0 = Interactive, 1 = Silent
		}
	}
}


Battle::Battle()
{
	EnemyCount = 0;

	for (int i = 0; i < NoOfRegions; i++)
		KilledCount[i] = 0;
}

void Battle::AddEnemy(Enemy* Ptr)
{
	if (EnemyCount < MaxEnemyCount)
		BEnemiesForDraw[EnemyCount++] = Ptr;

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

		ActiveEnemies.Insert(enemy);
	}
}

void Battle::UpdateEnemiesForDraw()
{
	EnemyCount = ActiveEnemies.GetCount();

	for (int i = 0; i < EnemyCount; i++)
	{
		if (!ActiveEnemies.GetAt(i, BEnemiesForDraw[i]))
		{
			EnemyCount = i;
			break;
		}
	}
}

void Battle::MoveEnemies()
{
	Enemy* pEnemy = nullptr;
	int count = ActiveEnemies.GetCount();

	for (int i = 0; i < count; i++)
	{
		if (ActiveEnemies.GetAt(i, pEnemy) && pEnemy != nullptr)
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
	int activeCount[NoOfRegions] = { 0, 0, 0, 0 };
	Enemy* pEnemy = nullptr;
	for (int i = 0; i < ActiveEnemies.GetCount(); i++)
		if (ActiveEnemies.GetAt(i, pEnemy))
			activeCount[pEnemy->GetRegion()]++;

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
	int mode = ShowModeMenu();

	if (mode == 1) {    // Silent mode
		std::cout << "Silent mode is not implemented yet." << std::endl;
		std::cout << "Press any key to exit..." << std::endl;
		_getch();
		return;
	}

	// Interactive mode --> the existing code continues exactly as it is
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
	while ((!InactiveEnemies.IsEmpty() || ActiveEnemies.GetCount() > 0) && currentTime <= endTime)
	{
		MoveArrivedEnemies(currentTime);

		// Step 3: Prepare enemies for GUI
		UpdateEnemiesForDraw();

		// Step 4: Draw current battle state + status bar
		pGUI->DrawBattle(BEnemiesForDraw, EnemyCount);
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