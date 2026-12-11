#include <iostream>
#include <locale.h>
#include "Menu.cpp"

int main()
{
	setlocale(LC_ALL, "Russian");
	char restartChoice;                                                 

	do
	{
		Queue<WristWatch*> wq;                                          // создание очередей
		Queue<DeskWatch*> dq;
		Queue<SmartWatch*> sq;

		int fillMode;                                                   // выбор режима заполнения
		std::cout << "\nРЕЖИМ ЗАПОЛНЕНИЯ (1 - Вручную, 2 - Подготовленный вариант): ";
		std::cin >> fillMode;
		fillCatalog(dq,wq,sq, fillMode);                              // заполнение каталога

		int menuChoice;                                                 
		do
		{
			std::cout << "\n МЕНЮ ВЫБОРА" << std::endl;
			std::cout << "1. Наручные часы" << std::endl;
			std::cout << "2. Настольные часы" << std::endl;
			std::cout << "3. Умные часы" << std::endl;
			std::cout << "4. Выход" << std::endl;
			std::cout << "Выбор: ";
			std::cin >> menuChoice;
			std::cin.ignore();
			std:: cout << std::endl; 

			if (menuChoice >= 1 && menuChoice <= 3)
			{
				if (menuChoice == 1)
					workWithQueue(wq, "Точность(сек/д) Водонепроницаемость(1/0): ");

				else if (menuChoice == 2)
					workWithQueue(dq, "Точность(сек/д) Будильник(1/0): ");

				else if (menuChoice == 3)
					workWithQueue(sq, "Заряд(мес) Пульсометр(1/0): ");

			}
		} while (menuChoice != 4);

		clearCatalog(sq);
		clearCatalog(dq);
		clearCatalog(wq);

		std::cout << "\nПовторить запуск программы? (y/n): ";
		std::cin >> restartChoice;

	} while (restartChoice == 'y' || restartChoice == 'Y');

	return 0;

}