#include <iostream>
#include <iomanip>
#include <clocale>
#include <windows.h>
#include "constants.h"
#include "file_reader.h"
#include "algorithms.h"
#include "processing.h"

using namespace std;

void printTable(precipitation* array[], int count) {
	cout << "--------------------------------------------------------------\n";
	cout << "День\tМесяц\tКол-во\t\tХарактеристика\n";
	cout << "--------------------------------------------------------------\n";

	for (int i = 0; i < count; i++) {
		cout << array[i]->day << "\t"
			<< array[i]->month << "\t"
			<< fixed << setprecision(1) << array[i]->amount << "\t\t"
			<< array[i]->characteristic << "\n";
	}
	cout << "--------------------------------------------------------------\n";
}

int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	precipitation* data[MAX_FILE_ROWS_COUNT];

	for (int i = 0; i < MAX_FILE_ROWS_COUNT; i++) {
		data[i] = new precipitation();
	}

	int count = 0;
	try {
		read("data.txt", data, count);
	}
	catch (const char* error) {
		cerr << "Ошибка: " << error << endl;
		return 1;
	}

	cout << "Laboratory work #8. GIT\n";
	cout << "Variant #3. Precipitation\n";
	cout << "Author: Tatyana Vorobyova\n";
	cout << "Group: 26ПИнж1д\n";
	
	int filterChoice = 0;
	int sortChoice = 0;
	int cmpChoice = 0;

	cout << "\nВыберите фильтр (0 - без фильтра, 1 - только дождь, 2 - осадки < 1.5): ";
	cin >> filterChoice;

	cout << "Выберите метод сортировки (1 - Шейкерная, 2 - Быстрая): ";
	cin >> sortChoice;

	cout << "Выберите критерий сортировки (1 - по кол-ву осадков, 2 - по характеристике): ";
	cin >> cmpChoice;

	bool (*checkFuncs[])(precipitation*) = { checkRain, checkAmountLessThan1_5 };
	SortFunc sortFuncs[] = { shakerSort, quickSort };
	CompareFunc cmpFuncs[] = { compareByAmount, compareByCharMonthDay };

	precipitation** resultArray = data;
	int resultCount = count;

	if (filterChoice == 1 || filterChoice == 2) {
		resultArray = filterData(data, count, checkFuncs[filterChoice - 1], resultCount);
	}

	if (sortChoice >= 1 && sortChoice <= 2 && cmpChoice >= 1 && cmpChoice <= 2) {
		sortFuncs[sortChoice - 1](resultArray, resultCount, cmpFuncs[cmpChoice - 1]);
	}

	cout << "\nРезультат:\n";
	printTable(resultArray, resultCount);

	if (filterChoice == 1 || filterChoice == 2) {
		delete[] resultArray;
	}

	//kf,f95
	int monthToFind = 0;
	double totalForMonth = 0.0;

	cout << "\nВведите номер месяца для подсчета суммы осадков (1-12): ";
	cin >> monthToFind;

	calculateMonthPrecipitation(resultArray, resultCount, monthToFind, totalForMonth);
	cout << "Общее количество осадков за месяц " << monthToFind << ": "
		<< fixed << setprecision(1) << totalForMonth << endl;

	for (int i = 0; i < MAX_FILE_ROWS_COUNT; i++) {
		delete data[i];
	}

	return 0;
}