#pragma once

#include "log_sink.h"
#include <chrono>
#include <fstream>

class FileSink : public LogSink
{
private:
    std::ofstream file;
    void writeImpl(
        LogLevel level,
        std::string_view message,
        const std::source_location location
    ) override
    {
        std::string logLevel;
        switch (level)
        {
            case LogLevel::Trace:
                logLevel = "Trace";
                break;
            case LogLevel::Debug:
                logLevel = "Debug";
                break;
            case LogLevel::Info:
                logLevel = "Info";
                break;
            case LogLevel::Warn:
                logLevel = "Warn";
                break;
            case LogLevel::Error:
                logLevel = "Error";
                break;
        }
        std::string utc = std::format(
            "{:%Y-%m-%d %H:%M:%S}",
            std::chrono::system_clock::now()
        );
        std::string logOut = std::format(
            "{} [{}] {}:{} ({}): {}",
            utc,
            logLevel,
            location.file_name(),
            location.line(),
            location.function_name(),
            message
        );
        if (file)
        {
            file << logOut << '\n';
            file.flush();
        }
    }

public:
    FileSink() = delete;
    ~FileSink()
    {
        file.flush();
        file.close();
    }
    FileSink(const std::string& filename, LogLevel threshold)
        : LogSink(threshold), file(filename, std::ios::app) {}
};

