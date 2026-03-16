#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <map>
#include <vector>

class BitcoinExchange
{
private:
    std::map<std::string, float> map;
public:
    BitcoinExchange(std::ifstream &data);
    ~BitcoinExchange();

    void search_val(std::string);
    void print_database() const;
    void graph() const;
};

bool valid_date(std::string s);