#include "Calculator.h"
#include <iostream>
#include <sstream>
#include <cmath>
#include <iomanip>

using namespace std;

bool Calculator::Fraction::LongLong::SetHigh(long h) {
    high = h;
    return true; // Обмежень на старшу частину немає
}

bool Calculator::Fraction::LongLong::SetLow(unsigned long l) {
    low = l;
    return true; // Обмежень на молодшу частину немає
}

bool Calculator::Fraction::LongLong::Init(long h, unsigned long l) {
    return SetHigh(h) && SetLow(l);
}

void Calculator::Fraction::LongLong::Read() {
    long h;
    unsigned long l;
    cout << "  Введіть старшу частину (long): "; cin >> h;
    cout << "  Введіть молодшу частину (unsigned long): "; cin >> l;
    Init(h, l);
}

void Calculator::Fraction::LongLong::Display() const {
    cout << toString();
}

string Calculator::Fraction::LongLong::toString() const {
    stringstream sout;
    sout << ToStandardLongLong();
    return sout.str();
}

long long Calculator::Fraction::LongLong::ToStandardLongLong() const {
    // Об'єднуємо дві 32-бітні частини в одну 64-бітну для зручності
    long long result = ((long long)high << 32) | (low & 0xFFFFFFFF);
    return result;
}

void Calculator::Fraction::LongLong::FromStandardLongLong(long long val) {
    high = (long)(val >> 32);
    low = (unsigned long)(val & 0xFFFFFFFF);
}

void Calculator::Fraction::SetWhole(LongLong w) {
    whole = w;
}

bool Calculator::Fraction::SetFractional(unsigned short f) {
    // Контроль значення: припускаємо, що дробова частина має максимум 4 цифри (до 9999)
    if (f < 10000) {
        fractional = f;
        return true;
    }
    fractional = 0;
    return false;
}

bool Calculator::Fraction::Init(long h, unsigned long l, unsigned short f) {
    whole.Init(h, l);
    return SetFractional(f);
}

void Calculator::Fraction::Read() {
    cout << "Введення цілої частини (LongLong):" << endl;
    whole.Read();
    unsigned short f;
    do {
        cout << "Введіть дробову частину (0 - 9999): ";
        cin >> f;
    } while (!SetFractional(f));
}

void Calculator::Fraction::Display() const {
    cout << toString();
}

string Calculator::Fraction::toString() const {
    stringstream sout;
    sout << whole.toString() << "." << setfill('0') << setw(4) << fractional;
    return sout.str();
}

double Calculator::Fraction::ToDouble() const {
    double w = (double)whole.ToStandardLongLong();
    double f = fractional / 10000.0;
    return w >= 0 ? w + f : w - f;
}

void Calculator::Fraction::FromDouble(double val) {
    long long w = (long long)val;
    whole.FromStandardLongLong(w);
    fractional = (unsigned short)(abs(val - w) * 10000.0);
}

bool Calculator::Init(Fraction f1, Fraction f2) {
    SetOperand1(f1);
    SetOperand2(f2);
    return true;
}

void Calculator::Read() {
    cout << "--- Введення Першого Операнда ---" << endl;
    operand1.Read();
    cout << "--- Введення Другого Операнда ---" << endl;
    operand2.Read();
}

void Calculator::Display() const {
    cout << toString();
}

string Calculator::toString() const {
    stringstream sout;
    sout << "Операнд 1: " << operand1.toString() << endl;
    sout << "Операнд 2: " << operand2.toString() << endl;
    return sout.str();
}

Calculator::Fraction Calculator::Add() const {
    Fraction result;
    result.FromDouble(operand1.ToDouble() + operand2.ToDouble());
    return result;
}

Calculator::Fraction Calculator::Sub() const {
    Fraction result;
    result.FromDouble(operand1.ToDouble() - operand2.ToDouble());
    return result;
}

Calculator::Fraction Calculator::Mul() const {
    Fraction result;
    result.FromDouble(operand1.ToDouble() * operand2.ToDouble());
    return result;
}

bool Calculator::IsEqual() const {
    return abs(operand1.ToDouble() - operand2.ToDouble()) < 0.0001;
}

bool Calculator::IsGreater() const {
    return operand1.ToDouble() > operand2.ToDouble();
}

bool Calculator::IsLess() const {
    return operand1.ToDouble() < operand2.ToDouble();
}