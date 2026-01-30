#pragma once

enum  Loglevel
{
	INFO, ERROR, WARING
};

class Logger
{
public:
	static void log(Loglevel level, const char* message);
};

