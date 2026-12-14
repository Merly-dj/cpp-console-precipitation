#include <iostream>
#include <iomanip>
#include <clocale>
#include <windows.h>
#include "constants.h"
#include "file_reader.h"

using namespace std;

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
	
	cout << "------------------------------------------------------\n";
	cout << "День\tМесяц\tКол-во\t\tХарактеристика\n";
	cout << "------------------------------------------------------\n";

	for (int i = 0; i < count; i++) {
		cout << data[i]->day << "\t"
			<< data[i]->month << "\t"
			<< fixed << setprecision(1) << data[i]->amount << "\t\t"
			<< data[i]->characteristic << "\n";
	}
	cout << "------------------------------------------------------\n";

	for (int i = 0; i < MAX_FILE_ROWS_COUNT; i++) {
		delete data[i];
	}
	return 0;
}