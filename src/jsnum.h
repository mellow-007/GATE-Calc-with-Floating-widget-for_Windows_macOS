// JavaScript-compatible number formatting and parsing.
#pragma once
#include <string>
namespace js {
std::string toString(double v);              // Number.prototype.toString
std::string toFixed(double v, int digits);   // exact ties round away from zero
std::string toPrecision(double v, int p);
double parseFloat(const std::string& s);
double toNumber(const std::string& s);       // Number(s)
}
