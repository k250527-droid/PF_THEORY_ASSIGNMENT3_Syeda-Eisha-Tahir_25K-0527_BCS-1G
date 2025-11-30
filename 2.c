#include<stdio.h>

float calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets){
	if (planet>totalPlanets || fuel<=0){
		return fuel;
	}
	else{
		float fuelRemaining = fuel - consumption;
		fuelRemaining = fuelRemaining + recharge;
		if (planet%4==0){
			fuelRemaining = fuelRemaining + solarBonus;
		}
		return calculateFuel(fuelRemaining, consumption, recharge, solarBonus, planet+1, totalPlanets);
	}
}

int main(){
	int fuel, consumption, recharge, solarBonus, planet, totalPlanets;
	printf("Enter fuel: ");
	scanf("%d", &fuel);
	printf("Enter consumption: ");
	scanf("%d", &consumption);
	printf("Enter recharge: ");
	scanf("%d", &recharge);
	printf("Enter solar bonus: ");
	scanf("%d", &solarBonus);
	printf("Enter total planets: ");
	scanf("%d", &totalPlanets);
	float result = calculateFuel(fuel, consumption, recharge, solarBonus, 1, totalPlanets);
	printf("Total Fuel Remaining: %f", result);
	return 0;
}
