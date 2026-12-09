#include "FileReading.h"
#include <fstream>

bool CharToRegion(char c, REGION& region)
{
	switch (c)
	{
	case 'A':
	case 'a':
		region = A_REG;
		return true;
	case 'B': 
	case 'b': 
		region = B_REG; 
		return true;
	case 'C': 
	case 'c': 
		region = C_REG; 
		return true;
	case 'D': 
	case 'd': 
		region = D_REG; 
		return true;
	default: 
		return false;
	}
}

bool ReadInputFile(const std::string& fileName, TowerData *tower,
	EnemyData enemies[], int& count)
{
	count = 0;
	char regChar;
	bool isSetBefore[NoOfRegions] = { false };
	std::ifstream in(fileName);
	if (!in.is_open())
		return false;

	// First line: TH N TP
	for (int i = 0; i < NoOfRegions; i++) {
		if (!(in >> tower[i].health >> tower[i].maxAttack >> tower[i].power >> regChar)) return false;
		if (!CharToRegion(regChar, tower[i].region)) return false;
		if (isSetBefore[tower[i].region])
			return false;
		isSetBefore[tower[i].region] = true;
	}

	// Then one line per enemy, until -1
	int id;
	while (in >> id && id != -1)
	{
		if (count >= MaxEnemyCount)
			return false;

		EnemyData e;
		e.id = id;
		if (!(in >> e.type >> e.arrival >> e.health >> e.power >> e.reload >> regChar))
			return false;
		if (!CharToRegion(regChar, e.region))
			return false;

		enemies[count++] = e;
	}
	return true;
}