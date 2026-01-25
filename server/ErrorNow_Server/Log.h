#pragma once

#include <cstdio>
#include <ctime>
#include <cstdarg>
#include <cstring>
#include <cstdlib>

#define CLR_RESET  "\x1b[0m"
#define CLR_INFO   "\x1b[32m" // Green
#define CLR_WARN   "\x1b[33m" // Yellow
#define CLR_ERROR  "\x1b[31m" // Red


enum class LogLevel
{
	Info,
	Warn,
	Error
};

void LogMessage(LogLevel level, const char* msg, ...);

#define LOG_INFO(...)  LogMessage(LogLevel::Info,  __VA_ARGS__)
#define LOG_WARN(...)  LogMessage(LogLevel::Warn,  __VA_ARGS__)
#define LOG_ERROR(...) LogMessage(LogLevel::Error, __VA_ARGS__)