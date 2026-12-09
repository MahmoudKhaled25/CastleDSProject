#pragma once
#include "Fighter.h"

// TODO : potions logic (Weakness / Poison), see the Wizard design
class Wizard : public Fighter
{
    int PotionCooldown;       // waiting time between potions
    int cooldownRemaining;    // remaining steps until the next potion
    int CurrentPotionIndex;   // 0 = Weakness, 1 = Poison
    int EffectDuration;       

    void CastPotion(Battle& battle);

public:
	Wizard(int id, REGION region, int distance,
		double health, double power,
		int reloadPeriod, double arrivalTime, EnemyType type);

    void Act(Battle& battle) override;
};