#include "LogAnalyzer.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

// Read and store log entries
void LogAnalyzer::readFile()
{
    ifstream fin("logfile.txt");

    if (!fin)
    {
        cout << "Unable to open logfile.txt\n";
        return;
    }

    string line;

    while (getline(fin, line))
    {
        string date, time, level, ip, message;

        stringstream ss(line);

        if (!(ss >> date >> time >> level >> ip))
        {
            cout << "Invalid log entry: " << line << endl;
            continue;
        }

        getline(ss, message);

        if (message.empty())
        {
            cout << "Invalid log entry: " << line << endl;
            continue;
        }

        // Remove leading space from message
        if (message[0] == ' ')
            message.erase(0, 1);

        LogEntry entry;

        entry.timestamp = date + " " + time;
        entry.logLevel = level;
        entry.ipAddress = ip;
        entry.message = message;

        logs.push_back(entry);

        levelCount[level]++;

        ipCount[ip]++;

        timeLogs.insert({entry.timestamp, entry});
    }

    fin.close();
}

// Display total logs
void LogAnalyzer::displayTotalLogs()
{
    cout << "\nTotal logs: " << logs.size() << endl;
}

// Display log level frequency
void LogAnalyzer::displayLevelFrequency()
{
    cout << "\nLog Level Frequency:\n";

    for (auto it : levelCount)
    {
        cout << it.first << ": " << it.second << endl;
    }
}

// Display top 3 IP addresses
void LogAnalyzer::displayTopIPs()
{
    vector<pair<string, int>> ipList;

    for (auto it : ipCount)
    {
        ipList.push_back(it);
    }

    // Sort by request count descending.
    // When counts are equal, sort IP addresses ascending.
    sort(ipList.begin(), ipList.end(),
         [](const pair<string, int>& a,
            const pair<string, int>& b)
         {
             if (a.second != b.second)
                 return a.second > b.second;

             return a.first < b.first;
         });

    cout << "\nTop 3 IP Addresses:\n";

    int limit = min(3, (int)ipList.size());

    for (int i = 0; i < limit; i++)
    {
        cout << ipList[i].first
             << " -> "
             << ipList[i].second
             << " requests\n";
    }
}

// Display error logs
void LogAnalyzer::displayErrorLogs()
{
    cout << "\nError Logs:\n";

    for (auto entry : logs)
    {
        if (entry.logLevel == "ERROR")
        {
            cout << entry.timestamp << " "
                 << entry.logLevel << " "
                 << entry.ipAddress << " "
                 << entry.message << endl;
        }
    }
}

// Search keyword in messages
void LogAnalyzer::searchKeyword(string keyword)
{
    cout << "\nSearch results for '"
         << keyword << "':\n";

    bool found = false;

    for (auto entry : logs)
    {
        if (entry.message.find(keyword) != string::npos)
        {
            cout << entry.timestamp << " "
                 << entry.logLevel << " "
                 << entry.ipAddress << " "
                 << entry.message << endl;

            found = true;
        }
    }

    if (!found)
        cout << "No matching logs found.\n";
}

// Count logs within a time window
void LogAnalyzer::countTimeWindow(string start, string end)
{
    int count = 0;

    auto it = timeLogs.lower_bound(start);

    while (it != timeLogs.end() && it->first <= end)
    {
        count++;
        ++it;
    }

    cout << "\nRequests within time window: "
         << count << endl;
}