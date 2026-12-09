#include <conio.h>
#include <Windows.h>
#include <cstdlib>
#include <fstream>

#include "Battle.h"

#include <iostream>


Battle::Battle()
{
	srand(1);
	TotalEnemiesCount = 0;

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


int Battle::GetTotalEnemiesCount() {
	return (ActiveEnemies_RegA.GetCount() + ActiveEnemies_RegB.GetCount() + ActiveEnemies_RegC.GetCount() + ActiveEnemies_RegD.GetCount());
}
bool Battle::LoadEnemiesFromFile(const std::string& fileName)
{
	TowerData tower[NoOfRegions];
	EnemyData enemies[MaxEnemyCount];
	int count = 0;

	// Step 1: Read data from file
	if (!ReadInputFile(fileName, tower, enemies, count))
		return false;

	// Step 2: Initialize Castle
	for(int i=0; i<NoOfRegions; i++)
	BCastle.SetTowersData(
		tower[i].region,
		tower[i].health,
		tower[i].maxAttack,
		tower[i].power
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

		// if the tower of its region is destroyed, the enemy goes to the next alive region (clockwise)
#if !ENABLE_reconstructionTowers
		REGION target;
		if (FindAliveRegion(enemy->GetRegion(), target))
			enemy->SetRegion(target);
#endif

		allActiveEnemies[enemy->GetRegion()]->Insert(enemy);
	}
}

void Battle::UpdateEnemiesForDraw(int index, Enemy* enemy)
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
	const char names[NoOfRegions] = { 'A', 'B', 'C', 'D' };
	string lines[NoOfRegions + 1];

	lines[0] = "Time step: " + to_string(currentTime);

	for (int r = 0; r < NoOfRegions; r++)
	{
		REGION reg = (REGION)r;

		// count active enemies of each type in this region
		int fighters = 0, healers = 0, freezers = 0, stealths = 0, wizards = 0;
		Enemy* pEnemy = nullptr;
		for (int j = 0; j < allActiveEnemies[r]->GetCount(); j++)
		{
			if (allActiveEnemies[r]->GetAt(j, pEnemy) && pEnemy != nullptr)
			{
				switch (pEnemy->GetType())
				{
				case FIGHTER:
					fighters++;
					break;
				case HEALER:
					healers++;
					break;
				case FREEZER:
					freezers++;
					break;
				case STEALTH:
					stealths++;
					break;
				case WIZARD:
					wizards++;
					break;
				}
			}
		}

		lines[r + 1] = string("Region ") + names[r]
			+ " | Tower HP: " + to_string((int)BCastle.GetTowerHealth(reg))
			+ " | Power: " + to_string((int)BCastle.GetTowerPower(reg))
			+ " | N: " + to_string(BCastle.GetTowerMaxEnemies(reg))
			+ " | Active: " + to_string(activeCount[r])
			+ " (F:" + to_string(fighters) + " H:" + to_string(healers) + " Z:" + to_string(freezers) + ")" + " S:" + to_string(stealths) + " W:" + to_string(wizards) + ")"
			+ " | Killed: " + to_string(KilledCount[r]);
	}

	pGUI->PrintLines(lines, NoOfRegions + 1);
}

void Battle::RunSimulation()
{
	Menu menu;
	string fileName;
	int mode = menu.Show(fileName);

	if (mode == 1)    
		RunSilent(fileName);
	else
		RunInteractive(fileName);
}
	
void Battle::RunInteractive(const string& fileName)
{
	GUI* pGUI = new GUI;

	if (!LoadEnemiesFromFile(fileName))
	{
		pGUI->PrintMessage("Error loading input file!");
		delete pGUI;
		return;
	}

	int currentTime = 0;
	Point p;

	while (CheckGameResult() == 0)
	{
		int drawCount = 0;
		SimulateStep(currentTime, drawCount);          // everything except drawing

		pGUI->DrawBattle(BEnemiesForDraw, drawCount);  // draw
		PrintStatus(pGUI, currentTime);                // status bar

		pGUI->GetPointClicked(p);                      // wait for a click
		currentTime++;
	}

	// the output file is produced in both modes
	int result = CheckGameResult();
	WriteOutputFile(MakeOutputName(fileName), result);

	pGUI->PrintMessage(result == 1 ? "Game is WIN. Click to exit." : "Game is LOSS. Click to exit.");
	pGUI->GetPointClicked(p);

	delete pGUI;
}

void Battle::RunSilent(const string& fileName)
{
	if (!LoadEnemiesFromFile(fileName))
	{
		std::cout << "Error loading input file!" << std::endl;
		_getch();
		return;
	}

	int currentTime = 0;
	while (CheckGameResult() == 0)
	{
		int drawCount = 0;                 // not used in silent mode
		SimulateStep(currentTime, drawCount);
		currentTime++;
	}

	int result = CheckGameResult();
	string outName = MakeOutputName(fileName);
	WriteOutputFile(outName, result);

	std::cout << "Simulation finished in " << currentTime << " time steps." << std::endl;
	std::cout << "Game is " << (result == 1 ? "WIN" : "LOSS") << std::endl;
	std::cout << "Output file: " << outName << std::endl;
	std::cout << "Press any key to exit..." << std::endl;
	_getch();
}

void Battle::SimulateStep(int currentTime, int& drawCount)
{
	MoveArrivedEnemies(currentTime);
	Enemy* pEnemy = nullptr;
	int index = 0;
	for (int i = 0; i < NoOfRegions; i++) {
		int n = BCastle.GetTowerMaxEnemies((REGION)i); // gets each tower max enemies by casting i variable and passing it to the method
		for (int j = 0; j < n; j++) {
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
		Enemy** killedList = BCastle.GetTower((REGION)i)->Attack(enemiesShouldKill[i], currentTime);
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
		BCastle.GetTower((REGION)i)->UpdateEffects();
#if ENABLE_reconstructionTowers
		BCastle.CheckAndReconstructTower(REGION(i));
#endif
	}
#if !ENABLE_reconstructionTowers
	HandleDestroyedTowers();   // move the enemies of destroyed towers to the next region (clockwise)
#endif

	drawCount = index;
}

int Battle::CheckGameResult()
{
	if (InactiveEnemies.IsEmpty() && GetTotalEnemiesCount() == 0)
		return 1;      // win
	if (AllTowersDestroyed())
		return 2;      // loss
	return 0;          // still running
}

Enemy* Battle::CreateEnemy(const EnemyData& data)
{
	switch (data.type)
	{
	case 1:
		return new Fighter(data.id, data.region,
			MaxDistance, data.health, data.power,
			data.reload, data.arrival, EnemyType::FIGHTER);

	case 2:
		return new Healer(data.id, data.region,
			MaxDistance, data.health, data.power,
			data.reload, data.arrival, EnemyType::HEALER);

	case 3:
		return new Freezer(data.id, data.region,
			MaxDistance, data.health, data.power,
			data.reload, data.arrival, EnemyType::FREEZER);
	case 4:
		return new Stealth(data.id, data.region,
			MaxDistance, data.health, data.power,
			data.reload, data.arrival, EnemyType::STEALTH);

	case 5:
		return new Wizard(data.id, data.region,
			MaxDistance, data.health, data.power,
			data.reload, data.arrival, EnemyType::WIZARD);

	default:
		return nullptr;
	}
}

void Battle::CalculatePriority(Enemy* enemy)
{
	if (enemy->GetEnemyState() != ACTIVE && enemy->GetEnemyState() != FROZEN)
		return;

	if (enemy->IsHidden())      // the tower cannot target a hidden enemy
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
	case STEALTH:
		typeScore = 0.5;
		break;
	case WIZARD:
		typeScore = 0.9;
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
	int n = BCastle.GetTowerMaxEnemies((REGION)reg);
	for (int i = 0; i < n; i++) {
		if (enemiesShouldKill[reg][i] == NULL) {
			enemiesShouldKill[reg][i] = enemy;
			break;
		}
		else if (priority > enemiesShouldKill[reg][i]->GetPriority()) {
			for (int j = n - 1; j > i; j--) {
				enemiesShouldKill[reg][j] = enemiesShouldKill[reg][j - 1];
			}
			enemiesShouldKill[reg][i] = enemy;
			break;
		}
	}
}


// Tower destruction


REGION Battle::GetNextRegion(REGION region)
{
	return (REGION)((region + 1) % NoOfRegions);   // A->B->C->D->A
}

bool Battle::FindAliveRegion(REGION start, REGION& result)
{
	if (AllTowersDestroyed())
		return false;

	REGION r = start;
	for (int i = 0; i < NoOfRegions; i++)
	{
		if (BCastle.GetTowerHealth(r) > 0)
		{
			result = r;
			return true;
		}
		r = GetNextRegion(r);
	}
	return false;
}

bool Battle::AllTowersDestroyed()
{
	for (int i = 0; i < NoOfRegions; i++)
		if (BCastle.GetTowerHealth((REGION)i) > 0)
			return false;
	return true;
}

void Battle::TransportEnemies(REGION from,REGION to)
{
	if (from == to)
		return;

	Enemy* pEnemy = nullptr;
	while (allActiveEnemies[from]->GetAt(0, pEnemy))
	{
		allActiveEnemies[from]->Remove(pEnemy);
		pEnemy->SetRegion(to);              // distance is unchanged
		allActiveEnemies[to]->Insert(pEnemy);
	}
}

void Battle::HandleDestroyedTowers()
{
	for (int i = 0; i < NoOfRegions; i++)
	{
		REGION region = (REGION)i;
		if (BCastle.GetTowerHealth(region) > 0)
			continue;

		REGION target;
		if (FindAliveRegion(GetNextRegion(region), target))
			TransportEnemies(region, target);
	}
}



/* output file implementation */

// TestFiles/TestFile3.txt  ->  TestFiles/Output_TestFile3.txt
string Battle::MakeOutputName(const string& inputPath)
{
	int start = 0;
	for (int i = 0; i < (int)inputPath.size(); i++)
		if (inputPath[i] == '/' || inputPath[i] == '\\')
			start = i + 1;

	return inputPath.substr(0, start) + "Output_" + inputPath.substr(start);
}
// order by kill time, then first-shot delay as mentioned in the requirements
static bool KilledBefore(Enemy* a, Enemy* b)
{
	if (a->GetKillTime() != b->GetKillTime())
		return a->GetKillTime() < b->GetKillTime();
	return a->GetFirstShotDelay() < b->GetFirstShotDelay();
}

void Battle::WriteOutputFile(const string& path, int result)
{
	// take the killed enemies out of the queue to sort them
	int n = KilledEnemies.GetCount();
	Enemy** arr = new Enemy * [n > 0 ? n : 1]; // array of pointers 
	Enemy* e = nullptr;
	for (int i = 0; i < n; i++)
	{
		KilledEnemies.Dequeue(e);
		arr[i] = e;
	}

	// insertion sort (no STL)
	for (int i = 1; i < n; i++)
	{
		Enemy* key = arr[i];
		int j = i - 1;
		while (j >= 0 && KilledBefore(key, arr[j]))
		{
			arr[j + 1] = arr[j];
			j--;
		}
		arr[j + 1] = key;
	}

	std::ofstream out(path.c_str());
	if (out) // to check that opening the file he will write in is avalible
	{
		out.setf(std::ios::fixed);
		out.precision(2);  

		double sumFD = 0, sumKD = 0;

		out << "KTS S FD KD LT\n";
		for (int i = 0; i < n; i++)
		{
			double fd = arr[i]->GetFirstShotDelay();
			double kd = arr[i]->GetKillDelay();
			sumFD += fd;
			sumKD += kd;
			out << arr[i]->GetKillTime() << " " << arr[i]->GetID() << " "
				<< fd << " " << kd << " " << arr[i]->GetLifetime() << "\n";
		}

		out << "T1_Total_Damage T2_Total_Damage T3_Total_Damage T4_Total_Damage\n";
		for (int r = 0; r < NoOfRegions; r++)
			out << BCastle.GetTower((REGION)r)->GetTotalDamage() << " ";
		out << "\n\n";

		out << "Game is " << (result == 1 ? "WIN" : "LOSS") << "\n";

		double avgFD = (n > 0) ? sumFD / n : 0;
		double avgKD = (n > 0) ? sumKD / n : 0;

		if (result == 1)
		{
			out << "Total Enemies = " << n << "\n";
		}
		else
		{
			int alive = InactiveEnemies.GetCount() + GetTotalEnemiesCount();
			out << "Killed Enemies = " << n << "\n";
			out << "Alive Enemies = " << alive << "\n";
		}
		out << "Average First-Shot Delay = " << avgFD << "\n";
		out << "Average Kill Delay = " << avgKD << "\n";
	}

	// give the killed enemies back to the queue (Battle still owns them)
	// we will delete them with Battle Destructor
	for (int i = 0; i < n; i++)
		KilledEnemies.Enqueue(arr[i]);
	delete[] arr;
}


Battle::~Battle()
{
	Enemy* e = nullptr;

	// 1) enemies that never arrived
	while (InactiveEnemies.Dequeue(e))
		delete e;

	// 2) killed enemies
	while (KilledEnemies.Dequeue(e))
		delete e;

	// 3) enemies still alive in the 4 regions
	for (int r = 0; r < NoOfRegions; r++)
	{
		while (allActiveEnemies[r]->GetAt(0, e))
		{
			allActiveEnemies[r]->RemoveAt(0);
			delete e;
		}
	}
}