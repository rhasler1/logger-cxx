#pragma once

#include "log_sink.h"
#include <memory>
#include <source_location>
#include <string_view>
#include <vector>
#include <mutex>


class Logger
{
private:
    std::vector<std::unique_ptr<LogSink>> sinks;
    std::mutex mutex;
    Logger() = default;
    ~Logger() = default;

public:
    static Logger& global()
    {
        // Initialization of function local static variables is guaranteed to be thread safe.
        static Logger logger;
        return logger;
    }

    void addSink(std::unique_ptr<LogSink> sink)
    {
        std::lock_guard lock(mutex);
        sinks.push_back(std::move(sink));
    }

    void log(
        LogLevel level,
        std::string_view message,
        const std::source_location location = std::source_location::current()
    )
    {
        std::lock_guard lock(mutex);
        for (const auto& sink : sinks)
        {
            sink->write(level, message, location);
        }
    }
};

#define TRACE(message) \
    Logger::global().log(LogLevel::Trace, message)

#define DEBUG(message) \
    Logger::global().log(LogLevel::Debug, message)

#define INFO(message) \
    Logger::global().log(LogLevel::Info, message)

#define WARN(message) \
    Logger::global().log(LogLevel::Warn, message)

#define ERROR(message) \
    Logger::global().log(LogLevel::Error, message)

