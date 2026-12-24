#include "exchange/order_book.hpp"

#include <algorithm>
#include <stdexcept>

namespace exchange {

AddResult OrderBook::add_resting(Order order) {
    if (order.id == 0 || order.price.ticks <= 0 || order.quantity.lots <= 0 ||
        (order.side != Side::buy && order.side != Side::sell)) {
        return AddResult::invalid;
    }
    if (index_.contains(order.id)) {
        return AddResult::duplicate_id;
    }

    const bool buy = order.side == Side::buy;
    if ((buy && !asks_.empty() && order.price >= asks_.begin()->first) ||
        (!buy && !bids_.empty() && order.price <= bids_.rbegin()->first)) {
        return AddResult::would_match;
    }

    // Allocate the order first. Splicing it into the FIFO preserves its iterator.
    Queue pending{order};
    Levels& levels = buy ? bids_ : asks_;
    auto [level, created] = levels.try_emplace(order.price);
    try {
        index_.emplace(order.id, Location{level, pending.begin()});
    } catch (...) {
        // An allocation failure must never leave an empty best level.
        if (created) {
            levels.erase(level);
        }
        throw;
    }
    level->second.splice(level->second.end(), pending);
    return AddResult::added;
}

std::vector<Trade> OrderBook::match_buy(Order& incoming) {
    if (incoming.side != Side::buy || incoming.id == 0 || incoming.price.ticks <= 0 ||
        incoming.quantity.lots <= 0 || index_.contains(incoming.id)) {
        throw std::invalid_argument("Expected a valid limit buy with a new order ID");
    }

    // Plan all fills first. If the vector allocation fails, neither side changes.
    std::vector<Trade> trades;
    auto remaining = incoming.quantity.lots;
    for (const auto& [price, queue] : asks_) {
        if (price > incoming.price || remaining == 0) {
            break;
        }
        for (const Order& maker : queue) {
            const auto lots = std::min(remaining, maker.quantity.lots);
            trades.push_back({maker.id, incoming.id, price, Quantity{lots}});
            remaining -= lots;
            if (remaining == 0) {
                break;
            }
        }
    }

    // Each full fill exposes the next maker. A partial fill keeps its FIFO position.
    for (const Trade& trade : trades) {
        Order& maker = asks_.begin()->second.front();
        maker.quantity.lots -= trade.quantity.lots;
        if (maker.quantity.lots == 0) {
            (void)cancel(trade.maker_id);
        }
    }
    incoming.quantity.lots = remaining;
    return trades;
}

bool OrderBook::cancel(OrderId id) {
    const auto entry = index_.find(id);
    if (entry == index_.end()) {
        return false;
    }
    const auto [level, order] = entry->second;
    Levels& levels = order->side == Side::buy ? bids_ : asks_;
    index_.erase(entry);
    level->second.erase(order);
    if (level->second.empty()) {
        levels.erase(level);
    }
    return true;
}

std::optional<Order> OrderBook::find(OrderId id) const {
    const auto entry = index_.find(id);
    if (entry == index_.end()) {
        return std::nullopt;
    }
    return *entry->second.order;
}

std::optional<Order> OrderBook::best_bid() const {
    if (bids_.empty()) {
        return std::nullopt;
    }
    return bids_.rbegin()->second.front();
}

std::optional<Order> OrderBook::best_ask() const {
    if (asks_.empty()) {
        return std::nullopt;
    }
    return asks_.begin()->second.front();
}
}  // namespace exchange
