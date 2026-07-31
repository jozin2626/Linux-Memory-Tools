#pragma once

#include "SystemMemoryMonitor.h"
#include "ProcessMemoryMonitor.h"
#include "BottleneckAnalyzer.h"

class ReportGenerator
{
public:
    ReportGenerator() = default;

    // outputs terminal visualization
    void renderToConsole(
            const SystemMemoryMetrics& sysMetrics,
            const std::vector<ProcessMemoryMetrics>& procMetrics,
            const BottleneckReport& report) const;
};

