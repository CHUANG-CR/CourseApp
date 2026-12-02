#pragma once
#include <string>
using namespace std;

enum class Department {
	ComputerScience,
	ElectricalEngineering,
	ElectronicEngineering,
	InformationManagement,
	Last
};

enum class ClassName {
	_1A,
	_1B,
	_2A,
	_2B,
	_3A,
	_3B,
	_4A,
	_4B,
	Last
};

class Utility {
public:
	static string toString(Department department);
	static string toString(ClassName className);
	static void clearScreen();
	static void pauseScreen();

	static string trim(const string& text);
	static string readNonEmptyLine(const string& prompt);
	static bool readInt(const string& prompt, int& outValue);
	static bool readIntInRange(const string& prompt, int minVal, int maxVal, int& outValue);
	static bool readYesNo(const string& prompt);
	static bool selectDepartment(Department& outDepartment);
	static bool selectClassName(ClassName& outClassName);
};
