#include "Stealth.h"
#include "../Battle.h"

Stealth::Stealth(int id, REGION region, int distance,
	double health, double power,
	int reloadPeriod, double arrivalTime, EnemyType type)
	: Fighter(id, region, distance, health, power, reloadPeriod, arrivalTime, type)
{
	isHidden = true;                        // arrives hidden
	phaseRemaining = StealthHiddenPeriod;
	Clr = STEALTH_HIDDEN_CLR;
}

bool Stealth::IsHidden() const
{
	return isHidden;
}

void Stealth::Act(Battle& battle)
{
	// 1) hide/show cycle: when the current phase ends, switch to the other one
	if (phaseRemaining == 0)
	{
		isHidden = !isHidden;
		phaseRemaining = isHidden ? StealthHiddenPeriod : StealthVisiblePeriod;
		Clr = isHidden ? STEALTH_HIDDEN_CLR : STEALTH_CLR;
	}
	phaseRemaining--;

	// 2) attack the tower exactly like a Fighter (it still attacks while hidden)
	Fighter::Act(battle);
}