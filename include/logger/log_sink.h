#pragma once

#include <atomic>
#include <source_location>
#include <string_view>

enum class LogLevel
{
    Trace = 0,
    Debug = 1,
    Info = 2,
    Warn = 3,
    Error = 4
};

// Pure virtual
class LogSink
{
private:
    std::atomic<LogLevel> threshold;
    virtual void writeImpl(
        LogLevel level,
        std::string_view message,
        const std::source_location location 
    ) = 0;

public:
    virtual ~LogSink() = default;
    LogSink() = delete;
    LogSink(LogLevel threshold) : threshold(threshold) {}
    void write(
        LogLevel level,
        std::string_view message,
        const std::source_location location 
    )
    {
        if (level < threshold)
        {
            return;
        }
        writeImpl(level, message, location);
    }
};

