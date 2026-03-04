#pragma once
#include <string>

class Calculator {
public:
    class Fraction {
    public:
        class LongLong {
        private:
            long high;           // старша частина
            unsigned long low;   // молодша частина

        public:
            // Методи доступу
            long GetHigh() const { return high; }
            bool SetHigh(long h);
            unsigned long GetLow() const { return low; }
            bool SetLow(unsigned long l);

            // Обов'язкові методи
            bool Init(long h, unsigned long l);
            void Read();
            void Display() const;
            std::string toString() const;

            // Допоміжні методи для математики
            long long ToStandardLongLong() const;
            void FromStandardLongLong(long long val);
        };

    private:
        LongLong whole;               // ціла частина
        unsigned short fractional;    // дробова частина (до 4 знаків, тобто < 10000)

    public:
        // Методи доступу
        LongLong GetWhole() const { return whole; }
        void SetWhole(LongLong w);
        unsigned short GetFractional() const { return fractional; }
        bool SetFractional(unsigned short f);

        // Обов'язкові методи
        bool Init(long h, unsigned long l, unsigned short f);
        void Read();
        void Display() const;
        std::string toString() const;

        // Допоміжні методи для математики
        double ToDouble() const;
        void FromDouble(double val);
    };

private:
    Fraction operand1;
    Fraction operand2;

public:
    // Методи доступу
    Fraction GetOperand1() const { return operand1; }
    void SetOperand1(Fraction f) { operand1 = f; }
    Fraction GetOperand2() const { return operand2; }
    void SetOperand2(Fraction f) { operand2 = f; }

    // Обов'язкові методи
    bool Init(Fraction f1, Fraction f2);
    void Read();
    void Display() const;
    std::string toString() const;

    // Арифметичні операції
    Fraction Add() const;
    Fraction Sub() const;
    Fraction Mul() const;
    
    // Операції порівняння
    bool IsEqual() const;
    bool IsGreater() const;
    bool IsLess() const;
};