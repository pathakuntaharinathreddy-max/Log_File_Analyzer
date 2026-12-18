#ifndef LOGANALYZER_H
#define LOGANALYZER_H

#include "LogEntry.h"
#include <vector>
#include <map>
#include <unordered_map>
#include <string>

using namespace std;

class LogAnalyzer
{
    vector<LogEntry> logs;

    map<string, int> levelCount;

    unordered_map<string, int> ipCount;

    multimap<string, LogEntry> timeLogs;

public:
    void readFile();
    void displayTotalLogs();
    void displayLevelFrequency();
    void displayTopIPs();
    void displayErrorLogs();
    void searchKeyword(string keyword);
    void countTimeWindow(string start, string end);
};

#endif