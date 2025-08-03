#ifndef LOGGER_H
#define LOGGER_H

#ifdef _WIN32
#define LOGGER_API __declspec(dllexport)
#else
#define LOGGER_API __attribute__((visibility("default")))
#endif

#include <fstream>
#include <string>
#include <mutex>
#include <chrono>
#include <ctime>
#include <cstring>

using namespace std;


enum class LogLevel {
    LOW,
    MEDIUM,
    HIGH,
    EMPTY
};


class LOGGER_API Logger { 

public:
    Logger(const string& filename, LogLevel defaultLevel = LogLevel::LOW);

    ~Logger();

    void log(const string& message, LogLevel level = LogLevel::LOW);

private:
    string logLevelToString(LogLevel level);
    ofstream logFile;
    LogLevel defaultLevel;
    mutex mtx;
};

#endif