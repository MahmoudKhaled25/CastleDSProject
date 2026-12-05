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
	TotalEnemiesCount =0;

	allActiveEnemies[A_REG] = &ActiveEnemies_RegA;
	allActiveEnemies[B_REG] = &ActiveEnemies_RegB;
	allActiveEnemies[C_REG] = &ActiveEnemies_RegC;
	allActiveEnemies[D_REG] = &ActiveEnemies_RegD;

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

void Battle::UpdateEnemiesForDraw(int index ,Enemy *enemy)
{

	if (enemy)
	{
		BEnemiesForDraw[index] = enemy;
	}
}

void Battle::MoveEnemies(Enemy* enemy)
{

	enemy->Move();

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
	Point p;
	
	Enemy** killedList;
	// Step 2: 	Loop until no inactive and no active enemies are left
	while (!InactiveEnemies.IsEmpty() || GetTotalEnemiesCount() > 0)
	{

		MoveArrivedEnemies(currentTime);
		//PerformEnemyActions();
		Enemy* pEnemy = nullptr;
		int index = 0;
		for (int i = 0; i < NoOfRegions; i++) {
			for (int j = 0; j < mostEnemiesCanAttack; j++) {
				enemiesShouldKill[i][j] = NULL;
			}
		}

			for (int i = 0; i < NoOfRegions; i++) {
				for (int j = 0; j < allActiveEnemies[i]->GetCount(); j++)
				{

					if (allActiveEnemies[i]->GetAt(j, pEnemy) && pEnemy != nullptr)
					{
						pEnemy->SetDrawIndex(index);
						UpdateEnemiesForDraw(index, pEnemy);
						index++;
						pEnemy->Act(*this);

						MoveEnemies(pEnemy);

						CalculatePriority(pEnemy);
						
					}
				}
				killedList  = BCastle.GetTower((REGION)i)->Attack(enemiesShouldKill[i], currentTime);
				if (killedList != nullptr)
				{
					int k = 0;
					while (killedList[k] != NULL)
					{
						int deadIdx = killedList[k]->GetDrawIndex();
						if (deadIdx >= 0 && deadIdx < index && index > 0)
						{
							index--;
							BEnemiesForDraw[deadIdx] = BEnemiesForDraw[index];
							if (BEnemiesForDraw[deadIdx] != nullptr)
								BEnemiesForDraw[deadIdx]->SetDrawIndex(deadIdx);
						}
						allActiveEnemies[i]->Remove(killedList[k]);
						KilledEnemies.Enqueue(killedList[k]);
						k++;
						KilledCount[(REGION)i]++;
					}
					delete[] killedList;
				}
			}
			

			// End the current time step
			//UpdateTowerFreezing();
		// Step 4: Draw current battle state + status bar
		pGUI->DrawBattle(BEnemiesForDraw, index);
		PrintStatus(pGUI, currentTime);


		// Step 5: wait for mouse click to go to the next time stmp
		pGUI->GetPointClicked(p);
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
			data.reload, data.arrival,EnemyType::FIGHTER);

	case 2:
		return new Healer(data.id, data.region,
			MaxDistance, data.health, data.power,
			data.reload, data.arrival, EnemyType::HEALER);

	case 3:
		return new Freezer(data.id, data.region,
			MaxDistance, data.health, data.power,
			data.reload, data.arrival, EnemyType::FREEZER);

	default:
		return nullptr;
	}
}

void Battle::CalculatePriority(Enemy* enemy)
{
	if (enemy->GetEnemyState() != ACTIVE && enemy->GetEnemyState() != FROZEN)
		return;

	double typeScore = 0.0;
	double distanceScore = 0.0;
	double powerScore = 0.0;
	double healthScore = 0.0;
	double stateScore = 0.0;
	// type 
	switch (enemy->GetType())
	{
	case FREEZER:
		typeScore = 1.0;
		break;
	case HEALER:
		typeScore = 0.7;
		break;
	case FIGHTER:
		typeScore = 0.4;
		break;
	}
	//distance
	double distance = enemy->GetDistance();
	distanceScore = (MaxDistance - distance) / (double)(MaxDistance - MinDistance);
	//power
	if (maxPower > 0)
		powerScore = enemy->GetPower() / maxPower;
	//health
	if (enemy->GetOriginalHealth() > 0)
		healthScore = 1.0 - (enemy->GetHealth() / enemy->GetOriginalHealth());
	//state
	if (enemy->GetEnemyState() == ACTIVE)
		stateScore = 1.0;
	else if (enemy->GetEnemyState() == FROZEN)
		stateScore = 0.5;

	double priority = (100.0 * (0.30 * typeScore + 0.25 * distanceScore + 0.20 * powerScore + 0.15 * healthScore + 0.10 * stateScore));
	enemy->SetPriority(priority);
	int reg = enemy->GetRegion();
	for (int i = 0; i < mostEnemiesCanAttack; i++) {
		if (enemiesShouldKill[reg][i] == NULL) {
			enemiesShouldKill[reg][i] = enemy;
			break;
		}
		else if (priority > enemiesShouldKill[reg][i]->GetPriority()) {
			for (int j = mostEnemiesCanAttack - 1; j > i; j--) {
				enemiesShouldKill[reg][j] = enemiesShouldKill[reg][j - 1];
			}
			enemiesShouldKill[reg][i] = enemy;
			break;
		}
	}
}

/*
Enemy* Battle::GetActiveEnemy(int index)
{
	if (index < 0)
		return nullptr;

	Enemy* pEnemy = nullptr;

	int countA = ActiveEnemies_RegA.GetCount();
	int countB = ActiveEnemies_RegB.GetCount();
	int countC = ActiveEnemies_RegC.GetCount();
	int countD = ActiveEnemies_RegD.GetCount();

	if (index < countA)
	{
		ActiveEnemies_RegA.GetAt(index, pEnemy);
		return pEnemy;
	}

	index -= countA;

	if (index < countB)
	{
		ActiveEnemies_RegB.GetAt(index, pEnemy);
		return pEnemy;
	}

	index -= countB;

	if (index < countC)
	{
		ActiveEnemies_RegC.GetAt(index, pEnemy);
		return pEnemy;
	}

	index -= countC;

	if (index < countD)
	{
		ActiveEnemies_RegD.GetAt(index, pEnemy);
		return pEnemy;
	}

	return nullptr;
}


void Battle::PerformEnemyActions()
{
	int count = GetActiveEnemiesCount();

	for (int i = 0; i < count; i++)
	{
		Enemy* pEnemy = GetActiveEnemy(i);

		if (pEnemy == nullptr)
			continue;

		if (pEnemy->GetEnemyState() != ACTIVE)
			continue;

		if (pEnemy->CanAct())
			pEnemy->Act(*this);
		else
			pEnemy->UpdateReload();
	}
}
void Battle::UpdateTowerFreezing()
{
	for (int i = 0; i < NoOfRegions; i++)
	{
		REGION region = (REGION)i;

		if (BCastle.GetTowerIsFrozen(region))
		{
			BCastle.SetTowerFrozen(region, false);
		}
	}
}
LinkedList<Enemy>* Battle::GetEnemiesInRegion(REGION region)
{
	switch (region)
	{
	case A_REG:
		return &ActiveEnemies_RegA;

	case B_REG:
		return &ActiveEnemies_RegB;

	case C_REG:
		return &ActiveEnemies_RegC;

	case D_REG:
		return &ActiveEnemies_RegD;

	default:
		return nullptr;
	}
}
double Battle::GetMaxPowerInRegion(REGION region)
{
	LinkedList<Enemy>* enemies = GetEnemiesInRegion(region);

	if (enemies == nullptr)
		return 0;

	double maxPower = 0;

	for (int i = 0; i < enemies->GetCount(); i++)
	{
		Enemy* currentEnemy = nullptr;

		if (!enemies->GetAt(i, currentEnemy) || currentEnemy == nullptr)
			continue;

		if (currentEnemy->GetEnemyState() != ACTIVE &&
			currentEnemy->GetEnemyState() != FROZEN)
			continue;

		if (currentEnemy->GetHealth() <= 0)
			continue;

		if (currentEnemy->GetPower() > maxPower)
		{
			maxPower = currentEnemy->GetPower();
		}
	}

	return maxPower;
}
*/
