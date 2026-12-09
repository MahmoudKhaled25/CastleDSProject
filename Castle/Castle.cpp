#include "Castle.h"
#include "..\GUI\GUI.h"
#include "../Enemies/Enemy.h"

Castle::Castle()
{
    
}

void Castle::SetTowerHealth(REGION TowerRegion, double h)
{
    int index = static_cast<int>(TowerRegion);

    if (index >= 0 && index < NoOfRegions)
        Towers[index].SetHealth(h);
}
void Castle::SetTowerPower(REGION TowerRegion, double p)
{
    int index = static_cast<int>(TowerRegion);

    if (index >= 0 && index < NoOfRegions)
        Towers[index].SetPower(p);
}

void Castle::SetTowerMaxEnemies(REGION TowerRegion, int n)
{
    Towers[TowerRegion].SetMaxEnemies(n);
}

// Get tower data

double Castle::GetTowerHealth(REGION TowerRegion) const
{
    return Towers[TowerRegion].GetHealth();
}

double Castle::GetTowerPower(REGION TowerRegion) const
{
    return Towers[TowerRegion].GetPower();
}

int Castle::GetTowerMaxEnemies(REGION TowerRegion) const
{
    return Towers[TowerRegion].GetMaxEnemies();
}

// Tower freezing

void Castle::SetTowerAccumulatedIce(REGION TowerRegion, double ice)
{
    Towers[TowerRegion].SetAccumulatedIce(ice);
}

double Castle::GetTowerAccumulatedIce(REGION TowerRegion) const
{
    return Towers[TowerRegion].GetAccumulatedIce();
}

void Castle::SetTowerFrozen(REGION TowerRegion, bool frozen)
{
    Towers[TowerRegion].SetFrozen(frozen);
}

bool Castle::GetTowerIsFrozen(REGION TowerRegion) const
{
    return Towers[TowerRegion].GetIsFrozen();
}

// Initialize all towers

void Castle::SetTowersData(REGION reg, double health, int n, double power)
{
    if (reg >= 0 && reg < NoOfRegions) {
        Towers[reg].SetHealth(health);
        Towers[reg].SetMaxEnemies(n);
        Towers[reg].SetPower(power);
    }
    else return;
}

Tower* Castle::GetTower(REGION TowerRegion)
{
    if (TowerRegion >= 0 && TowerRegion < NoOfRegions)
        return &Towers[TowerRegion];
    return nullptr;
}

void Castle::CheckAndReconstructTower(REGION TowerRegion)
{
	if (Towers[TowerRegion].GetHealth() <= criticalThreshold)
	{
		double needed = targetHealth - Towers[TowerRegion].GetHealth();
		double totalSurplus = 0.0;
		double surplus[NoOfRegions] = {0};

		for (int i = 0; i < NoOfRegions; i++)
		{
			if (i != TowerRegion && Towers[i].GetHealth() > minHealth)
			{
				surplus[i] = Towers[i].GetHealth() - minHealth;
				totalSurplus += surplus[i];
			}
		}

		if (totalSurplus <= 0)
			return;

		if (Towers[TowerRegion].IsDestroyed())
		{
			Towers[TowerRegion].SetFrozen(false);
			Towers[TowerRegion].SetAccumulatedIce(0);
			Towers[TowerRegion].SetFreezeTime(0);
		}

		double totalGained = 0.0;
		for (int i = 0; i < NoOfRegions; i++)
		{
			if (surplus[i] > 0)
			{
				double ratio = surplus[i] / totalSurplus;
				double donation = (totalSurplus < needed) ? surplus[i] : (needed * ratio);

				Towers[i].SetHealth(Towers[i].GetHealth() - donation);
				totalGained += donation;
			}
		}

		Towers[TowerRegion].SetHealth(Towers[TowerRegion].GetHealth() + totalGained);
	}
}


