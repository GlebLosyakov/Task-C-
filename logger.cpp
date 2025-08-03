#include "logger.h"
#include <iostream>

using namespace std;


Logger::Logger(const string& filename, LogLevel defaultLevel)
    : defaultLevel(defaultLevel) {
    logFile.open(filename, ios::app);
    if (!logFile.is_open()) {
        cerr << "Unable to open log file!" << endl;
        exit(1); 
    }
}


Logger::~Logger() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

void Logger::log(const string& message, LogLevel level) {
    lock_guard<mutex> lock(mtx); 
    if (level >= defaultLevel) {
        auto now = chrono::system_clock::now();
        time_t time = chrono::system_clock::to_time_t(now);
        char timeBuffer[26];
        #ifdef _WIN32
            ctime_s(timeBuffer, sizeof(timeBuffer), &time);
        #else
            strncpy(timeBuffer, ctime(&time), sizeof(timeBuffer));
        #endif
            timeBuffer[24] = '\0';
        logFile << "[" << timeBuffer << "]" << "[" << logLevelToString(level) << "] " << message << endl;
    }
}

string Logger::logLevelToString(LogLevel level) {
    switch (level) {
    case LogLevel::LOW: return "LOW";
    case LogLevel::MEDIUM: return "MEDIUM";
    case LogLevel::HIGH: return "HIGH";
    case LogLevel::EMPTY: return "";
    default: return "UNKNOWN";
    }
}