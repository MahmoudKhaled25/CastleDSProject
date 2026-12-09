#pragma once
#include "Fighter.h"

// TODO : potions logic (Weakness / Poison), see the Wizard design
class Wizard : public Fighter
{
public:
	Wizard(int id, REGION region, int distance,
		double health, double power,
		int reloadPeriod, double arrivalTime, EnemyType type);
};