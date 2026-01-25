#include "Log.h"


static const char* LevelToString(LogLevel level) 
{
    switch (level) 
    {
        case LogLevel::Info:  return CLR_INFO "INFO" CLR_RESET;
        case LogLevel::Warn:  return CLR_WARN "WARN" CLR_RESET;
        case LogLevel::Error: return CLR_ERROR "ERROR" CLR_RESET;
    }
    return "UNKNOWN";
}


void LogMessage(LogLevel level, const char* msg, ...)
{
    time_t rawtime;
    tm timeinfo{};
    char timebuf[26];

    time(&rawtime);

    if (localtime_s(&timeinfo, &rawtime) != 0) {
        fprintf(stderr, "[LOGGER WARNING] localtime_s failed\n");
        exit(EXIT_FAILURE);
    }

    if (asctime_s(timebuf, sizeof(timebuf), &timeinfo) != 0) {
        fprintf(stderr, "[LOGGER WARNING] asctime_s failed\n");
        exit(EXIT_FAILURE);
    }

    timebuf[strcspn(timebuf, "\n")] = '\0';

    printf("[%s] [%s] ", timebuf, LevelToString(level));

    va_list args;
    va_start(args, msg);
    vprintf(msg, args);
    va_end(args);

    printf("\n");
}