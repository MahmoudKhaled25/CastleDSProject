#pragma once

#include "..\Defs.h"
#include "..\CMUgraphicsLib\CMUgraphics.h"
#include "..\GUI\GUI.h"
#include "../Enemies/Enemy.h"
#include "Tower.h"

const double criticalThreshold = 10.0;
const double targetHealth = 50.0;
const double minHealth = 15.0;


class Castle
{
private:

    Tower Towers[NoOfRegions];

public:

    Castle();

    // Set tower data
    void SetTowerHealth(REGION TowerRegion, double h);
    void SetTowerPower(REGION TowerRegion, double p);
    void SetTowerMaxEnemies(REGION TowerRegion, int n);

    // Get tower data
    double GetTowerHealth(REGION TowerRegion) const;
    double GetTowerPower(REGION TowerRegion) const;
    int GetTowerMaxEnemies(REGION TowerRegion) const;

    // Tower freezing
    void SetTowerAccumulatedIce(REGION TowerRegion, double ice);
    double GetTowerAccumulatedIce(REGION TowerRegion) const;

    void SetTowerFrozen(REGION TowerRegion, bool frozen);
    bool GetTowerIsFrozen(REGION TowerRegion) const;

    // Initialize all towers  TH , N , TP
    void SetTowersData(REGION reg, double health, int n, double power);
   

    Tower* GetTower(REGION TowerRegion);

    void CheckAndReconstructTower(REGION TowerRegion);
};