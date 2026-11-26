#include "Watch.h"
#include "Queue.h"
#include "DeskWatch.h"
#include "SmartWatch.h"
#include "WristWatch.h"
#include "Menu.h"

void fillCatalog(Queue<DeskWatch*>& dq, Queue<WristWatch*>& wq, Queue<SmartWatch*>& sq, int mode)   // начальное заполнение каталога 
{
	if (mode == 1)
	{
		int count = 0;
		std::cout << "Введите кол-во часов -  ";
		std::cin >> count;

		for (int i = 0; i < count; i++)
		{
			int menuChoice;
			std::cout << "\nВыберите тип для часов #" << i + 1 << ":" << std::endl;
			std::cout << "1. Наручные" << std::endl;
			std::cout << "2. Настольные" << std::endl;
			std::cout << "3. Умные" << std::endl;
			std::cout << "Ваш выбор : ";
			std::cin >> menuChoice;
			std::cin.ignore();

			const char* text;
			if (menuChoice == 1)
			{
				text = "Водонепроницаемость(1/0): ";
				addWatch(wq, text);
			}
			else if (menuChoice == 2)
			{
				text = "Будильник(1/0): ";
				addWatch(dq, text);
			}
			else
			{
				text = "Пульсометр(1/0): ";
				addWatch(sq, text);
			}
		}

	}
	else
	{                                                             // подготовленный вариант каталога из 5 штук
		wq.push_back(new WristWatch("Rolex", 8500.0f, 2, true));
		wq.push_back(new WristWatch("Casio", 120.0f, 15, true));
		dq.push_back(new DeskWatch("Hermle", 1450.0f, 5, true));
		sq.push_back(new SmartWatch("Apple", 499.0f, 1, true));
		sq.push_back(new SmartWatch("Xiaomi", 150.0f, 14, false));
	}
}
