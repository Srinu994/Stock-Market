#include "../include/Stock.h"

Stock::Stock(const std::string& sym, const std::string& nm, 
             const std::vector<double>& prc, double current)
    : symbol(sym), name(nm), prices(prc), currentPrice(current) {
}

