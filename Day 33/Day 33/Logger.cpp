#include "Logger.h"
#include<iostream>
using namespace std;

void Logger::log(Loglevel level, const char* message)
{
	const char* prefix = "";
	const char* colorCode = "";

	switch (level)
	{
	case INFO:
		prefix = "[INFO] ";
		colorCode = "\033[32m";
		break;
	case ERROR:
		prefix = "[ERROR] ";
		colorCode = "\033[31m";
		break;
	case WARING:
		prefix = "[WARNING] ";
		colorCode = "\033[33m";
		break;
	default:
		prefix = "[UNKNOWN] ";
		colorCode = "\033[37m";
		break;
	}

	cout << colorCode << prefix << message << "\033[0m" << endl;
}