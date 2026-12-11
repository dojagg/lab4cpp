#pragma once
#include "Watch.h"
#include "Queue.cpp"
#include "DeskWatch.h"
#include "SmartWatch.h"
#include "WristWatch.h"
#include <iomanip>
#include <cstring>

template <class T> void showCatalog(Queue<T*>& catalog);                // вывод каталога
template <class T> void addWatch(Queue<T*>& catalog, const char* text); // добавление новых часов
template <class T> void editWatchPrice(Queue<T*>& catalog);             // изменение цены часов
template <class T> void findWatch(Queue<T*>& catalog);                  // поиск часов по бренду
template <class T> void deleteWatch(Queue<T*>& catalog);                // удаление часов по id
template <class T> void clearCatalog(Queue<T*>& catalog);               // очистка памяти каталога
template <class T> void workWithQueue(Queue<T*>& q, const char* text);  // подменю работы с очередью

inline void fillCatalog(Queue<DeskWatch*>& dq, Queue<WristWatch*>& wq, Queue<SmartWatch*>& sq, int mode); // заполнение каталога