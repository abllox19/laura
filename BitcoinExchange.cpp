/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abllox <abllox@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/11 20:08:08 by asoumare          #+#    #+#             */
/*   Updated: 2026/03/15 17:51:08 by abllox           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include <cstdio>

BitcoinExchange::~BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(std::ifstream& txt)
{
    std::string str;
    while (std::getline(txt, str))
    {
        if (str.size() < 12 || str[10] != ',')
            continue;

        std::string key = str.substr(0, 10);
        std::string valueStr = str.substr(11);
        if (!valid_date(key))
            continue;
        float value = static_cast<float>(std::atof(valueStr.c_str()));
        map[key] = value;
    }
}

bool isInt(std::string t)
{
    bool point = false;
    for (size_t i = 0; i < t.size(); i++)
    {
        if (!std::isdigit(t[i]) && t[i] != '.' && t[i] != ' ')
            return false;
        if (t[i] == '.')
        {
            if (point == false)
                point = true;
            else
                return false;         
        }
    }
    return true;
}
void BitcoinExchange::search_val(std::string str)
{
    if (!valid_date(str))
    {
        std::cout << "Error: mauvaise input => " << str << std::endl;
        return;
    }

    std::map<std::string, float>::const_iterator it = map.find(str);

    if (it == map.end())
    {
        it = map.lower_bound(str);

        if (it == map.begin())
        {
            std::cout << "Error: je n'ai pas cette donnée" << std::endl;
            return;
        }

        if (it == map.end() || it->first != str)
            --it;
    }

    std::cout << str << " => " << it->second << std::endl;
}


bool valid_date(std::string s)
{
    if (s.size() < 10)
        return false;
    if (s[4] != '-' || s[7] != '-')
        return false;
    std::string year = s.substr(0, 3);
    std::string mois = s.substr(5, 6);
    std::string days = s.substr(8, 9);
    if (atoi(year.c_str()) <= 0 || atoi(mois.c_str()) <= 0 || atoi(days.c_str()) <= 0)
        return false;
    if (atoi(year.c_str()) <= 0 || atoi(mois.c_str()) <= 0 || atoi(days.c_str()) <= 0)
        return false;
    if (atoi(year.c_str()) > 2025 || atoi(mois.c_str()) > 12 || atoi(days.c_str()) > 31)
        return false;
    if (atoi(mois.c_str()) == 4 || atoi(mois.c_str()) == 6 || atoi(mois.c_str()) == 9 || atoi(mois.c_str()) == 11)
        if (atoi(days.c_str()) == 31)
            return false;
    if (atoi(mois.c_str()) == 2 && atoi(days.c_str()) > 28)
        return false;
    return true;
}

void BitcoinExchange::print_database() const
{
    std::map<std::string, float>::const_iterator it;

    for (it = map.begin(); it != map.end(); ++it)
        std::cout << it->first << " => " << it->second << std::endl;
}


void BitcoinExchange::graph() const
{
    FILE* gnuplot = popen("gnuplot -persistent", "w");

    if (!gnuplot)
    {
        std::cout << "Erreur: gnuplot non disponible." << std::endl;
        return;
    }

    fprintf(gnuplot, "set title 'Bitcoin Price History'\n");
    fprintf(gnuplot, "set xlabel 'Date'\n");
    fprintf(gnuplot, "set ylabel 'Price'\n");
    fprintf(gnuplot, "set xdata time\n");
    fprintf(gnuplot, "set timefmt '%%Y-%%m-%%d'\n");
    fprintf(gnuplot, "set format x '%%Y'\n");
    fprintf(gnuplot, "set grid\n");
    fprintf(gnuplot, "plot '-' using 1:2 with lines title 'BTC Price'\n");

    for (std::map<std::string, float>::const_iterator it = map.begin(); it != map.end(); ++it)
    {
        fprintf(gnuplot, "%s %f\n", it->first.c_str(), it->second);
    }

    fprintf(gnuplot, "e\n");
    pclose(gnuplot);
}
