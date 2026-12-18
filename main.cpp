#include "LogAnalyzer.h"

#include <iostream>
#include <string>

using namespace std;

int main()
{
    LogAnalyzer analyzer;

    // Read log file
    analyzer.readFile();

    // Display total number of logs
    analyzer.displayTotalLogs();

    // Display log level statistics
    analyzer.displayLevelFrequency();

    // Display top 3 IP addresses
    analyzer.displayTopIPs();

    // Display ERROR logs
    analyzer.displayErrorLogs();

    // Keyword search
    string keyword;

    cout << "\nEnter keyword to search: ";
    getline(cin, keyword);

    analyzer.searchKeyword(keyword);

    // Time window analysis
    string start, end;

    cout << "\nEnter start timestamp "
         << "(YYYY-MM-DD HH:MM:SS):\n";
    getline(cin, start);

    cout << "\nEnter end timestamp "
         << "(YYYY-MM-DD HH:MM:SS):\n";
    getline(cin, end);

    analyzer.countTimeWindow(start, end);

    return 0;
}