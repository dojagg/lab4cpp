#include <iostream>
#include <iomanip>
#include <string>
#include "WristWatch.h"

// КЛАСС WristWatch
WristWatch::WristWatch() : MechanicalWatch()                            // конструктор
{
	std::cout << "Конструктор - WristWatch" << std::endl;
	this->isWaterproof = false;
}

WristWatch::WristWatch(const char brand[], float price, int accuracy, bool isWaterproof)
	: MechanicalWatch(brand, price, accuracy)
{
	std::cout << "Конструктор - WristWatch" << std::endl;
	this->isWaterproof = isWaterproof;

}

WristWatch::~WristWatch() 
{
	std::cout << "Деструктор - WristWatch" << std::endl;
}

bool WristWatch::getWaterproof() const
{
	return this->isWaterproof;
}

void WristWatch::setWaterproof(bool waterproof)
{
	this->isWaterproof = waterproof;
}

void WristWatch::printHeader()
{
	//std::cout << std::endl;
	MechanicalWatch::printHeader();
	std::cout << std::setw(18) << "Влагозащита" << std::endl;
}


std::ostream& operator<<(std::ostream& os, const WristWatch& w)
{
	os << static_cast<const MechanicalWatch&>(w)
		 << (w.isWaterproof ? "Да" : "Нет");
	return os;
}

std::istream& operator>>(std::istream& is, WristWatch& w)
{
	is >> static_cast<MechanicalWatch&>(w);                             // ввод бренда, цены и точности
	int water;
	is >> water;
	w.isWaterproof = (water == 1);
	return is;
}
