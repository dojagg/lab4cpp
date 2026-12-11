#pragma once
#include "Menu.h"

template <class T> void showCatalog(Queue<T*>& catalog)                 // вывод каталога 
{
	int size = catalog.getCount();
	std::cout << "\nТЕКУЩИЙ КАТАЛОГ:\n" << std::endl;
	if (size == 0)
	{
		std::cout << "Нет элементов!!!";
		return;
	}

	bool printHeader = true;
	item<T*>* cur = catalog.getBegin();

	int id = 0;
	while (cur != nullptr)
	{
		if (printHeader)
		{
			printHeader = false;
			cur->data->printHeader();
			std::cout << std::endl;
		}
		std::cout << std::setw(7) << id;
		std::cout << *(cur->data);
		std::cout << std::endl;

		id++;
		cur = cur->next;                                                // переход к следующему узлу очереди
	}
	std::cout << std::endl;
}

template <class T> void addWatch(Queue<T*>& catalog, const char* text)  // добавление новых часов в очередь
{
	std::cout << "\n ДОБАВЛЕНИЕ НОВЫХ ЧАСОВ" << std::endl;

	T* newWatch = new T();
	std::cout << "Введите через пробел: Бренд Цену " << text;
	std::cin >> *newWatch;

	catalog.push_back(newWatch);                                        // вставка в конец очереди
	std::cout << "Часы успешно добавлены!" << std::endl;
}

template <class T> void editWatchPrice(Queue<T*>& catalog)              // изменение цены часов по порядковому номеру
{
	int id;
	float newPrice;
	std::cout << "Введите id часов: ";
	std::cin >> id;

	if (id >= 0 && id < catalog.getCount())
	{
		item<T*>* cur = catalog.getBegin();
		for (int i = 0; i < id; i++)
			cur = cur->next;

		std::cout << "Введите новую цену для " << cur->data->getBrand() << " (руб.): ";
		std::cin >> newPrice;

		cur->data->setPrice(newPrice);
		std::cout << "Цена успешно обновлена! Новая цена: " << cur->data->getPrice() << " руб." << std::endl;
	}
	else
	{
		std::cout << "Ошибка: неверный номер часов!" << std::endl;
	}
}

template <class T> void findWatch(Queue<T*>& catalog)                   // поиск часов по бренду
{
	if (catalog.getCount() != 0)
	{
		char searchBrand[100];
		std::cout << "Введите бренд часов - ";
		std::cin >> searchBrand;

		item<T*>* cur = catalog.getBegin();

		bool found = false;
		bool printHeader = true;
		int id = 0;
		while (cur != nullptr)
		{
			if (strcmp(cur->data->getBrand(), searchBrand) == 0)        // сравнение строк
			{
				if (printHeader)
				{
					std::cout << "\nТЕКУЩИЙ КАТАЛОГ:\n" << std::endl;
					cur->data->printHeader();
					std::cout << std::endl;
					printHeader = false;
				}

				std::cout << std::setw(7) << id;
				std::cout << *(cur->data) << std::endl;
				found = true;
			}
			id++;
			cur = cur->next;
		}
		if (!found)
			std::cout << "Часы не найдены!";
	}
	else
		std::cout << "Каталог пуст!";
}

template <class T> void deleteWatch(Queue<T*>& catalog)                 // удаление часов из очереди по id
{
	int id;
	std::cout << "Введите id часов, которые хотите удалить - ";
	std::cin >> id;

	if (id >= 0 && id < catalog.getCount())
	{
		item<T*>* cur = nullptr;
		cur = catalog.getBegin();
		for (int i = 0; i < id; i++)
			cur = cur->next;                                            // поиск узла с заданным id

		T* toDelete = cur->data;                                        // сохранение адреса объекта перед удалением узла
		catalog.remove(toDelete);                                       // удаление узла из очереди
		delete toDelete;

		std::cout << "Часы успешно удалены!";
	}
}

template <class T> void clearCatalog(Queue<T*>& catalog)
{
	item<T*>* cur = catalog.getBegin();
	while (cur != nullptr)
	{
		delete cur->data;                                               // удаление самих часов из памяти
		cur = cur->next;
	}
}

template <class T> void workWithQueue(Queue<T*>& q, const char* text)
{
	int choice;                                                         // выбор операции подменю
	std::cout << "1. Изменить цену" << std::endl;
	std::cout << "2. Добавить новые часы" << std::endl;
	std::cout << "3. Удалить часы" << std::endl;
	std::cout << "4. Найти часы по бренду" << std::endl;
	std::cout << "5. Продолжить без изменений" << std::endl;
	std::cout << "Действие: ";
	std::cin >> choice;

	if (choice == 1)
	{
		showCatalog(q);
		editWatchPrice(q);
		showCatalog(q);
	}
	else if (choice == 2)
	{
		showCatalog(q);
		addWatch(q, text);
		showCatalog(q);
	}
	else if (choice == 3)
	{
		showCatalog(q);
		deleteWatch(q);
		showCatalog(q);
	}
	else if (choice == 4)
	{
		showCatalog(q);
		findWatch(q);
	}
}

inline void fillCatalog(Queue<DeskWatch*>& dq, Queue<WristWatch*>& wq, Queue<SmartWatch*>& sq, int mode)   // начальное заполнение каталога 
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
				text = "Точность(сек/д) Водонепроницаемость(1/0): ";
				addWatch(wq, text);
			}
			else if (menuChoice == 2)
			{
				text = "Точность(сек/д) Будильник(1/0): ";
				addWatch(dq, text);
			}
			else
			{
				text = "Заряд(мес) Пульсометр(1/0): ";
				addWatch(sq, text);
			}
		}
	}
	else
	{                                                                   // подготовленный вариант каталога из 5 штук
		wq.push_back(new WristWatch("Rolex", 8500.0f, 2, true));
		wq.push_back(new WristWatch("Casio", 120.0f, 15, true));
		dq.push_back(new DeskWatch("Hermle", 1450.0f, 5, true));
		sq.push_back(new SmartWatch("Apple", 499.0f, 1, true));
		sq.push_back(new SmartWatch("Xiaomi", 150.0f, 14, false));
	}
}