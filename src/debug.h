#pragma once

#include <Arduino.h>

#if defined(ARDUINO_FAKE) || defined(UNIT_TEST)
#include <sstream>
#include <string>

namespace debuglog
{
    void init_log_file(const std::string &path);
    void write(const std::string &msg, bool newline);
}

template <typename T>
inline void debuglog_print_value(const T &value, bool newline)
{
    std::ostringstream oss;
    oss << value;
    debuglog::write(oss.str(), newline);
}
#else
// Hardware builds: include SerialRTT only
#include "SerialRTT.h"
#endif

// To enable testing or debugging uncomment the appropriate line.
#define _DEBUG_
// #define _TEST_

// Logging Levels
// Usage: Define LOG_LEVEL in your project's define.h or build flags BEFORE including this header.
// Example in define.h:
//   #define LOG_LEVEL 4  // Enable DEBUG level logging
//   #include "debug.h"
//
// Levels: 1=ERROR, 2=WARN, 3=INFO, 4=DEBUG
// Default: LOG_INFO (3) if not defined

#define LOG_ERROR 1
#define LOG_WARN 2
#define LOG_INFO 3
#define LOG_DEBUG 4

#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_INFO
#endif

// Define SERIAL_PORT based on build context
#ifndef SERIAL_PORT
#if defined(ARDUINO_FAKE) || defined(UNIT_TEST)
// Native/unit tests: use debuglog (no serial output)
#define SERIAL_PORT native_log_sink_not_used
#else
// Hardware: use SerialRTT
#define SERIAL_PORT SerialRTT
#endif
#endif /*SERIAL_PORT*/

#ifdef _FLUSH_LOGS_
#define SERIAL_FLUSH() SERIAL_PORT.flush()
#else
#define SERIAL_FLUSH() // No flush by default
#endif

#ifdef _TEST_
#define LOG_PRINT(level, a) \
    if (level <= LOG_LEVEL) \
        SERIAL_PORT.print(a);
#define LOG_PRINTLN(level, a) \
    if (level <= LOG_LEVEL)   \
        SERIAL_PORT.println(a);
#else
#ifdef _DEBUG_
#if defined(ARDUINO_FAKE) || defined(UNIT_TEST)
#define LOG_PRINT(level, a)                 \
    do                                      \
    {                                       \
        if (level <= LOG_LEVEL)             \
            debuglog_print_value(a, false); \
    } while (0)
#define LOG_PRINTLN(level, a)              \
    do                                     \
    {                                      \
        if (level <= LOG_LEVEL)            \
            debuglog_print_value(a, true); \
    } while (0)
#else
#define LOG_PRINT(level, a) \
    if (level <= LOG_LEVEL) \
        SERIAL_PORT.print(a);
#define LOG_PRINTLN(level, a) \
    if (level <= LOG_LEVEL)   \
        SERIAL_PORT.println(a);
#endif
#else /*_DEBUG_*/
#define LOG_PRINT(level, a)
#define LOG_PRINTLN(level, a)
#endif

#endif /*_TEST_*/

// Convenience logging macros
#define _PPE(a) LOG_PRINT(LOG_ERROR, a)   // Error
#define _PPW(a) LOG_PRINT(LOG_WARN, a)    // Warning
#define _PP(a) LOG_PRINT(LOG_INFO, a)     // Info
#define _PPD(a) LOG_PRINT(LOG_DEBUG, a)   // Debug
#define _PLE(a) LOG_PRINTLN(LOG_ERROR, a) // Error
#define _PLW(a) LOG_PRINTLN(LOG_WARN, a)  // Warning
#define _PL(a) LOG_PRINTLN(LOG_INFO, a)   // Info
#define _PLD(a) LOG_PRINTLN(LOG_DEBUG, a) // Debug
