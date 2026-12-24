#pragma once

#include <compare>
#include <cstddef>
#include <cstdint>
#include <list>
#include <map>
#include <optional>
#include <unordered_map>
#include <vector>

namespace exchange {

using OrderId = std::uint64_t;
enum class Side { buy, sell };

struct Price {
    std::int64_t ticks;
    auto operator<=>(const Price&) const = default;
};

struct Quantity {
    std::int64_t lots;
    bool operator==(const Quantity&) const = default;
};

struct Order {
    OrderId id;
    Side side;
    Price price;
    Quantity quantity;
    bool operator==(const Order&) const = default;
};

struct Trade {
    OrderId maker_id;
    OrderId taker_id;
    Price price;
    Quantity quantity;
    bool operator==(const Trade&) const = default;
};

enum class AddResult { added, invalid, duplicate_id, would_match };

// One market, one writer. All access must be serialized by the caller.
class OrderBook {
public:
    OrderBook() = default;
    // A memberwise copy would leave index iterators pointing into the original.
    OrderBook(const OrderBook&) = delete;
    OrderBook& operator=(const OrderBook&) = delete;

    [[nodiscard]] AddResult add_resting(Order order);
    // Match a new limit buy. The caller decides whether to rest the unfilled lots.
    // Invalid orders and duplicate live IDs throw std::invalid_argument.
    [[nodiscard]] std::vector<Trade> match_buy(Order& incoming);
    [[nodiscard]] bool cancel(OrderId id);
    [[nodiscard]] std::optional<Order> find(OrderId id) const;
    [[nodiscard]] std::optional<Order> best_bid() const;
    [[nodiscard]] std::optional<Order> best_ask() const;
    [[nodiscard]] std::size_t size() const { return index_.size(); }

private:
    using Queue = std::list<Order>;
    using Levels = std::map<Price, Queue>;
    struct Location {
        Levels::iterator level;
        Queue::iterator order;
    };

    Levels bids_;
    Levels asks_;
    std::unordered_map<OrderId, Location> index_;
};

}  // namespace exchange
