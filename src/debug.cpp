#include "debug.h"

#if defined(NATIVE_TEST)

#include <iostream>
#include <cstring>
#include <cmath>
#include <sstream>

// Arduino String class implementation for native tests
String::String(int n, int base) {
    std::ostringstream oss;
    if (base == 16) oss << std::hex;
    else if (base == 8) oss << std::oct;
    oss << n;
    data = oss.str();
}

String::String(unsigned int n, int base) {
    std::ostringstream oss;
    if (base == 16) oss << std::hex;
    else if (base == 8) oss << std::oct;
    oss << n;
    data = oss.str();
}

String::String(long n, int base) {
    std::ostringstream oss;
    if (base == 16) oss << std::hex;
    else if (base == 8) oss << std::oct;
    oss << n;
    data = oss.str();
}

String::String(unsigned long n, int base) {
    std::ostringstream oss;
    if (base == 16) oss << std::hex;
    else if (base == 8) oss << std::oct;
    oss << n;
    data = oss.str();
}

namespace DebugSerial {
    NativeSerial instance;
    
    // Private helper methods
    size_t NativeSerial::printNumber(unsigned long long n, int base) {
        if (base < 2) base = 10;
        
        char buf[8 * sizeof(long long) + 1];
        char *str = &buf[sizeof(buf) - 1];
        *str = '\0';
        
        do {
            char c = n % base;
            n /= base;
            *--str = c < 10 ? c + '0' : c + 'A' - 10;
        } while(n);
        
        return print(str);
    }
    
    size_t NativeSerial::printFloat(double number, int digits) {
        size_t n = 0;
        
        if (std::isnan(number)) return print("nan");
        if (std::isinf(number)) return print("inf");
        if (number > 4294967040.0) return print("ovf");
        if (number <-4294967040.0) return print("ovf");
        
        // Handle negative numbers
        if (number < 0.0) {
            n += print('-');
            number = -number;
        }
        
        // Round based on digits
        double rounding = 0.5;
        for (int i = 0; i < digits; ++i)
            rounding /= 10.0;
        number += rounding;
        
        // Extract integer part
        unsigned long int_part = (unsigned long)number;
        double remainder = number - (double)int_part;
        n += print(int_part);
        
        // Print decimal point and fractional part
        if (digits > 0) {
            n += print('.');
            while (digits-- > 0) {
                remainder *= 10.0;
                unsigned int toPrint = (unsigned int)remainder;
                n += print(toPrint);
                remainder -= toPrint;
            }
        }
        
        return n;
    }
    
    // Public methods
    void NativeSerial::begin(unsigned long baud) {
        // no-op
    }
    
    size_t NativeSerial::write(uint8_t c) {
        std::cout << (char)c;
        std::cout.flush();
        return 1;
    }
    
    size_t NativeSerial::write(const uint8_t *buffer, size_t size) {
        for (size_t i = 0; i < size; i++) {
            std::cout << (char)buffer[i];
        }
        std::cout.flush();
        return size;
    }
    
    void NativeSerial::flush() {
        std::cout.flush();
    }
    
    // Print overloads
    size_t NativeSerial::print(const __FlashStringHelper *ifsh) {
        return print(reinterpret_cast<const char *>(ifsh));
    }
    
    size_t NativeSerial::print(const String &s) {
        return print(s.c_str());
    }
    
    size_t NativeSerial::print(const std::string &s) {
        return print(s.c_str());
    }
    
    size_t NativeSerial::print(const char str[]) {
        size_t len = strlen(str);
        return write(reinterpret_cast<const uint8_t*>(str), len);
    }
    
    size_t NativeSerial::print(char c) {
        return write((uint8_t)c);
    }
    
    size_t NativeSerial::print(unsigned char n, int base) {
        return printNumber((unsigned long long)n, base);
    }
    
    size_t NativeSerial::print(int n, int base) {
        if (base == DEC && n < 0) {
            size_t t = print('-');
            return printNumber((unsigned long long)(-n), base) + t;
        }
        return printNumber((unsigned long long)n, base);
    }
    
    size_t NativeSerial::print(unsigned int n, int base) {
        return printNumber((unsigned long long)n, base);
    }
    
    size_t NativeSerial::print(long n, int base) {
        if (base == DEC && n < 0) {
            size_t t = print('-');
            return printNumber((unsigned long long)(-n), base) + t;
        }
        return printNumber((unsigned long long)n, base);
    }
    
    size_t NativeSerial::print(unsigned long n, int base) {
        return printNumber((unsigned long long)n, base);
    }
    
    size_t NativeSerial::print(long long n, int base) {
        if (base == DEC && n < 0) {
            size_t t = print('-');
            return printNumber((unsigned long long)(-n), base) + t;
        }
        return printNumber((unsigned long long)n, base);
    }
    
    size_t NativeSerial::print(unsigned long long n, int base) {
        return printNumber(n, base);
    }
    
    size_t NativeSerial::print(double n, int digits) {
        return printFloat(n, digits);
    }
    
    // Println overloads
    size_t NativeSerial::println(const __FlashStringHelper *ifsh) {
        size_t n = print(ifsh);
        return n + println();
    }
    
    size_t NativeSerial::println(const String &s) {
        size_t n = print(s);
        return n + println();
    }
    
    size_t NativeSerial::println(const std::string &s) {
        size_t n = print(s);
        return n + println();
    }
    
    size_t NativeSerial::println(const char c[]) {
        size_t n = print(c);
        return n + println();
    }
    
    size_t NativeSerial::println(char c) {
        size_t n = print(c);
        return n + println();
    }
    
    size_t NativeSerial::println(unsigned char n, int base) {
        size_t r = print(n, base);
        return r + println();
    }
    
    size_t NativeSerial::println(int n, int base) {
        size_t r = print(n, base);
        return r + println();
    }
    
    size_t NativeSerial::println(unsigned int n, int base) {
        size_t r = print(n, base);
        return r + println();
    }
    
    size_t NativeSerial::println(long n, int base) {
        size_t r = print(n, base);
        return r + println();
    }
    
    size_t NativeSerial::println(unsigned long n, int base) {
        size_t r = print(n, base);
        return r + println();
    }
    
    size_t NativeSerial::println(long long n, int base) {
        size_t r = print(n, base);
        return r + println();
    }
    
    size_t NativeSerial::println(unsigned long long n, int base) {
        size_t r = print(n, base);
        return r + println();
    }
    
    size_t NativeSerial::println(double n, int digits) {
        size_t r = print(n, digits);
        return r + println();
    }
    
    size_t NativeSerial::println(void) {
        return write((uint8_t)'\r') + write((uint8_t)'\n');
    }
}

#endif // NATIVE_TEST
