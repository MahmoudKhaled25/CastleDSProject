#include "Tower.h"
#include "../Enemies/Enemy.h"

Tower::Tower()
{
	SetHealth(TowerInitHealth);
	Power = 0;
	MaxEnemies = 0;
	FreezeTime = 0;
	accumulatedIce = 0;
	isFrozen = false;
}


void Tower::SetHealth(double h)
{
	if(h > 0)
		Health = h;
	else
		Health = 0; // killed
}

double Tower::GetHealth() const
{
	return Health;
}
void Tower::SetPower(double p) {
	if (p > 0)
		Power = p;
	else
		Power = 0;
}
double Tower::GetPower() const {
	return Power;
}
void Tower::SetMaxEnemies(int n)
{
	if (n > 0)
		MaxEnemies = n;
	else
		MaxEnemies = 0;
}

int Tower::GetMaxEnemies() const
{
	return MaxEnemies;
}

void Tower::SetAccumulatedIce(double ice)
{
	if (ice > 0)
		accumulatedIce = ice;
	else
		accumulatedIce = 0;
}

double Tower::GetAccumulatedIce() const
{
	return accumulatedIce;
}

void Tower::SetFrozen(bool frozen)
{
	isFrozen = frozen;
}

bool Tower::GetIsFrozen() const
{
	return isFrozen;
}
void Tower::SetFreezeTime(double time)
{
	if (time > 0)
		FreezeTime = time;
	else
		FreezeTime = 0;
}
double Tower::GetFreezeTime() const
{
	return FreezeTime;
}
double Tower::CalculatePriority(const Enemy& enemy, double maxPower) const
{
	if (enemy.GetEnemyState() != ACTIVE && enemy.GetEnemyState() != FROZEN)
		return -1;
	double typeScore = 0.0;
	double distanceScore = 0.0;
	double powerScore = 0.0;
	double healthScore = 0.0;
	double stateScore = 0.0;
	// type 
	switch (enemy.GetType())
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
	double distance = enemy.GetDistance();
	distanceScore =(MaxDistance - distance) / (double)(MaxDistance - MinDistance);
	//power
	if (maxPower > 0)
		powerScore = enemy.GetPower() / maxPower;
	//health
	if (enemy.GetOriginalHealth() > 0)
		healthScore = 1.0 - (enemy.GetHealth() / enemy.GetOriginalHealth());
	//state
	if (enemy.GetEnemyState() == ACTIVE)
		stateScore = 1.0;
	else if (enemy.GetEnemyState() == FROZEN)
		stateScore = 0.5;

	return 100.0*(0.30 * typeScore +0.25 * distanceScore +0.20 * powerScore +0.15 * healthScore +0.10 * stateScore);
}