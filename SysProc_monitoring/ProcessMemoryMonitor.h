#pragma once

#include <string>
#include <unordered_map>
#include <sys/types.h>

struct ProcessMemoryMetrics
{
    pid_t pid{0};
    std::string processName;
    unsigned long vSizeBytes{0};    // virtual memory size
    unsigned long rssInBytes{0};    // resident set size (actual ram used)
    long long minorPageFaults{0};
    long long majorPageFaults{0};   // crucial to analysis (disk i/o)
};

class ProcessMemoryMonitor
{
public:
    ProcessMemoryMonitor() = default;

    // scans /proc to populate metrics of running processes
    bool sampleTopProcesses(size_t limit = 10);

    [[nodiscard]] const std::vector<ProcessMemoryMetrics>& getTopProcesses() const noexcept;

private:
    std::vector<ProcessMemoryMetrics>& m_topProcesses;
};

