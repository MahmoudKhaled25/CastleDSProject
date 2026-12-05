
#include "Healer.h"
#include "../Battle.h"

Healer::Healer(int id, color r_c, REGION r_region, int d)
    : Enemy(id, r_c, r_region, d) {}
Healer::Healer(int id, REGION region, int distance,
    double health, double power,
    int reloadPeriod, double arrivalTime, EnemyType type)
    : Enemy(id, HEALER_CLR, region, distance,
        health, power, reloadPeriod, 0,
        arrivalTime, INACTIVE,type)
{
}

void Healer::Move()
{
    MoveAccordingToHealth();
}

bool Healer::CanHealTarget(const Enemy* target) const
{
    if (State != ACTIVE || target == nullptr)
        return false;

    if (target == this)
        return false;

    if (target->GetEnemyState() != ACTIVE)
        return false;

    if (!target->IsAlive())
        return false;

    if (target->GetRegion() != Region)
        return false;

    int difference = target->GetDistance() - Distance;

    if (difference < 0)
        difference = -difference;

    return difference <= 2;
}
void Healer::Act(Battle& battle)
{
    if (IsFrozen()) {
        UpdateFreeze();
        return;
    }

    if (!CanAct()) {
        UpdateReload();
        return;
    }

    double healingPower = GetPower();

    if (healingPower <= 0)
        return;

    int count = battle.allActiveEnemies[Region]->GetCount();
    Enemy* target = NULL , *temp = NULL;
    double minHealth = 10000;
    for (int i = 0; i < count; i++)
    {

        battle.allActiveEnemies[Region]->GetAt(i, temp);

        if (temp
            &&CanHealTarget(temp) &&
            temp->GetHealth() < temp->GetOriginalHealth()
            && temp != this
            && temp->GetHealth() < minHealth)
        {
            target = temp;
            minHealth = temp->GetHealth();
        }
    }
    if (target) {

        target->ApplyHealing(healingPower);
            StartReload();
    }
}