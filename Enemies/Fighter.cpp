
#include "Fighter.h"
#include "../Battle.h"
Fighter::Fighter(int id, color r_c, REGION r_region, int d)
    : Enemy(id, r_c, r_region, d) {}
Fighter::Fighter(int id, REGION region, int distance,
    double health, double power,
    int reloadPeriod, double arrivalTime, EnemyType type)
    : Enemy(id, FIGHTER_CLR, region, distance,
        health, power, reloadPeriod, 0,
        arrivalTime, INACTIVE, type)
{
}

void Fighter::Move()
{
    MoveAccordingToHealth();
}
double Fighter::CalculateTowerDamage() const
{
    if (State != ACTIVE || Distance <= 0)
        return 0;

    double K = 1.0;

    if (Health < OriginalHealth / 2.0)
        K = 0.5;

    return (K * Power) / Distance;
}

void Fighter::Act(Battle& battle)
{
    if (IsFrozen()) {
        UpdateFreeze();
        return;
    }

    if (!CanAct()) {
        UpdateReload();
        return;
    }

    Castle* castle = battle.GetCastle();

    if (castle == nullptr)
        return;

    double towerHealth = castle->GetTowerHealth(Region);

    if (towerHealth <= 0)
        return;

    double damage = CalculateTowerDamage(); //DET

    if (damage <= 0)
        return;

    castle->SetTowerHealth(Region, towerHealth - damage);

    StartReload();
}