#include "Utility.h"
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

string Utility::toString(Department department)
{
	switch (department) {
	case Department::ComputerScience:
		return "資訊工程";
	case Department::ElectricalEngineering:
		return "電機工程";
	case Department::ElectronicEngineering:
		return "電子工程";
	case Department::InformationManagement:
		return "資訊管理";
	default:
		return "Unknown Department";
	}
}

string Utility::toString(ClassName className)
{
	switch (className) {
	case ClassName::_1A:
		return "一甲";
	case ClassName::_1B:
		return "一乙";
	case ClassName::_2A:
		return "二甲";
	case ClassName::_2B:
		return "二乙";
	case ClassName::_3A:
		return "三甲";
	case ClassName::_3B:
		return "三乙";
	case ClassName::_4A:
		return "四甲";
	case ClassName::_4B:
		return "四乙";
	default:
		return "未知";
	}
}

void Utility::clearScreen()
{
#ifdef _WIN32
	system("cls");
#else
	cout << "\033[2J\033[1;1H" << flush;
#endif
}

void Utility::pauseScreen()
{
#ifdef _WIN32
	system("pause");
#else
	cout << "請按 Enter 鍵繼續...";
	string dummy;
	getline(cin, dummy);
#endif
}

string Utility::trim(const string& text)
{
	size_t start = 0;
	while (start < text.size() && isspace(static_cast<unsigned char>(text[start]))) {
		++start;
	}
	size_t end = text.size();
	while (end > start && isspace(static_cast<unsigned char>(text[end - 1]))) {
		--end;
	}
	return text.substr(start, end - start);
}

string Utility::readNonEmptyLine(const string& prompt)
{
	string line;
	while (true) {
		cout << prompt;
		if (!getline(cin, line)) {
			return "";
		}
		line = trim(line);
		if (!line.empty()) {
			return line;
		}
		cout << "輸入不可為空白，請重新輸入。" << endl;
	}
}

bool Utility::readInt(const string& prompt, int& outValue)
{
	string line;
	while (true) {
		cout << prompt;
		if (!getline(cin, line)) {
			return false;
		}
		line = trim(line);
		istringstream iss(line);
		int value = 0;
		char extra = '\0';
		if ((iss >> value) && !(iss >> extra)) {
			outValue = value;
			return true;
		}
		cout << "無效輸入，請輸入有效的整數。" << endl;
	}
}

bool Utility::readIntInRange(const string& prompt, int minVal, int maxVal, int& outValue)
{
	while (true) {
		int value = 0;
		if (!readInt(prompt, value)) {
			return false;
		}
		if (value >= minVal && value <= maxVal) {
			outValue = value;
			return true;
		}
		cout << "輸入超出範圍，請輸入 " << minVal << " 到 " << maxVal << " 之間的數字。" << endl;
	}
}

bool Utility::readYesNo(const string& prompt)
{
	while (true) {
		string input = readNonEmptyLine(prompt);
		if (input.empty()) {
			return false;
		}
		char c = static_cast<char>(tolower(static_cast<unsigned char>(input[0])));
		if (input.size() == 1 && (c == 'y' || c == 'n')) {
			return c == 'y';
		}
		cout << "請輸入 y 或 n。" << endl;
	}
}

bool Utility::selectDepartment(Department& outDepartment)
{
	int maxIndex = static_cast<int>(Department::Last) - 1;
	cout << "科系: " << endl;
	for (int i = 0; i <= maxIndex; i++) {
		cout << i << ". " << toString(static_cast<Department>(i)) << endl;
	}
	int choice = 0;
	if (!readIntInRange("請選擇科系: ", 0, maxIndex, choice)) {
		return false;
	}
	outDepartment = static_cast<Department>(choice);
	return true;
}

bool Utility::selectClassName(ClassName& outClassName)
{
	int maxIndex = static_cast<int>(ClassName::Last) - 1;
	cout << "班級: " << endl;
	for (int i = 0; i <= maxIndex; i++) {
		cout << i << ". " << toString(static_cast<ClassName>(i)) << endl;
	}
	int choice = 0;
	if (!readIntInRange("請選擇班級: ", 0, maxIndex, choice)) {
		return false;
	}
	outClassName = static_cast<ClassName>(choice);
	return true;
}
