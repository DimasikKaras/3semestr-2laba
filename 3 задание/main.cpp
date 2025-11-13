	#include<iostream>
	#include<string>
	#include"set.h"
	#include"hashTable.h"


	using namespace std;

	int main (){
		auto setGen1 = createSet();
		auto setGen2 = createSet();
		string gen1, ab , gen2;
		cout << "Введите первый геном: ";
		cin >> gen1;
		cout << "Введите второй геном: ";
		cin >> gen2;
		cout << "Геном 1: " << gen1 << "; Геном 2: " << gen2 << endl;

		for (int i = 0; i < gen1.size()-1; i++){
			ab = string() + gen1[i] + gen1[i+1];
			setAdd(setGen1, ab);
		}
		for (int i = 0; i < gen2.size()-1; i++){
			ab = string() + gen2[i] + gen2[i+1];
			setAdd(setGen2, ab);
		}

		cout << "Множество пар оснований первого генома: ";
		prinSet(setGen1);
		cout << "Множество пар оснований второго генома: ";
		prinSet(setGen2);

		auto allGen1 = setGetAllElements(setGen1);
		auto allGen2 = setGetAllElements(setGen2);
		
		int size1 = allGen1.size();
		int size2 = allGen2.size();
		
		size_t count = 0; 
		if (size1 > size2) {
			for (const auto& gen : allGen2){
				auto ab = setAt(setGen1, gen);
				if (get<0>(ab)) count++;
			}
		} else {
			for (const auto& gen : allGen1){
				auto ab = setAt(setGen2, gen);
				if(get<0>(ab)) count++;
			}
		}
		cout << "Количетво совпадений в геноме: " << count << endl;
		return 0;
	}
