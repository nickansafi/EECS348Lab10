#include <string>
#include <iostream>
#include <fstream>

int decimal(std::string num) {
    int a = 0;
    int result = 0;
    for (int i = 0; i<num.length(); i++) {
        if (a == 1) {
            result += 1;
        }
        if (num[i] == '.') {
            a = 1;
        }
    }
    return result;
}

int integer(std::string num) {
    int a = 0;
    int result = 0;
    for (int i = 0; i < num.length(); i++) {
        if (num[i] == '.') {
            a = 1;
        }
        if (a == 0 && num[i] != '-' && num[i] != '+') {
            result += 1;
        }
    }
    return result;
}

int valid(std::string num) {
    int a = 0;
    if (num.length() == 0) {
        return 0;
    }
    for (int i = 0; i<num.length(); i++) {
        if (((num[i] > '9' || num[i] < '0') && num[i] != '.') && !(i == 0 && (num[i] == '+' || num[i] == '-'))) {
            return 0;
        }
    }
    for (int i = 0; i<num.length();i++) {
        if (num[i] == '.') {
            a += 1;
        }
    }
    if (a > 1) {
        return 0;
    }
    if (a == 1) {
        if (decimal(num) == 0 || integer(num) == 0) {
            return 0;
        }
    } else {
        if (num.length() == 0) {
            return 0;
        }
        if (num[0] == '-' || num[0] == '+') {
            if (num.length() == 1) {
                return 0;
            }
        }
    }
    return 1;
}

void format1(std::string &num, std::string &other) {
    if (decimal(num) == 0) {
        num = num + ".0";
    }
    if (decimal(other) == 0) {
        other = other + ".0";
    }
    if (num[0] != '-' && num[0] != '+') {
        num = "+" + num;
    }
    if (other[0] != '-' && other[0] != '+') {
        other = "+" + other;
    }
    while (decimal(num) < decimal(other)) {
        num = num + "0";
    }
    while (decimal(num) > decimal(other)) {
        other = other + "0";
    }
    while (integer(num) < integer(other)) {
        num = num.insert(1,1,'0');
    }
    while (integer(num) > integer(other)) {
        other = other.insert(1,1,'0');
    }
}

void format2(std::string &num) {
    while (num[1] == '0' && integer(num) > 1) {
        num.erase(num.begin()+1);
    }
    while (num[num.length()-1] == '0' && decimal(num) > 1) {
        num.erase(num.begin()+num.length()-1);
    }
    if (num[0] == '+') {
        num.erase(num.begin());
    }
    if (num[num.length()-1] == '0' && num[num.length()-2] == '.') {
        num.erase(num.begin()+num.length()-1);
        num.erase(num.begin()+num.length()-1);
    }
}

int larger(std::string num, std::string other) {
    for (int i = 1; i<num.length(); i++) {
        if (num[i] > other[i]) {
            return 1;
        } else if (num[i] < other[i]) {
            return -1;
        }
    }
    return 0;
}

std::string add(std::string num, std::string other) {
    std::string result = std::string(integer(num)+1,'0') + '.' + std::string(decimal(num),'0');
    int c = 0;
    for (int i = num.length()-1; i>0; i--) {
        if (result[i] == '.') {
            continue;
        }
        int sum = num[i] + other[i] + c - '0';
        if (sum > '9') {
            c = 1;
            sum = sum - 10;
        } else {
            c = 0;
        }
        result[i] = sum;
    }
    result[0] = c+'0';
    return result;
}

std::string subtract(std::string num, std::string other) {
    std::string result = std::string(integer(num),'0') + '.' + std::string(decimal(num),'0');
    int c = 0;
    for (int i = num.length()-1; i > 0; i--) {
        if (result[i-1] == '.') {
            continue;
        }
        int difference = num[i] - other[i] - c + '0';
        if (difference < '0') {
            c = 1;
            difference = difference + 10;
        } else {
            c = 0;
        }
        result[i-1] = difference;
    }
    return result;
}

int main() {
    std::ifstream numbers;
    std::string number;
    std::string num;
    std::string other;
    std::string result;
    std::string name;
    std::cout << "Enter the name of the input file: ";
    std::cin >> name;
    numbers.open(name);
    int a = 0;
    while (numbers >> number) {
        if (a == 0) {
            num = number;
            a += 1;
        } else {
            a = 0;
            other = number;
            if (valid(num) && valid(other)) {
                format1(num,other);
                if (larger(num,other)==-1) {
                    std::swap(num,other);
                }
                if (num[0] == other[0]) {
                    result = add(num,other);
                } else {
                    result = subtract(num,other);
                }
                if (num[0] == '-') {
                    result = '-' + result;
                } else {
                    result = '+' + result;
                }
                format2(result);
                std::cout << result << std::endl;
            } else {
                std::cout << "Numbers must be valid." << std::endl;
            }
        }
    }
    numbers.close();
}