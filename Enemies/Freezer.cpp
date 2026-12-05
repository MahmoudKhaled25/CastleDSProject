
#include "Freezer.h"
#include "../Battle.h"
Freezer::Freezer(int id, color r_c, REGION r_region, int d)
    : Enemy(id, r_c, r_region, d) {}
Freezer::Freezer(int id, REGION region, int distance,
    double health, double power, int reloadPeriod,
    double arrivalTime, EnemyType type)
    : Enemy(id, FREEZER_CLR, region, distance,
        health, power, reloadPeriod, 0,
        arrivalTime, INACTIVE,type)
{
}

void Freezer::Move()
{
    MoveAccordingToHealth();
}

void Freezer::Act(Battle& battle)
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

    REGION region = GetRegion();

    if (castle->GetTowerHealth(region) <= 0)
        return;

    if (castle->GetTowerIsFrozen(region))
        return;

    double iceAmount = GetPower() / 3.0;
    double maxSingleShot = TowerAccumulatedIceThreshold / 2.0;   // a single shot can never freeze the tower
    if (iceAmount > maxSingleShot)
        iceAmount = maxSingleShot;

    castle->GetTower(region)->ApplyFreeze(iceAmount);

    StartReload();
}