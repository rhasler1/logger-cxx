#pragma once

#include "log_sink.h"
#include <string>
#include <format>
#include <iostream>
#include <source_location>

class ConsoleSink : public LogSink
{
public:
    ConsoleSink() = delete;
    ConsoleSink(LogLevel threshold) : LogSink(threshold) {}

private:
    void writeImpl(
        LogLevel level,
        std::string_view message,
        const std::source_location location
    ) override
    {
        std::string logLevelAsString;
        std::string ansiPrefix;
        std::string ansiSuffix;
        switch (level)
        {
            case LogLevel::Trace:
                logLevelAsString = "Trace";
                ansiPrefix = "\033[1;35m";
                ansiSuffix = "\033[0m";
                break;
            case LogLevel::Debug:
                logLevelAsString = "Debug";
                ansiPrefix = "\033[1;36m";
                ansiSuffix = "\033[0m";
                break;
            case LogLevel::Info:
                logLevelAsString = "Info";
                ansiPrefix = "\033[1;32m";
                ansiSuffix = "\033[0m";
                break;
            case LogLevel::Warn:
                logLevelAsString = "Warn";
                ansiPrefix = "\033[1;33m";
                ansiSuffix = "\033[0m";
                break;
            case LogLevel::Error:
                logLevelAsString = "Error";
                ansiPrefix = "\033[1;31m";
                ansiSuffix = "\033[0m";
                break;
        }

        std::string logOut = std::format(
            "{}[{}] {}:{} ({}): {}{}",
            ansiPrefix,
            logLevelAsString,
            location.file_name(),
            location.line(),
            location.function_name(),
            message,
            ansiSuffix
        );
        std::cout << logOut << std::endl;
    }
};

