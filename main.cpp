#include<iostream>
#include<vector>
#include<string>
#include<fstream>
#include "json.hpp"
#include <algorithm>

using json = nlohmann::json;
using namespace std;
struct Stock
{
    string name;
    int quantity;
    float Buyprice;
    float TotalAmountInvested;
};
vector<Stock> portfolio;
void buyStock()
{
    Stock s;

    cout<<"Enter Stock Name :"<<endl;
    cin>>s.name;

    transform(s.name.begin(), s.name.end(), s.name.begin(), ::toupper);

    cout<<"Enter Quntity :"<<endl;
    cin>>s.quantity;

    cout<<"Enter Price :"<<endl;
    cin>>s.Buyprice;

    for(int i=0;i<portfolio.size();i++)
    {
        if(portfolio[i].name == s.name)
        {
            portfolio[i].quantity += s.quantity;
            portfolio[i].TotalAmountInvested =  portfolio[i].quantity * portfolio[i].Buyprice ;
            cout<<"Stock Added Succesfully !!!!"<<endl;
            return;
        }
    }

    s.TotalAmountInvested = s.quantity * s.Buyprice ;
    portfolio.push_back(s);

    cout<<"Stock Added Sucessfully...."<<endl;
    cout<<"--------------------"<<endl;

}
void TotalInvestment()
{
    if(portfolio.size() == 0)
    {
        cout<<"No Stocks in Portfolio"<<endl;
        return;
    }

    float total = 0;

    for(int i = 0;i < portfolio.size(); i++)
    {
        total += portfolio[i].TotalAmountInvested;
    }

    cout<<"Total Portfolio Investment : "<<total<<endl;
    cout<<"---------------------------"<<endl;

}
void ViewStocks()
{
    


    if(portfolio.size()==0)
    {
        cout<<"No Stocks in Portfolio"<<endl;
        return;
    
    }
    for(int i=0;i<portfolio.size();i++)
    {


        cout<<"Stock : "<<portfolio[i].name<<endl;
        cout<<"Quntity : "<<portfolio[i].quantity<<endl;
        cout<<"Buy Price : "<<portfolio[i].Buyprice<<endl;
        cout<<"Total Amount Invested : "<<portfolio[i].TotalAmountInvested<<endl;
        cout<<"--------------------"<<endl;
    }
}
void SellStock()
{
    string name;
    int sellqnty;
    if(portfolio.size() == 0)
    {
        cout<<"No Stocks to Sell"<<endl;
        return;
    }

    cout<<"Enter Stocks to sell :"<<endl;
    cin>>name;

    transform(name.begin(), name.end(), name.begin(), ::toupper);

    for(int i=0; i < portfolio.size(); i++)
    {
        if(portfolio[i].name == name)
        {
            cout<<"Enter Quantity to sell"<<endl;
            cin>>sellqnty;

            if(sellqnty > portfolio[i].quantity)
            {
                cout<<"You don't have that much shares"<<endl;
                return;
            }
            //reduce 
            portfolio[i].quantity -= sellqnty;

            //update total investment
            portfolio[i].TotalAmountInvested = portfolio[i].Buyprice * portfolio[i].quantity ;

            if(portfolio[i].quantity == 0)
            {
                portfolio.erase(portfolio.begin() + i);
                cout<<"All Shares sold. Stock Removed Successfully!!"<<endl;
            }
            else
            {
                cout<<"Shares Sold Successfully"<<endl;
            }
            cout<<"---------------------"<<endl;
            return;

        }
        

    }
    cout<<"Stocks Not Found"<<endl;

}
float getLivePrice(string symbol)
{
    string command =
    "curl -s \"https://www.alphavantage.co/query?function=GLOBAL_QUOTE&symbol=" +
    symbol +
    "&apikey=ADE4ILQ9LF422H7W\" > price.json";

    system(command.c_str());

    ifstream file("price.json");

    if(!file || file.peek() == ifstream::traits_type::eof())
    {
        cout<<"API Error: No data for "<<symbol<<endl;
        return -1;
    }

    json data;
    file >> data;

    if(data.contains("Global Quote") && data["Global Quote"].contains("05. price"))
    {
        string price = data["Global Quote"]["05. price"];
        if(price == "" || price == "0.0000")
        {
            cout<<"Invalid data for "<<symbol<<endl;
            return -1;
        }
        return stof(price);
    }
    cout<<"API Error or limit reached for "<<symbol<<endl;
    return -1;

}
void SearchStock()
{
    

    if(portfolio.size() == 0)
    {
        cout<<"Stock Not Found"<<endl;
        return;

    }

    string name;
    cout<<"Enter Stock Name tO Search"<<endl;
    cin>>name;

    transform(name.begin(), name.end(), name.begin(), ::toupper);

    for(int i=0;i<portfolio.size();i++)
    {
        if(portfolio[i].name == name)
        {
            float currentprice = getLivePrice(portfolio[i].name);
            cout<<"Live Price :"<<currentprice<<endl;
            

            float profit =  (currentprice - portfolio[i].Buyprice) * portfolio[i].quantity ;

            float TotalAmtwtPro = portfolio[i].TotalAmountInvested + profit;
            cout<<"Stock Found !!!"<<endl;
            cout<<"Stock :"<<portfolio[i].name<<endl;
            cout<<"Quantity :"<<portfolio[i].quantity<<endl;
            cout<<"Buy Price :"<<portfolio[i].Buyprice<<endl;
            cout<<"Total Amount Invested :"<<portfolio[i].TotalAmountInvested<<endl;
            cout<<"Toatl Returns :"<<TotalAmtwtPro<<endl;
            cout<<"------------------------"<<endl;
            return;
        }

    }
    cout<<"Stock Not Found"<<endl;
    
}

void saveportfolio()
{
    ofstream file("portfolio.txt");

    for(int i=0;i<portfolio.size();i++)
    {
        file<<portfolio[i].name<<" "
            <<portfolio[i].quantity<<" "
            <<portfolio[i].Buyprice<<" "
            <<portfolio[i].TotalAmountInvested<<endl;
    }
    file.close();

}
void Loadportfolio()
{
    portfolio.clear();
    ifstream file("portfolio.txt");

    if(!file)
    return;

    Stock s;

    while(file >> s.name >> s.quantity >> s.Buyprice >> s.TotalAmountInvested)
    {
        portfolio.push_back(s);

    }
    file.close();


}
void PortfolioSummry()
{
    if(portfolio.size() == 0)
    {
        cout<<"Portfolio is Empty"<<endl;
    }
    int TotalStocks = portfolio.size();
    int totalshares = 0;
    float totalinvestment = 0;
    for(int i=0;i< portfolio.size();i++)
    {
        totalshares += portfolio[i].quantity ;
        totalinvestment += portfolio[i].TotalAmountInvested ;
    }

    cout<<"!!! Portfolio Summary !!! "<<endl;
    cout<<"----------------------- "<<endl;
    cout<<"Total Stocks Purchased : "<<TotalStocks<<endl;;
    cout<<"Total No. of Shares :"<<totalshares<<endl;
    cout<<"Total Invested Amount :"<<totalinvestment<<endl;
    cout<<"------------------------"<<endl;
}
void LivePortfolioDashboard()
{
    if(portfolio.size() == 0)
    {
        cout<<"Portfolio is empty"<<endl;
        return;
    }

    cout<<"\n===== LIVE PORTFOLIO DASHBOARD =====\n";
    cout<<"Stock\tQty\tBuy\tLive\tProfit\n";
    cout<<"-------------------------------------------\n";

    for(int i = 0; i < portfolio.size(); i++)
    {
        float livePrice = getLivePrice(portfolio[i].name);
        if(livePrice == -1)
        {
            cout<<portfolio[i].name<<"\t"
                <<portfolio[i].quantity<<"\t"
                <<portfolio[i].Buyprice<<"\t"
                <<"N/A\tN/A"
                <<endl;
            continue;
        }
        float profit =
        (livePrice - portfolio[i].Buyprice) * portfolio[i].quantity;

        cout<<portfolio[i].name<<"\t"
            <<portfolio[i].quantity<<"\t"
            <<portfolio[i].Buyprice<<"\t"
            <<livePrice<<"\t"
            <<profit<<endl;
}

    cout<<"-------------------------------------------\n";
}

int main()
{
    Loadportfolio();

    int choice;
    while(true)
    {
        cout<<"Stock Portfolio Tracker " <<endl;

        cout<<"1. Buy Stocks "<<endl;
        cout<<"2. View Stocks"<<endl;
        cout<<"3. Sell Stock"<<endl;
        cout<<"4. Search Stock"<<endl;
        cout<<"5. Total Amount Invested"<<endl;
        cout<<"6. Portfolio Summary"<<endl;
        cout<<"7. Dash Board :"<<endl;
        cout<<"8. Exit"<<endl;

        cout<<"Enter your Choice :"<<endl;
        cin>>choice;

        if(choice == 1)
        {
            buyStock();
        }
        else if(choice == 2)
        {
            ViewStocks();
        }
        else if(choice == 3)
        {
            SellStock();
        }
        else if(choice == 4)
        {
            SearchStock();
            
        }
        else if(choice == 5)
        {
            TotalInvestment();
            
        }
        else if(choice == 6)
        {
            PortfolioSummry();
        }
       else if(choice == 7)
        {
            LivePortfolioDashboard();
        }
        else if(choice == 8)
        {
            saveportfolio();
            break;
        }

    }
    return 0;
}