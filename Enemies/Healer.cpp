
#include "Healer.h"
#include "../Battle.h"

Healer::Healer(int id, color r_c, REGION r_region, int d)
    : Enemy(id, r_c, r_region, d) {}
Healer::Healer(int id, REGION region, int distance,
    double health, double power,
    int reloadPeriod, double arrivalTime)
    : Enemy(id, HEALER_CLR, region, distance,
        health, power, reloadPeriod, 0,
        arrivalTime, INACTIVE)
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
    if (!CanAct())
        return;

    double healingPower = GetPower();

    if (healingPower <= 0)
        return;

    bool healedAny = false;

    int count = battle.GetActiveEnemiesCount();

    for (int i = 0; i < count; i++)
    {
        Enemy* target = battle.GetActiveEnemy(i);

        if (CanHealTarget(target) &&
            target->GetHealth() < target->GetOriginalHealth())
        {
            double oldHealth = target->GetHealth();

            target->ApplyHealing(healingPower);

            if (target->GetHealth() > oldHealth)
                healedAny = true;
        }
    }

    if (healedAny)
        StartReload();
}
EnemyType Healer::GetType() const
{
    return HEALER;
}