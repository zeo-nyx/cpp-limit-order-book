#include <chrono>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>

#include "matching_engine.h"

int main() {
    lob::MatchingEngine engine;

    constexpr std::uint32_t order_count = 10'000;
    constexpr double min_price = 95.0;
    constexpr double max_price = 105.0;

    std::mt19937_64 rng(42ULL);
    std::uniform_int_distribution<int> side_dist(0, 1);
    std::uniform_real_distribution<double> price_dist(min_price, max_price);
    std::uniform_int_distribution<std::uint32_t> qty_dist(1, 500);
    std::bernoulli_distribution market_order_dist(0.20);

    const auto simulation_start = std::chrono::high_resolution_clock::now();

    std::uint64_t order_id = 1;
    std::uint64_t timestamp = 1'700'000'000ULL;

    for (std::uint32_t i = 0; i < order_count; ++i) {
        const lob::Side side = side_dist(rng) == 0 ? lob::Side::BUY : lob::Side::SELL;
        const bool is_market = market_order_dist(rng);
        const lob::OrderType order_type = is_market ? lob::OrderType::MARKET : lob::OrderType::LIMIT;

        double price = 0.0;
        if (order_type == lob::OrderType::LIMIT) {
            price = price_dist(rng);
            price = std::round(price * 100.0) / 100.0;
        }

        const std::uint32_t quantity = qty_dist(rng);

        lob::Order order(order_id++, side, price, quantity, timestamp++, order_type);
        static_cast<void>(engine.submit_order(order));
    }

    const auto simulation_end = std::chrono::high_resolution_clock::now();
    const auto elapsed_us = std::chrono::duration_cast<std::chrono::microseconds>(simulation_end - simulation_start);

    const lob::Metrics metrics = engine.compute_basic_metrics();

    std::cout << "Simulation complete\n";
    std::cout << "Orders processed: " << order_count << '\n';
    std::cout << "Total trades: " << engine.trade_history().size() << '\n';
    std::cout << "Total volume traded: " << metrics.total_volume_traded << '\n';
    std::cout << "Average trade price: " << std::fixed << std::setprecision(4) << metrics.average_trade_price << '\n';
    std::cout << "Final spread: ";
    if (metrics.bid_ask_spread.has_value()) {
        std::cout << *metrics.bid_ask_spread;
    } else {
        std::cout << "N/A";
    }
    std::cout << '\n';
    std::cout << "Execution time: " << elapsed_us.count() << " us\n";

    return 0;
}
