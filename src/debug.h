/**
 * @file debug.h
 * @brief Cross-platform logging and serial output for Arduino and native tests
 *
 * Provides unified logging interface across:
 * - Native tests (stdout via NativeSerial)
 * - Hardware debug (SerialRTT)
 * - Production (Arduino Serial)
 *
 * Typical usage:
 * @code{.cpp}
 * #define _DEBUG_
 * #define LOG_LEVEL LOG_DEBUG
 * #include <debug.h>
 *
 * void setup() {
 *   SERIAL_PORT.begin();
 *   _PL("DebugUtils initialized");
 * }
 * @endcode
 *
 * @author Cal Abel
 * @date 2026
 */

#pragma once

#include <Arduino.h>

/**
 * @defgroup NativeTests Native test logging
 * @brief Enable stdout logging for native/unit tests.
 *
 * Define `NATIVE_TEST` before including `debug.h` to route all logging macros
 * to stdout. This swaps `SERIAL_PORT` to a native backend so `_PL`, `_PP`, and
 * related macros print directly to the terminal during host-based tests.
 *
 * @code{.cpp}
 * #define NATIVE_TEST
 * #include <debug.h>
 *
 * void test_fn() {
 *   _PL("Native log -> stdout");
 * }
 * @endcode
 */

/**
 * @defgroup SerialOverride Serial backend override
 * @brief Override the logging serial backend at compile time.
 *
 * Define `SERIAL_PORT` before including `debug.h` to route logging macros to a
 * specific backend (for example `SerialUSB`). This override takes precedence
 * over the default `Serial` or debug `SerialRTT` selection.
 *
 * @code{.cpp}
 * #define SERIAL_PORT SerialUSB
 * #include <debug.h>
 *
 * void setup() {
 *   SERIAL_PORT.begin();
 *   _PL("Logging over SerialUSB");
 * }
 * @endcode
 *
 */

/**
 * @defgroup CompilerDefines Compiler-define configuration
 * @brief Configure logging without source-level `#define` statements.
 *
 * Use compiler definitions instead of in-code macros to select a backend.
 * Example PlatformIO `build_flags`:
 * @code{.ini}
 * ; Force a specific backend (e.g. SerialUSB)
 * build_flags = -DSERIAL_PORT=SerialUSB
 *
 * ; Debug backend (SerialRTT)
 * build_flags = -D_DEBUG_
 *
 * ; Native test backend (stdout)
 * build_flags = -DNATIVE_TEST
 * @endcode
 */


#if defined(NATIVE_TEST)
/// @cond INTERNAL
// Native test environment: print to stdout via stringstream
#include <iostream>
#include <sstream>
#include <string>

/**
 * @class String
 * @brief Arduino String stub for native tests (wraps std::string)
 */
class String {
private:
  std::string data;

public:
  String() : data() {}
  String(const char *str) : data(str ? str : "") {}
  String(const std::string &str) : data(str) {}
  String(char c) : data(1, c) {}
  String(int n, int base = 10);
  String(unsigned int n, int base = 10);
  String(long n, int base = 10);
  String(unsigned long n, int base = 10);

  const char *c_str() const { return data.c_str(); }
  size_t length() const { return data.length(); }
  operator const char *() const { return c_str(); }

  String &operator=(const char *str) {
    data = str ? str : "";
    return *this;
  }
  String &operator=(const std::string &str) {
    data = str;
    return *this;
  }
};

/**
 * @class __FlashStringHelper
 * @brief Flash string helper stub (F() macro support for native tests)
 */
class __FlashStringHelper;
#define F(string_literal)                                                      \
  (reinterpret_cast<const __FlashStringHelper *>(PSTR(string_literal)))
#define PSTR(s) (s)

namespace DebugSerial {
// Define print base constants if not already defined
#ifndef DEC
#define DEC 10
#define HEX 16
#define OCT 8
#define BIN 2
#endif

/**
 * @class NativeSerial
 * @brief Native serial output for tests (stdout via std::cout)
 */
class NativeSerial {
private:
  size_t printNumber(unsigned long long n, int base);
  size_t printFloat(double number, int digits);

public:
  void begin(unsigned long baud = 0);
  size_t write(uint8_t c);
  size_t write(const uint8_t *buffer, size_t size);
  void flush();

  // Print overloads matching Print.h interface
  size_t print(const __FlashStringHelper *);
  size_t print(const String &s);
  size_t print(const std::string &s);
  size_t print(const char str[]);
  size_t print(char c);
  size_t print(unsigned char n, int base = DEC);
  size_t print(int n, int base = DEC);
  size_t print(unsigned int n, int base = DEC);
  size_t print(long n, int base = DEC);
  size_t print(unsigned long n, int base = DEC);
  size_t print(long long n, int base = DEC);
  size_t print(unsigned long long n, int base = DEC);
  size_t print(double n, int digits = 2);

  // Println overloads matching Print.h interface
  size_t println(const __FlashStringHelper *);
  size_t println(const String &s);
  size_t println(const std::string &s);
  size_t println(const char c[]);
  size_t println(char c);
  size_t println(unsigned char n, int base = DEC);
  size_t println(int n, int base = DEC);
  size_t println(unsigned int n, int base = DEC);
  size_t println(long n, int base = DEC);
  size_t println(unsigned long n, int base = DEC);
  size_t println(long long n, int base = DEC);
  size_t println(unsigned long long n, int base = DEC);
  size_t println(double n, int digits = 2);
  size_t println(void);
};
extern NativeSerial instance;
} // namespace DebugSerial

#ifdef SERIAL_PORT
#undef SERIAL_PORT
#endif /* SERIAL_PORT */
/** @def SERIAL_PORT
 *  @ingroup ConfigurationMacros
 *  @brief Active serial backend used by logging macros (native test backend).
 */
#define SERIAL_PORT DebugSerial::instance
/// @endcond

#elif defined(_DEBUG_)
#ifdef SERIAL_PORT
#undef SERIAL_PORT
#endif /* SERIAL_PORT */
// Hardware environment: use SerialRTT
#include "SerialRTT.h"
/** @def SERIAL_PORT
 *  @ingroup ConfigurationMacros
 *  @brief Active serial backend used by logging macros (SerialRTT in debug
 * builds).
 */
#define SERIAL_PORT SerialRTT
#else
#ifndef SERIAL_PORT
// Default to Serial
/** @def SERIAL_PORT
 *  @ingroup ConfigurationMacros
 *  @brief Active serial backend used by logging macros (Arduino Serial by
 * default).
 */
#define SERIAL_PORT Serial
#endif /*SERIAL_PORT*/
#endif /*NATIVE_TEST*/

/**
 * @defgroup LogLevels Logging Levels
 * @{
 */
    /** @brief Error level (1). */
#define LOG_ERROR 1
    /** @brief Warning level (2). */
#define LOG_WARN 2
    /** @brief Info level (3, default). */
#define LOG_INFO 3
    /** @brief Debug level (4, verbose). */
#define LOG_DEBUG 4
    /// @}

    /**
     * @defgroup ConfigurationMacros Configuration Macros
     * @brief Build-time knobs that control logging routing and verbosity.
     * @{
     */

#ifndef LOG_LEVEL
    /** @def LOG_LEVEL
     *  @ingroup ConfigurationMacros
     *  @brief Compile-time log threshold (defaults to LOG_INFO).
     */
#define LOG_LEVEL LOG_INFO
#endif
    /// @}

    // Logging macros - controlled by consuming project
    /// @cond INTERNAL
#if defined(_DEBUG_) || defined(NATIVE_TEST)
    // Hardware or native test: use SERIAL_PORT (SerialRTT or NativeSerial)
    // Supports multiple arguments: _PL(value) or _PL(value, HEX) or _PL(value,
    // BIN)
    /** @brief Internal helper macro for conditional print without newline. */
#define LOG_PRINT(level, ...)                                              \
      if (level <= LOG_LEVEL)                                                  \
        SERIAL_PORT.print(__VA_ARGS__);
    /** @brief Internal helper macro for conditional print with newline. */
#define LOG_PRINTLN(level, ...)                                            \
      if (level <= LOG_LEVEL)                                                  \
        SERIAL_PORT.println(__VA_ARGS__);
#else
// _DEBUG_ and NATIVE_TEST not defined: no logging
/** @brief Internal no-op helper macro for non-debug builds. */
#define LOG_PRINT(level, ...)
/** @brief Internal no-op helper macro for non-debug builds. */
#define LOG_PRINTLN(level, ...)
#endif
    /// @endcond

    /**
     * @defgroup ConvenienceMacros Convenience Logging Macros
     * @{
     */
    /** @brief Print error level output without newline. */
#define _PPE(...) LOG_PRINT(LOG_ERROR, __VA_ARGS__)
    /** @brief Print warning level output without newline. */
#define _PPW(...) LOG_PRINT(LOG_WARN, __VA_ARGS__)
    /** @brief Print info level output without newline. */
#define _PP(...) LOG_PRINT(LOG_INFO, __VA_ARGS__)
    /** @brief Print debug level output without newline. */
#define _PPD(...) LOG_PRINT(LOG_DEBUG, __VA_ARGS__)
    /** @brief Print error level output with newline. */
#define _PLE(...) LOG_PRINTLN(LOG_ERROR, __VA_ARGS__)
    /** @brief Print warning level output with newline. */
#define _PLW(...) LOG_PRINTLN(LOG_WARN, __VA_ARGS__)
    /** @brief Print info level output with newline. */
#define _PL(...) LOG_PRINTLN(LOG_INFO, __VA_ARGS__)
    /** @brief Print debug level output with newline. */
#define _PLD(...) LOG_PRINTLN(LOG_DEBUG, __VA_ARGS__)
    /// @}
