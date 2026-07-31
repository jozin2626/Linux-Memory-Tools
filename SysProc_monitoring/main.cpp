#include "SystemMemoryMonitor.h"
#include "ProcessMemoryMonitor.h"
#include "BottleneckAnalyzer.h"
#include "ReportGenerator.h"

#include <iostream>
#include <thread>
#include <chrono>

using std::cout;
using std::endl;
using std::cerr;

int main()
{
    // initiate declared classes
    SystemMemoryMonitor sysMonitor;
    ProcessMemoryMonitor procMonitor;
    BottleneckAnalyzer analyzer;
    ReportGenerator reporter;

    cout << "Running memory bottleneck tool...\n" << endl;
    cout << "exit with ctrl + c.\n" << endl;

    while (true)
    {
        // clear terminal
        cout << "\x1B[2J\x1B[H";

        // gather real time data
        bool sysSuccess = sysMonitor.sampleMetrics();
        bool procSuccess = procMonitor.sampleTopProcesses(5); // get top memory usages

        if (!sysSuccess || !procSuccess)
        {
            cerr << "Error: Failed to obtain memory metrics from /proc/meminfo" << endl;
            return 1;
        }

        // pass data to analyzer
        BottleneckReport report = analyzer.analyze(
             sysMonitor.getLatestMetrics(),
             procMonitor.getRopProcesses()
        );

        // send to report generator
        reporter.renderToConsole(
                sysMonitoir.getLatestMetrics(),
                procMonitor.getTopProcesses()
        );

        // wait two seconds between samples
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }

    return 0;
}
