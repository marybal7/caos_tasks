#pragma once
#include <unistd.h>

namespace stdlike {
static int cur_ = -1;

inline int normalize_double(double& value);

inline void split_double(double value, int& integral_part, int& decimal_part, int& exponent);

class ostream {
public:
    ostream() = default;

    ~ostream() {
        flush();
        delete[] buffer_;
    }

    ostream& operator<<(double value);

    ostream& operator<<(float value) {
        operator<<(static_cast<double>(value));
        return *this;
    }

    ostream& operator<<(bool flag) {
        if (flag) {
            operator<<(1);
        } else {
            operator<<(0);
        }
        return *this;
    }

    ostream& operator<<(short number) {
        size_t len = count_digits(number);
        print_digits(len, number);
        return *this;
    }

    ostream& operator<<(unsigned short number) {
        size_t len = count_digits(number);
        print_digits(len, number);
        return *this;
    }

    ostream& operator<<(int number) {
        size_t len = count_digits(number);
        print_digits(len, number);
        return *this;
    }

    ostream& operator<<(unsigned int number) {
        size_t len = count_digits(number);
        print_digits(len, number);
        return *this;
    }

    ostream& operator<<(long int number) {
        size_t len = count_digits(number);
        print_digits(len, number);
        return *this;
    }

    ostream& operator<<(unsigned long int number) {
        size_t len = count_digits(number);
        print_digits(len, number);
        return *this;
    }

    ostream& operator<<(long long int number) {
        size_t len = count_digits(number);
        print_digits(len, number);
        return *this;
    }

    ostream& operator<<(unsigned long long int number) {
        size_t len = count_digits(number);
        print_digits(len, number);
        return *this;
    }

    ostream& operator<<(const char symbol) {
        return put(symbol);
    }

    ostream& operator<<(const char* string);

    ostream& operator<<(void* ptr);

    ostream& put(char symbol);

    void flush() {
        write(1, buffer_, cur_);
        cur_ = 0;
    }

private:
    static size_t count_digits(const long long number);

    static size_t count_digits_hex(const long long number);

    void print_digits(size_t len, long long number);

    void write_decimal_part(int number, int exponent);

    static constexpr size_t kCapacity = 30;
    char* buffer_ = new char[kCapacity];
    size_t cur_ = 0;
};

extern ostream cout;

class istream {
public:
    istream() {
        if (cur_ == -1) {
            for (size_t i = 0; i < kCapacity; ++i) {
                buffer_[i] = ' ';
            }
        }
    }

    ~istream() {
        delete[] buffer_;
    }

    istream& get(char symbol) {
        operator>>(symbol);
        return *this;
    }

    char peek() const {
        if (cur_ + 1 < kCapacity) {
            return buffer_[cur_ + 1];
        }
        return '\0';
    }

    istream& operator>>(double& value);

    istream& operator>>(float& value);

    istream& operator>>(bool& flag);

    istream& operator>>(short& symbol) {
        long long value;
        cin_integer_type(value);
        symbol = static_cast<short>(value);
        return *this;
    }

    istream& operator>>(unsigned short& symbol) {
        long long value;
        cin_integer_type(value);
        symbol = static_cast<unsigned short>(value);
        return *this;
    }

    istream& operator>>(int& symbol) {
        long long value;
        cin_integer_type(value);
        symbol = static_cast<int>(value);
        return *this;
    }

    istream& operator>>(unsigned int& symbol) {
        long long value;
        cin_integer_type(value);
        symbol = static_cast<unsigned int>(value);
        return *this;
    }

    istream& operator>>(long& symbol) {
        long long value;
        cin_integer_type(value);
        symbol = static_cast<long>(value);
        return *this;
    }

    istream& operator>>(unsigned long& symbol) {
        long long value;
        cin_integer_type(value);
        symbol = static_cast<unsigned long>(value);
        return *this;
    }

    istream& operator>>(long long& symbol) {
        cin_integer_type(symbol);
        return *this;
    }

    istream& operator>>(unsigned long long& symbol) {
        long long value;
        cin_integer_type(value);
        symbol = static_cast<unsigned long long>(value);
        return *this;
    }

    istream& operator>>(char& symbol);

private:
    void input();

    size_t count_len();

    void fill_str(bool& multiple, int& times, char*& str, int& iter, size_t len);

    static double form_fractal_answer(char*& str, int& iter, bool& multiple, int& times);

    void check_if_negative(int start_cur, long long& value) const {
        if (buffer_[start_cur] == '-') {
            value = -value;
        }
    }

    void cin_integer_type(long long& symbol);
    static constexpr int kCapacity = 1024;
    char* buffer_ = new char[kCapacity];
};

extern istream cin;
} // namespace stdlike