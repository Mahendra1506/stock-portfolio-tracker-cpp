#include <iostream>
#include <cstdlib>

int main()
{
    std::cout << "Fetching stock price..." << std::endl;

    system("curl \"https://www.alphavantage.co/query?function=GLOBAL_QUOTE&symbol=IBM&apikey=ADE4ILQ9LF422H7W\" > price.json");

    std::cout << "Data saved to price.json" << std::endl;

    return 0;
}