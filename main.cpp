#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
struct MarketTick
{
    /* data */
    long long timestamp;
    double bid;
    double ask;
    int bid_size;
    int ask_size;

    double spread() const
    {
        return ask - bid;
    }

    double midPoint() const
    {
        return (bid + ask) / 2.0;
    }
};

std::vector<MarketTick> readFiles(std::string path)
{

    std::ifstream file(path);
    std::string row;

    std::vector<MarketTick> ticks;

    if (!file)
    {
        std::cerr << "Couldn't open file: " << path << '\n';
        return ticks;
    }
    std::getline(file, row);

    while (std::getline(file, row))
    {
        std::stringstream cell(row);
        std::string timestamp, bid, ask, bid_size, ask_size;

        std::getline(cell, timestamp, ',');
        std::getline(cell, bid, ',');
        std::getline(cell, ask, ',');
        std::getline(cell, bid_size, ',');
        std::getline(cell, ask_size, ',');

        ticks.emplace_back(MarketTick{
            std::stoll(timestamp),
            std::stod(bid),
            std::stod(ask),
            std::stoi(bid_size),
            std::stoi(ask_size)});
    }

    file.close();
    return ticks;
}

void displaySummary(const std::vector<MarketTick> &ticks)
{

    if (ticks.empty())
    {
        std::cout << "No market ticks to summarize.\n";
        return;
    }
    const auto totalTicks = ticks.size();
    double totalSpread = 0;
    double min_mid = ticks[0].midPoint();
    double max_mid = ticks[0].midPoint();

    for (const MarketTick &x : ticks)
    {
        totalSpread = totalSpread + x.spread();
        if (x.midPoint() < min_mid)
        {
            min_mid = x.midPoint();
        }
        if (x.midPoint() > max_mid)
        {
            max_mid = x.midPoint();
        }
    }

    double avgSpread = totalSpread / totalTicks;
    std::cout << "Summary:\n------------------------------" << std::endl;
    std::cout << "Records: " << totalTicks << std::endl;
    std::cout << "Average Spread: " << std::fixed << std::setprecision(4) << avgSpread << '\n';
    std::cout << "Minimum midpoint: " << std::fixed << std::setprecision(4) << min_mid << '\n';
    std::cout << "Maximum midpoint:" << std::fixed << std::setprecision(4) << max_mid << '\n';
}

void printVector(const std::vector<MarketTick> &ticks)
{
    int i = 0;
    for (const MarketTick &x : ticks)
    {
        std::cout << i << " | " << x.timestamp << " | " << x.ask << " | " << x.bid << " | " << x.ask_size << " | " << x.bid_size << " | " << x.spread() << " | " << x.midPoint() << std::endl;
        i++;
    }
}

int main()
{
    std::cout << "Market Data Engine\n";
    std::vector<MarketTick> ticks = readFiles("./data.csv");

    // printVector(ticks);

    displaySummary(ticks);

    return 0;
}

// clang++ -std=c++17 -o my_program main.cpp
