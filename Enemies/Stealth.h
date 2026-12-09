#pragma once
#include "Fighter.h"

class Stealth : public Fighter
{
	bool isHidden;
	int  phaseRemaining;   // steps left in the current phase (hidden / visible)
public:
	Stealth(int id, REGION region, int distance,
		double health, double power,
		int reloadPeriod, double arrivalTime, EnemyType type);

	void Act(Battle& battle) override;
	bool IsHidden() const override;
};