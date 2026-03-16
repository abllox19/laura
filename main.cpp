#include "BitcoinExchange.hpp"

int main(int ac, char **av)
{
    if (ac != 2)
    {
        std::cout << "vous devez donner un ficher" << std::endl;   
        return 0;
    }
    
    std::ifstream data(av[1]);
    
    if (!data.is_open())
    {
        std::cout << "Le ficher " << av[1] << " est introuvable !" << std::endl;
        return 0;
    }
    BitcoinExchange base(data);
    std::string str;
    while (true)
    {
		std::cout << "faite une commande : ";
        std::getline(std::cin, str);
		if (std::cin.eof() || str == "exit")
		{
			std::cout << "EXIT !" << std::endl;
			break;
		}
        if (str == "data")
            base.print_database();
        else if (str == "graph")
            base.graph();
        if (str.size() >= 4 && str.substr(str.size() -4) == ".csv"){
            std::ifstream txt(str.c_str());
            if (!txt.is_open())
            {
                std::cout << "Le ficher " << str << " est introuvable !" << std::endl;
                continue;
            }
            std::getline(txt, str);
            while (std::getline(txt, str))
                base.search_val(str);
        }
        else
            base.search_val(str);
    }
}