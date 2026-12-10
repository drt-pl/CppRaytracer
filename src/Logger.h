#pragma once


#include <format>
#include <string>


class Logger
{
public:
	static void log_message(const std::string& message);
};


#define LOG_INFO(message_format, ...)														\
	do {																					\
		const std::string log_message_text = std::format(message_format, ##__VA_ARGS__);	\
		Logger::log_message(log_message_text);												\
	}																						\
	while (0)


#define LOG_WARNING(message_format, ...)													\
	do {																					\
		const std::string log_message_text = std::format(message_format, ##__VA_ARGS__);	\
		Logger::log_message("[WARNING] " + log_message_text);								\
	}																						\
	while (0)


#define LOG_ERROR(message_format, ...)														\
	do {																					\
		const std::string log_message_text = std::format(message_format, ##__VA_ARGS__);	\
		Logger::log_message("[ERROR] " + log_message_text);									\
	}																						\
	while (0)

