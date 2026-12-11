#pragma once
#include <iostream>

template <class T>
struct item
{
	T data;                                                             // данные узла
	item<T>* prev;                                                      // указатель на предыдущий узел
	item<T>* next;                                                      // указатель на следующий узел

	item(T val)                                                         // конструктор узла
	{
		data = val;
		prev = nullptr;
		next = nullptr;
	}
};

template <class T>
struct Queue
{
private:
	item<T>* begin;                                                     // указатель на начало очереди
	item<T>* end;                                                       // указатель на конец очереди
	int count;                                                          // количество элементов в очереди

public:
	Queue();
	~Queue();

	void push_back(T node);
	void push_front(T node);

	bool remove(T node);

	item<T>* find(T node) const;

	void pop_back();
	void pop_front();

	void show() const;

	int getCount() const;
	item<T>* getBegin() const;

};

