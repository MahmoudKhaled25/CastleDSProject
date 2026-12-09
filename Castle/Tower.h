#pragma once
#include "..\Defs.h"
#include"../Enemies/Enemy.h"
class Tower
{
private: //encapsulation 
	double Health;
	double Power; // the power of the tower (the damage it can inflict on enemies)
	bool isFrozen; //tower is frozen or not
	int MaxEnemies; // the maximum number of enemies the tower can target
	double FreezeTime; // the time for which the tower is frozen
	double accumulatedIce; // the amount of ice accumulated on the tower
	int totalShots;
	int iceShots;
	double totalDamage;
	int weaknessRemaining;   // remaning time for weakness
	int poisonRemaining;     // remaning time for poison
	double poisonDamage;        // damage from poison

public:

	Tower();
	void SetHealth(double h);
	double GetHealth() const;

	void SetPower(double p);
	double GetPower() const;

	void SetMaxEnemies(int n);
	int GetMaxEnemies() const;

	void SetAccumulatedIce(double ice);
	double GetAccumulatedIce() const;

	void SetFrozen(bool frozen);
	bool GetIsFrozen() const;

	void SetFreezeTime(double time);
	double GetFreezeTime() const;

	bool IsDestroyed() const;
	bool CanAct() const;

	bool CanFireIce() const;

	double CalculateEnemyDamage(Enemy* enemy) const;
	Enemy** Attack(Enemy* targets[], int currentTimeStep);
	void TakeDamage(double damage);
	void ApplyFreeze(double iceAmount);
	void UpdateFreeze();

	double GetTotalDamage() const;

	void   ApplyWeakness(int duration);
	void   ApplyPoison(double damagePerStep, int duration);
	double GetEffectivePower() const;
	void   UpdateEffects();
};

