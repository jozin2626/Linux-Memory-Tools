#pragma once

#include "SystemMemoryMonitor.h"
#include "ProcessMemoryMonitor.h"
#include <string>
#include <vector>

enum class BottleneckSeverity
{
    None,
    Warning,
    Critical
};

struct BottleneckReport
{
    BottleneckSeverity severity{BottleneckSeverity::None};
    std::vector<std::string> RootCauses;
    std::vector<p_id> offenderPids;
};

class BottleneckAnalyzer
{
public:
    BottleneckAnalyzer() = default;

    // evaluates current sytem data against thresholds (high major page faults, high swap, etc.)
    BottleneckReport analyze(
            const SystemMemoryMetrics& sysMetrics,
            const std::vector<ProcessMemoryMetrics>& procMetrics
            );

private:
    const double m_swapThresholdPercentage{0.8};    // 80% swap triggers warning
    const double m_availableMemThresholdPercentage{0.05}; // less than 5% ram usage is critical
};

