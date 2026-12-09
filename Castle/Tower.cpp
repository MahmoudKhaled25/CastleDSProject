#include "Tower.h"
#include "../Enemies/Enemy.h"
#include <cstdlib>
Tower::Tower()
{
	SetHealth(TowerInitHealth);
	Power = 0;
	MaxEnemies = 0;
	FreezeTime = 0;
	accumulatedIce = 0;
	isFrozen = false;
	totalShots = 0;
	iceShots = 0;
	totalDamage = 0;
	weaknessRemaining = poisonRemaining = 0;
	poisonDamage = 0;

}


void Tower::SetHealth(double h)
{
	if(h > 0)
		Health = h;
	else
		Health = 0; // killed
}

double Tower::GetHealth() const
{
	return Health;
}
void Tower::SetPower(double p) {
	if (p > 0)
		Power = p;
	else
		Power = 0;
}
double Tower::GetPower() const {
	return Power;
}
void Tower::SetMaxEnemies(int n)
{
	if (n <= 0)
		MaxEnemies = 0;
	else if (n > mostEnemiesCanAttack)
		MaxEnemies = mostEnemiesCanAttack;
	else
		MaxEnemies = n;
}

int Tower::GetMaxEnemies() const
{
	return MaxEnemies;
}

void Tower::SetAccumulatedIce(double ice)
{
	if (ice > 0)
		accumulatedIce = ice;
	else
		accumulatedIce = 0;
}

double Tower::GetAccumulatedIce() const
{
	return accumulatedIce;
}

void Tower::SetFrozen(bool frozen)
{
	isFrozen = frozen;
}

bool Tower::GetIsFrozen() const
{
	return isFrozen;
}
void Tower::SetFreezeTime(double time)
{
	if (time > 0)
		FreezeTime = time;
	else
		FreezeTime = 0;
}
double Tower::GetFreezeTime() const
{
	return FreezeTime;
}

bool Tower::IsDestroyed() const
{
	return Health <= 0;
}

bool Tower::CanAct() const
{
	return !IsDestroyed() && !isFrozen;
}

bool Tower::CanFireIce() const
{
	// ice shots never exceed 20% of all shots
	if ((iceShots + 1) * 5 > (totalShots + 1))
		return false;

	// random decision (30% chance when allowed)
	return (rand() % 100) < 30;
}

void Tower::TakeDamage(double damage)
{
	if (damage <= 0 || IsDestroyed())
		return;

	totalDamage += (damage > Health) ? Health : damage;   // only what the tower really lost		ex: if the tower's health = 7 and the damage = 8 the 'total damage' the tower took will be only 7
	SetHealth(Health - damage);
}

void Tower::ApplyFreeze(double iceAmount)
{
	if (IsDestroyed() || iceAmount <= 0)
		return;

	accumulatedIce += iceAmount;

	if (accumulatedIce >= TowerAccumulatedIceThreshold)
	{
		isFrozen = true;
		FreezeTime = 2; 
		accumulatedIce = 0;
	}
}

void Tower::UpdateFreeze()
{
	if (isFrozen)
	{
		FreezeTime--;
		if (FreezeTime <= 0)
		{
			FreezeTime = 0;
			isFrozen = false;
		}
	}
}

double Tower::CalculateEnemyDamage(Enemy*enemy) const
{
	if (!enemy->IsAlive() || enemy->GetDistance() <= 0)
		return 0;

	double k = (enemy->GetType() == HEALER) ? 2.0 : 1.0;
	double damage = (1.0 / enemy->GetDistance()) * GetEffectivePower() * (1.0 / k);
	return damage;
}

Enemy** Tower::Attack(Enemy* targets[], int currentTimeStep)
{
	if (isFrozen)
	{
		UpdateFreeze();
		return nullptr; 
	}

	if (IsDestroyed())
		return nullptr;

	int limit = MaxEnemies;

	Enemy** killed = new Enemy * [limit+1];
	for (int i= 0; i <= limit; i++) {
		killed[i] = NULL;
	}
	int killedCount = 0;
	for (int i = 0; i < limit; i++)
	{
		Enemy* target = targets[i];
		if (target != nullptr && target->IsAlive())
		{

			target->SetFirstShotTime(currentTimeStep);

			if (CanFireIce() && !target->IsFrozen())
			{
				target->Freeze();
				iceShots++;
				totalShots++;
			}
			else {
				double damage = CalculateEnemyDamage(target);
				target->TakeDamage(damage);
				totalShots++;
				if (target->GetHealth() <= 0)
				{
					target->RecordKill(currentTimeStep);
					killed[killedCount] = target;
					killedCount++;
				}
			}
		}
	}
	return killed;
}

double Tower::GetTotalDamage() const
{
	return totalDamage;
}

void Tower::ApplyWeakness(int duration)
{
	if (duration > weaknessRemaining)
		weaknessRemaining = duration;
}

void Tower::ApplyPoison(double damagePerStep, int duration)
{
	if (damagePerStep > poisonDamage)
		poisonDamage = damagePerStep;
	if (duration > poisonRemaining)
		poisonRemaining = duration;
}

double Tower::GetEffectivePower() const
{
	if (weaknessRemaining > 0)
	{
		return Power * (1.0 - WizardWeaknessRatio);
	}
	else
	{
		return Power;
	}
}

// Updates the tower's effects clears them if destroyed
// applies poison damage and decreases effect durations
void Tower::UpdateEffects()
{
	if (IsDestroyed())
	{
		weaknessRemaining = poisonRemaining = 0;
		poisonDamage = 0;
		return;
	}

	if (poisonRemaining > 0)
	{
		TakeDamage(poisonDamage);
		poisonRemaining--;
		if (poisonRemaining == 0)
			poisonDamage = 0;
	}

	if (weaknessRemaining > 0)
		weaknessRemaining--;
}