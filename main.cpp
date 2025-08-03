#include <iostream>
#include <thread>
#include <atomic>
#include <string>
#include <sstream>
#include "logger.h"
#include <vector>

using namespace std;

atomic<bool> running(true);


void logMessage(Logger& logger, const string& message, LogLevel level) {
    logger.log(message, level);
}

int main() {
    string filename;
    string levelStr;
    string message;

repete_filename:
    cout << "Enter log file name (example: app_log.txt): ";
    getline(cin, filename);
    string lastFour = filename.length() >= 4 ? filename.substr(filename.length() - 4, 4) : filename;
    if (lastFour != ".txt") {
        std::cout << "Incorrect filename, need .txt format!\n";
        goto repete_filename;
    }

again:
    cout << "Enter default log level (LOW, MEDIUM, HIGH): ";
    getline(cin, levelStr);


    LogLevel defaultLevel = LogLevel::LOW;
    if (levelStr == "MEDIUM") {
        defaultLevel = LogLevel::MEDIUM;
    }
    else if (levelStr == "HIGH") {
        defaultLevel = LogLevel::HIGH;
    }
    else if (levelStr != "LOW") {
        cout << "Incorrect text, try again!\n";
        goto again;
    }

    Logger logger(filename, defaultLevel);

    while (running) {
        cout << "Enter message (or type 'QUIT/quit/q' to exit): ";
        getline(cin, message);

        if (message == "QUIT" || message == "quit" || message == "q") {
            running = false;
        }
        else {
        again_2:
            cout << "Enter log level for the message (LOW, MEDIUM, HIGH): ";
            getline(cin, levelStr);
            vector<thread> threads;

            LogLevel level = defaultLevel;
            if (levelStr == "MEDIUM") {
                //level = LogLevel::MEDIUM;
                threads.emplace_back([&logger, message]() {logger.log(message, LogLevel::MEDIUM); });
            }
            else if (levelStr == "HIGH") {
                //level = LogLevel::HIGH;
                threads.emplace_back([&logger, message]() {logger.log(message, LogLevel::HIGH); });
            }
            else if (levelStr == "") {
                //level = LogLevel::EMPTY;
                threads.emplace_back([&logger, message]() {logger.log(message, LogLevel::EMPTY); });
            }
            else if (levelStr != "LOW") {
                cout << "Incorrect text, try again!\n";
                goto again_2;
            }
            else { threads.emplace_back([&logger, message]() {logger.log(message, LogLevel::LOW); }); }

            for (auto& t : threads) {
                if (t.joinable()) t.join();
            }
        }
    }

    cout << "Program terminated." << endl;
    return 0;
}