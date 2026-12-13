#include "file_reader.h"
#include <fstream>
#include <iostream>

using namespace std;

void read(const char* file_name, precipitation* array[], int& size){
	ifstream file(file_name);

	if (file.is_open()) {
		size = 0;

		while ((file >> array[size]->day >> array[size]->month >> array[size]->amount) && size < MAX_FILE_ROWS_COUNT) {
			file.ignore();
			file.getline(array[size]->characteristic, MAX_STRING_SIZE);
			size++;
		}
		file.close();
	}
	else {
		throw "Ошибка открытия файла";
	}
}
