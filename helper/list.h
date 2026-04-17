#ifndef LIST_H
#define LIST_H
#include <stdio.h>
#include <unordered_map>
#include <initializer_list>
template <typename F>
class list{
	private:
	F *data;
	int length;
	public:
		list();
		~list();
		list(initializer_list<F> arr);
		list(F *arr,int size);
		list(const list<F>& other);
		void operator =(const list<F>& other);
		void operator =(initializer_list<F> arr);
		F& operator [](int index);
		const F& operator [](int index) const;
		bool operator==(const list<F>& arr);
		F* begin();
		F* end();
		const F* begin() const;
		const F* end() const;
		void push_back(F value);
		void append(F value);
		void pop(int index);
		void clear();
		int len() const;
		int size() const;
};
#endif