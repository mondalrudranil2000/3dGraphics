#include "list.h"
using namespace std;
list::list():data(nullptr),length(0){}
	list::~list(){if(data)delete[] data;}
	list::list(initializer_list<F> arr){
		data = new F[arr.size()];
		int i=0;
		for(F val : arr){
			data[i]=val;i++;}
		length=i;
	}
	list::list(F *arr,int size){
		data = new F[size];
		for(int i=0;i<size;i++){
			data[i]=arr[i];
		}
	length = size;
	}
	// copy constructor
	list::list(const list<F>& other) {
	    length = other.length;
	    data = new F[length];
	    for(int i = 0; i < length; i++) {
	        data[i] = other.data[i];
	    }
	}
	void list::operator =(const list<F>& other){
		if(*this == other)return;
		delete[] data;
		data = new F[other.len()];
		for(int i=0;i<other.len();i++){
			data[i] = other[i];
		}
		length = other.len();
	}
	void list::operator =(initializer_list<F> arr){
		if(data) delete[] data;
		length = arr.size();
		data = new F[length];
		int i=0;
		for(F val : arr){
			data[i] = val;
			i++;
		}
	}
	F& list::operator [](int index){
		return data[index];
	}
	const F& list::operator [](int index) const{
		return data[index];
	}
	bool list::operator==(const list<F>& arr){
		if (length!=arr.len()) return false;
		for(int i=0;i<length;i++){
			if (data[i]!=arr[i])return false;}
		return true;
	}
	F* list::begin(){return data;}
	const F* list::begin() const {return data;}
	F* list::end(){return data+length;}
	const list::F* end() const {return data+length;}
	void list::push_back(F value){
		F *newdata = new F[length+1];
		if(data!=nullptr){
			for(int i=0;i<length;i++){
				newdata[i]=data[i];
			}
			delete[] data;
		}
		newdata[length]=value;
		data = newdata;
		length++;
	}
	void list::append(F value){
		push_back(value);
	}
	void list::pop(int index){
		for(int i=index;i<length-1;i++){
			data[i]=data[i+1];
		}
		length -=1;
	}
	void list::clear(){
		if(data) delete[] data;
		data = nullptr;
		length = 0;
	}
	int list::len() const{return length;}
	int list::size() const{return length;}
