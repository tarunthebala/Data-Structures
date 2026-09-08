/*
* Author: Tarun Balasubramaniam
* Assignment Title: Equation Solver
* Assignment Description: This program solves equations from input.
* Due Date: 9/6/2026
* Date Created: 9/6/2026
* Date Last Modified: 9/6/2026
*/
#include <iostream>
#include <string>
#include <iomanip>
#include <cmath>
#include <algorithm>

using namespace std;

// Struct to store equation parameters
struct obj {
    int a;
    int b;
    string var;
};

// description: computes the GCD
//              of two integers using Euclidean algorithm    
// return: long long                                         
// precondition: a and b are valid integers                  
// postcondition: returns the non negative greatest common   
//                divisor of |a| and |b|                     
long long gcd(long long a, long long b) {
    a = abs(a);
    b = abs(b);
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// description: parses one side of an equation string into obj    
// return: obj                                               
// precondition: side is a valid equation side with no spaces
// postcondition: returns obj
obj parseSide(const string& side) {
    obj result = { 0, 0, "x" };  

    size_t i = 0;
    size_t n = side.length();

    while (i < n) {
        int sign = 1;

        if (side[i] == '+') {
            sign = 1;
            i++;
        }
        else if (side[i] == '-') {
            sign = -1;
            i++;
        }

        int num = 0;
        bool has_digits = false;
        while (i < n && isdigit(side[i])) {
            has_digits = true;
            num = num * 10 + (side[i] - '0');
            i++;
        }

        if (i < n && side[i] == 'x') {
            i++;
            if (!has_digits) {
                num = 1;
            }
            result.a += sign * num;
        }
        else {
            result.b += sign * num;
        }
    }

    return result;
}

// description: solves reduced linear equation ax = b and    
//              outputs decimal and reduced mixed number     
// return: void                                              
// precondition: eq holds reduced form coefficients a and b  
// postcondition: prints solution status, decimal value, and 
//                reduced mixed number to standard 
void solveEquation(const obj& eq) {
    // Exceptional Cases
    if (eq.a == 0) {
        if (eq.b == 0) {
            cout << "Infinitely many solutions" << endl;
        }
        else {
            cout << "No solution" << endl;
        }
        return;
    }

    //Decimal solution
    double decimal_sol = static_cast<double>(eq.b) / static_cast<double>(eq.a);
    cout << fixed << setprecision(5);
    cout << "Decimal: " << decimal_sol << endl;

    //Exact reduced mixed number solution
    long long num = eq.b;
    long long den = eq.a;

    if (den < 0) {
        num = -num;
        den = -den;
    }

    bool is_negative = (num < 0);
    long long abs_num = abs(num);

    long long g = gcd(abs_num, den);
    abs_num /= g;
    den /= g;

    long long whole = abs_num / den;
    long long rem = abs_num % den;

    cout << "Mixed number: ";

    if (is_negative) {
        cout << "-";
    }

    if (whole == 0 && rem == 0) {
        cout << "0";
    }
    else if (whole == 0) {
        cout << rem << "/" << den;
    }
    else if (rem == 0) {
        cout << whole;
    }
    else {
        cout << whole << " " << rem << "/" << den;
    }
    cout << endl;
}

int main() {
    //data abstraction
    string equation;
    string clean_eq = "";
    obj final_eq;
    
    //input
    getline(cin, equation);

    //process
    for (char c : equation) {
        if (!isspace(c)) {
            clean_eq += c;
        }
    }

    size_t eq_pos = clean_eq.find('=');

    string left_str = clean_eq.substr(0, eq_pos);
    string right_str = clean_eq.substr(eq_pos + 1);

    // Parse left and right expressions
    obj left = parseSide(left_str);
    obj right = parseSide(right_str);

    // Combine left and right
    
    final_eq.a = left.a - right.a;
    final_eq.b = right.b - left.b;
    final_eq.var = "x";

    //output
    solveEquation(final_eq);

    // Assumptions: 
// 		It is assumed that the user will input 1 function at a times
// 		It is assumed that the user will only input equations
//      with variable "x"
// 		It is assumed that, only '+' and '-' and '='
//      will be the only signage in the equation
    return 0;
}
