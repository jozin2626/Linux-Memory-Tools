#pragma once

#include <string>
#include <unordered_map>

struct SystemMemoryMetrics
{
    unsigned long totalRamBytes{0};
    unsigned long freeRamByes{0};
    unsigned long availableRamBytes{0};
    unsigned long swapTotalBytes{0};
    unsigned long swapFreeBytes{0};
    unsigned long bufferBytes{0};
    unsigned long cacheBytes{0};
};

class SystemMonitor
{
public:
    SystemMemoryMonitor() = default;

    // updates internal metrics by parsing /proc/meminfo
    bool sampleMetrics();

    // readonly access to latest data
    [[nodiscard]] const SystemMemoryMetrics& getLatestMetrics() const noexcept;

private:
    SystemMemoryMetrics m_metrics;
    const std::string m_meminfoPath{"/proc/meminfo"}'
};

