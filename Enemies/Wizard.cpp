#include "Wizard.h"

Wizard::Wizard(int id, REGION region, int distance,
	double health, double power,
	int reloadPeriod, double arrivalTime, EnemyType type)
	: Fighter(id, region, distance, health, power, reloadPeriod, arrivalTime, type)
{
	Clr = WIZARD_CLR;
}