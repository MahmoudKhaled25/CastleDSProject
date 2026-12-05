#include "Enemy.h"

Enemy::Enemy( int id,color r_c, REGION r_region, int d)
{
	ID = id;
	Clr = r_c;
	Region = r_region;
	Health = 0;
	OriginalHealth = 0;
	Power = 0;
	ArrivalTime = 0;
	ReloadPeriod = 0;
	ReloadRemaining = 0;
	FreezeRemaining = 0;
	FirstShotTime = 0;
	State = INACTIVE;
	MoveCounter = 0;
	SetDistance(d);
	KillTime = 0;
	WasShot = false;
	WasKilled = false;
	Priority = -1;
	drawIndex = -1;
}
Enemy::Enemy(int id, color r_c, REGION r_region, int d, double health, double power, int reloadPeriod,
	int freezeRemaining, double arrivalTime, EnemyState state, EnemyType type)
{
	ID = id;
	Clr = r_c;
	Region = r_region;
	Health = health;
	OriginalHealth = health;
	Power = power;
	ReloadPeriod = reloadPeriod;
	ReloadRemaining = 0;
	FreezeRemaining = freezeRemaining;
	ArrivalTime = arrivalTime;
	State = state;
	Type = type;
	FirstShotTime = 0;
	MoveCounter = 0;
	SetDistance(d);
	KillTime = 0;
	WasShot = false;
	WasKilled = false;
	Priority = -1;
	drawIndex = -1;
}

Enemy::~Enemy()
{
}
int Enemy::GetID() const
{
	return ID;
}

color Enemy::GetColor() const
{
	return Clr;
}

REGION Enemy::GetRegion() const
{
	return Region;
}
double Enemy::GetHealth() const
{
	return Health;
}
double Enemy::GetOriginalHealth() const
{
	return OriginalHealth;
}
int Enemy::GetReloadPeriod() const
{
	return ReloadPeriod;
}
int Enemy::GetReloadRemaining() const
{
	return ReloadRemaining;
}
int Enemy::GetFreezeRemaining() const
{
	return FreezeRemaining;
}
double Enemy::GetArrivalTime() const
{
	return ArrivalTime;
}
double Enemy::GetPower() const
{
	return Power;
}
EnemyState Enemy::GetEnemyState() const
{
	return State;
}
double Enemy::GetFirstShotTime() const
{
	return FirstShotTime;
}
// Setters
void Enemy::SetEnemyState(EnemyState state)
{
	State = state;
}
void Enemy::SetID(int id)
{
	ID = id;
}

void Enemy::SetRegion(REGION region)
{
	Region = region;
}

void Enemy::SetHealth(double health)
{
	if (health <= 0)
		Health = 0;
	else if (health > OriginalHealth)
		Health = OriginalHealth;
	else
		Health = health;

	if (Health == 0)
		State = KILLED;
}


void Enemy::SetOriginalHealth(double health)
{
	OriginalHealth = health;
}

void Enemy::SetPower(double power)
{
	Power = (power > 0) ? power : 0;
}

void Enemy::SetReloadPeriod(int reloadPeriod)
{
	ReloadPeriod = reloadPeriod;
}

void Enemy::SetArrivalTime(double arrivalTime)
{
	ArrivalTime = arrivalTime;
}

void Enemy::SetFreezeRemaining(int freezeRemaining)
{
	FreezeRemaining = freezeRemaining;
}

void Enemy::SetReloadRemaining(int reloadRemaining)
{
	ReloadRemaining = reloadRemaining;
}

void Enemy::SetFirstShotTime(double time)
{
	if (!WasShot)
	{
		FirstShotTime = time;
		WasShot = true;
	}
}
void Enemy::DecrementDist()
{
	if (Distance > MinDistance)
		Distance--;
}

void Enemy::SetDistance(int d)
{
	if (d >= MinDistance && d <= MaxDistance)
		Distance = d;
	else
		Distance = MaxDistance;
}

int Enemy::GetDistance() const
{
	return Distance;
}

void Enemy::SetType(EnemyType type) {
	Type = type;
}

EnemyType Enemy::GetType() const {
	return Type;
}

void Enemy::SetPriority(double priority) {
	Priority = priority;
}
double Enemy::GetPriority() const {
	return Priority;
}

void Enemy::MoveAccordingToHealth()
{
	if (State != ACTIVE)
		return;

	if (Health < OriginalHealth / 2)
	{
		MoveCounter++;

		if (MoveCounter == 2)
		{
			DecrementDist();
			MoveCounter = 0;   // علشان يصفر العداد ويبدأ من جديد
		}
	}
	else
	{
		DecrementDist();
		MoveCounter = 0;
	}
}
void Enemy::TakeDamage(double damage)
{
	if (damage <= 0 || State == INACTIVE || State == KILLED)
		return;

	Health -= damage;

	if (Health <= 0)
	{
		Health = 0;
		State = KILLED;
	}
}
void Enemy::ApplyHealing(double amount)
{
	if (amount <= 0 || State != ACTIVE || Health <= 0)
		return;

	Health += amount;

	if (Health > OriginalHealth)
		Health = OriginalHealth;
}
bool Enemy::IsAlive() const
{
	return Health > 0 && State != KILLED;
}
bool Enemy::IsFrozen() const
{
	return State == FROZEN;
}

bool Enemy::CanAct() const
{
	return State == ACTIVE && ReloadRemaining == 0;
}
void Enemy::StartReload()
{
	ReloadRemaining = ReloadPeriod;
}
void Enemy::UpdateReload()
{
	if (ReloadRemaining > 0)
		ReloadRemaining--;     // لحد ما توصل للصفر
}
void Enemy::RecordKill(double currentTime)
{
	if (!WasKilled)
	{
		KillTime = currentTime;
		WasKilled = true;
	}
}
void Enemy::SetKillTime(int killtime) {
	KillTime = killtime;
}

int Enemy::GetKillTime() const
{
	return KillTime;
}

void Enemy::SetDrawIndex(int index) {
	drawIndex = index;
}

int Enemy::GetDrawIndex() const
{
	return drawIndex;
}
double Enemy::GetFirstShotDelay() const
{
	if (!WasShot)
		return -1;

	return FirstShotTime - ArrivalTime;
}
double Enemy::GetKillDelay() const
{
	if (!WasShot || !WasKilled)
		return -1;

	return KillTime - FirstShotTime;
}
double Enemy::GetLifetime() const
{
	if (!WasKilled)
		return -1;

	return KillTime - ArrivalTime;
}

void Enemy::Freeze() 
{
	if (IsAlive()) {
		State = FROZEN;
		FreezeRemaining = 3;
	}
}

void Enemy::UpdateFreeze() {
	if (IsFrozen()) {
		FreezeRemaining--;
		if (FreezeRemaining <= 0) {
			FreezeRemaining = 0;
			State = ACTIVE;
		}
		return;
	}
}