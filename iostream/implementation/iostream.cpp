#include "iostream.hpp"

namespace stdlike {

istream cin{};
ostream cout{};

int normalize_double(double& value) {
    constexpr double kPositiveExpThreshold = 1e7;
    constexpr double kNegativeExpHreshold = 1e-5;
    int exponent = 0;

    if (value >= kPositiveExpThreshold) {
        if (value >= 1e256) {
            value /= 1e256;
            exponent += 256;
        }
        if (value >= 1e128) {
            value /= 1e128;
            exponent += 128;
        }
        if (value >= 1e64) {
            value /= 1e64;
            exponent += 64;
        }
        if (value >= 1e32) {
            value /= 1e32;
            exponent += 32;
        }
        if (value >= 1e16) {
            value /= 1e16;
            exponent += 16;
        }
        if (value >= 1e8) {
            value /= 1e8;
            exponent += 8;
        }
        if (value >= 1e4) {
            value /= 1e4;
            exponent += 4;
        }
        if (value >= 1e2) {
            value /= 1e2;
            exponent += 2;
        }
        if (value >= 1e1) {
            value /= 1e1;
            exponent += 1;
        }
    }

    if (value > 0 && value <= kNegativeExpHreshold) {
        if (value < 1e-255) {
            value *= 1e256;
            exponent -= 256;
        }
        if (value < 1e-127) {
            value *= 1e128;
            exponent -= 128;
        }
        if (value < 1e-63) {
            value *= 1e64;
            exponent -= 64;
        }
        if (value < 1e-31) {
            value *= 1e32;
            exponent -= 32;
        }
        if (value < 1e-15) {
            value *= 1e16;
            exponent -= 16;
        }
        if (value < 1e-7) {
            value *= 1e8;
            exponent -= 8;
        }
        if (value < 1e-3) {
            value *= 1e4;
            exponent -= 4;
        }
        if (value < 1e-1) {
            value *= 1e2;
            exponent -= 2;
        }
        if (value < 1e0) {
            value *= 1e1;
            exponent -= 1;
        }
    }
    return exponent;
}

void split_double(double value, int& integral_part, int& decimal_part, int& exponent) {
    exponent = normalize_double(value);
    integral_part = static_cast<int>(value);
    double remainder = value - static_cast<double>(integral_part);
    remainder *= 1e7;
    decimal_part = static_cast<int>(remainder);

    remainder -= static_cast<double>(decimal_part);
    if (remainder >= 0.5) {
        decimal_part++;
        if (decimal_part >= 1000000000) {
            decimal_part = 0;
            integral_part++;
            if (exponent != 0 && integral_part >= 10) {
                exponent++;
                integral_part = 1;
            }
        }
    }
}

ostream& ostream::operator<<(double value) {
    if (value < 0) {
        operator<<('-');
        value = -value;
    }
    int integral_part = 0;
    int decimal_part = 0;
    int exponent;
    split_double(value, integral_part, decimal_part, exponent);
    operator<<(integral_part);
    if (decimal_part) {
        operator<<('.');
        write_decimal_part(decimal_part, exponent);
    }
    if (exponent < 0) {
        operator<<("e-");
        operator<<(-exponent);
    }
    if (exponent > 0) {
        operator<<('e');
        operator<<(exponent);
    }
    return *this;
}

ostream& ostream::operator<<(const char* string) {
    size_t cur_ind = 0;
    while (string[cur_ind] != '\0') {
        if (cur_ >= kCapacity) {
            flush();
        }
        buffer_[cur_] = string[cur_ind];
        ++cur_;
        ++cur_ind;
    }
    return *this;
}

ostream& ostream::operator<<(void* ptr) {
    const char* hex_digits = "0123456789abcdef";
    unsigned long address = reinterpret_cast<unsigned long>(ptr);
    size_t len = count_digits_hex(address);
    char* str_address = new char[len];
    size_t cur_ind = len - 1;
    while (address > 0) {
        str_address[cur_ind] = hex_digits[address % 16];
        --cur_ind;
        address /= 16;
    }
    put('0');
    put('x');
    for (size_t i = 0; i < len; ++i) {
        buffer_[cur_] = str_address[i];
        ++cur_;
        if (cur_ > kCapacity) {
            flush();
        }
    }
    delete[] str_address;
    return *this;
}

ostream& ostream::put(char symbol) {
    buffer_[cur_] = symbol;
    ++cur_;
    if (cur_ > kCapacity) {
        flush();
    }
    return *this;
}

size_t ostream::count_digits(const long long number) {
    long long copy = number;
    size_t len = 0;
    if (number < 0) {
        ++len;
        copy = -number;
    }
    while (copy > 0) {
        ++len;
        copy /= 10;
    }
    if (number == 0) {
        ++len;
    }
    return len;
}

size_t ostream::count_digits_hex(const long long number) {
    long long copy = number;
    size_t len = 0;
    if (number < 0) {
        ++len;
        copy = -number;
    }
    while (copy > 0) {
        ++len;
        copy /= 16;
    }
    if (number == 0) {
        ++len;
    }
    return len;
}

void ostream::print_digits(size_t len, long long number) {
    long long copy;
    size_t ind_start = 0;
    char* string = new char[len];
    size_t cur_ind = len - 1;
    if (number < 0) {
        ind_start = 1;
        string[0] = '-';
        copy = -number;
        buffer_[cur_] = '-';
        ++cur_;
        if (cur_ > kCapacity) {
            flush();
        }
    } else {
        copy = number;
    }
    if (copy == 0) {
        string[cur_ind] = static_cast<char>(copy % 10 + '0');
    }
    while (copy > 0) {
        string[cur_ind] = static_cast<char>(copy % 10 + '0');
        --cur_ind;
        copy /= 10;
    }
    for (size_t i = ind_start; i < len; ++i) {
        buffer_[cur_] = string[i];
        ++cur_;
        if (cur_ == kCapacity) {
            flush();
        }
    }
    delete[] string;
}

void ostream::write_decimal_part(int number, int exponent) {
    if (exponent == 0) {
        size_t width = 7;
        while (number % 10 == 0 && width > 0) {
            number /= 10;
            --width;
        }
        width -= count_digits(number);
        for (size_t i = 0; i < width; ++i) {
            operator<<('0');
        }
        operator<<(number);
    }
    if (exponent < 0) {
        while (number % 10 == 0) {
            number /= 10;
        }
        operator<<(number);
    }
}

istream& istream::operator>>(double& value) {
    input();
    bool flag = false;
    if (buffer_[cur_] == '-') {
        ++cur_;
        flag = true;
    }
    size_t len = count_len();
    char* str = new char[len];
    int iter = 0;
    int times = 0;
    bool multiple = true;
    fill_str(multiple, times, str, iter, len);
    double ans = form_fractal_answer(str, iter, multiple, times);
    // std::cout << buffer_[cur_] << ' ' << buffer_[cur_ + 1] << ' ' << buffer_[cur_ + 2];
    if (flag) {
        value = -ans;
    } else {
        value = ans;
    }
    delete[] str;
    return *this;
}

istream& istream::operator>>(float& value) {
    input();
    bool flag = false;
    if (buffer_[cur_] == '-') {
        ++cur_;
        flag = true;
    }
    size_t len = count_len();
    char* str = new char[len];
    int iter = 0;
    int times = 0;
    bool multiple = true;
    fill_str(multiple, times, str, iter, len);
    float ans = static_cast<float>(form_fractal_answer(str, iter, multiple, times));
    if (flag) {
        value = -ans;
    } else {
        value = ans;
    }
    delete[] str;
    return *this;
}

istream& istream::operator>>(bool& flag) {
    input();
    if (buffer_[cur_] == '1') {
        flag = true;
        ++cur_;
    } else {
        flag = false;
        while (peek() != ' ' && peek() != '\n' && peek() != '\0') {
            ++cur_;
        }
        cur_ += 2;
        if (cur_ >= kCapacity) {
            cur_ = 0;
        }
    }
    return *this;
}

istream& istream::operator>>(char& symbol) {
    input();
    symbol = buffer_[cur_];
    ++cur_;
    if (buffer_[cur_] == ' ') {
        ++cur_;
    }
    if (cur_ == kCapacity) {
        cur_ = 0;
        read(0, buffer_, kCapacity);
    }
    return *this;
}

void istream::input() {
    cout.flush();
    long errcode = 0;
    if (cur_ == -1 || cur_ == 0) {
        errcode = read(0, buffer_, kCapacity);
        if (errcode == -1) {
            return;
        }
        ++cur_;
    }
    while (buffer_[cur_] == ' ' || buffer_[cur_] == '\n') {
        ++cur_;
        if (cur_ == kCapacity) {
            cur_ = 0;
            for (int i = cur_; i < kCapacity; ++i) {
                buffer_[i] = 0;
            }
        }
    }
}

size_t istream::count_len() {
    size_t len = 0;
    int iter = cur_;
    while (peek() != ' ' && peek() != '\n' && peek() != '\0') {
        if (buffer_[cur_] == '.' && peek() == '.') {
            len += 1;
            ++cur_;
            cur_ = iter;
            return len;
        } else {
            len += 1;
            ++cur_;
        }
    }
    len += 1;
    cur_ = iter;
    return len;
}

void istream::fill_str(bool& multiple, int& times, char*& str, int& iter, size_t len) {
    while (buffer_[cur_] != ' ' && buffer_[cur_] != '\n' && buffer_[cur_] != '\0' &&
           iter < static_cast<int>(len)) {
        if (buffer_[cur_] == 'e') {
            if (peek() == '-') {
                multiple = false;
                cur_ += 2;
                operator>>(times);
                break;
            } else {
                ++cur_;
                operator>>(times);
                break;
            }
        } else {
            str[iter] = buffer_[cur_];
            ++iter;
            ++cur_;
        }
    }
    if (cur_ == kCapacity) {
        cur_ = 0;
    }
    if (buffer_[cur_] == ' ') {
        ++cur_;
    }
}

double istream::form_fractal_answer(char*& str, int& iter, bool& multiple, int& times) {
    long long number = 0;
    int pos_dot = 0;
    int it = 0;
    if (str[it] == '0') {
        it = 1;
    }
    for (int i = it; i < iter; ++i) {
        if (str[i] == '.') {
            pos_dot = i;
        } else {
            number += str[i] - '0';
            number *= 10;
        }
    }
    number /= 10;
    long double ans = number;
    for (int i = 0; i < iter - 1 - pos_dot; ++i) {
        ans /= 10;
    }
    if (multiple) {
        for (int i = 0; i < times; ++i) {
            ans *= 10;
        }
    } else {
        for (int i = 0; i < times; ++i) {
            ans /= 10;
        }
    }
    return ans;
}

void istream::cin_integer_type(long long& symbol) {
    input();
    unsigned long long cur_value = 0;
    int start_cur = cur_;
    if (buffer_[cur_] == '-') {
        ++cur_;
    }
    size_t iter = cur_;
    while (peek() != ' ' && peek() != '\n' && peek() != '\0' && peek() != '.') {
        cur_value += buffer_[iter] - '0';
        cur_value *= 10;
        ++iter;
        ++cur_;
    }
    if (buffer_[iter] != ' ' && buffer_[iter] != '\n' && buffer_[iter] != '\0' &&
        buffer_[iter] != '.') {
        cur_value += buffer_[iter] - '0';
    }
    if (buffer_[start_cur] == '-') {
        symbol = -cur_value;
    } else {
        symbol = cur_value;
    }
    if (cur_ == kCapacity) {
        cur_ = 0;
    } else {
        ++cur_;
    }
    if (buffer_[cur_] == ' ') {
        ++cur_;
    }
}

}  // namespace stdlike