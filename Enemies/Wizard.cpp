#include "Wizard.h"
#include "../Battle.h"

Wizard::Wizard(int id, REGION region, int distance,
	double health, double power,
	int reloadPeriod, double arrivalTime, EnemyType type)
	: Fighter(id, region, distance, health, power, reloadPeriod, arrivalTime, type)
{
	Clr = WIZARD_CLR;
	PotionCooldown = WizardPotionCooldown;
	cooldownRemaining = 0;      // when arrive throw the first potion
	CurrentPotionIndex = 0;    // start with the Weakness potion.
	EffectDuration = WizardEffectDuration;
}

void Wizard::CastPotion(Battle& battle)
{
    Castle* castle = battle.GetCastle();
    if (castle == nullptr) return;
    Tower* tower = castle->GetTower(Region);
    if (tower == nullptr || tower->IsDestroyed()) return;

    if (CurrentPotionIndex == 0)
        tower->ApplyWeakness(EffectDuration);
    else
        tower->ApplyPoison(CalculateTowerDamage() * WizardPoisonRatio, EffectDuration);

    CurrentPotionIndex = 1 - CurrentPotionIndex;
    cooldownRemaining = PotionCooldown;
}

void Wizard::Act(Battle& battle)
{
    if (State == ACTIVE)
    {
        if (cooldownRemaining > 0)
            cooldownRemaining--;
        else
            CastPotion(battle);
    }

    Fighter::Act(battle);
}