#include "exchange/order_book.hpp"

#include <gtest/gtest.h>
#include <stdexcept>

namespace exchange {
namespace {

Order bid(OrderId id, std::int64_t ticks = 100) {
    return {id, Side::buy, Price{ticks}, Quantity{3}};
}

Order ask(OrderId id, std::int64_t ticks = 110) {
    return {id, Side::sell, Price{ticks}, Quantity{2}};
}

TEST(OrderBook, EmptyBookHasNoQuotes) {
    OrderBook book;
    EXPECT_FALSE(book.best_bid());
    EXPECT_FALSE(book.best_ask());
    EXPECT_FALSE(book.find(1));
    EXPECT_FALSE(book.cancel(1));
    EXPECT_EQ(book.size(), 0u);
}

TEST(OrderBook, BetterPricesWinAndCancellationRevealsNextLevel) {
    OrderBook book;
    ASSERT_EQ(book.add_resting(bid(1)), AddResult::added);
    ASSERT_EQ(book.add_resting(ask(2)), AddResult::added);
    ASSERT_EQ(book.add_resting(bid(3, 102)), AddResult::added);
    ASSERT_EQ(book.add_resting(ask(4, 105)), AddResult::added);
    EXPECT_EQ(book.best_bid(), bid(3, 102));
    EXPECT_EQ(book.best_ask(), ask(4, 105));
    ASSERT_TRUE(book.cancel(3));
    ASSERT_TRUE(book.cancel(4));
    EXPECT_EQ(book.best_bid(), bid(1));
    EXPECT_EQ(book.best_ask(), ask(2));
}

TEST(OrderBook, ArrivalOrderBreaksTiesOnBothSides) {
    OrderBook book;
    for (Order order : {bid(9), ask(8), bid(1), ask(2)}) {
        ASSERT_EQ(book.add_resting(order), AddResult::added);
    }
    EXPECT_EQ(book.best_bid(), bid(9));
    EXPECT_EQ(book.best_ask(), ask(8));
    ASSERT_TRUE(book.cancel(9));
    ASSERT_TRUE(book.cancel(8));
    EXPECT_EQ(book.best_bid(), bid(1));
    EXPECT_EQ(book.best_ask(), ask(2));
}

TEST(OrderBook, MiddleCancellationPreservesNeighbors) {
    OrderBook book;
    for (Order order : {ask(1), ask(2), ask(3)}) {
        ASSERT_EQ(book.add_resting(order), AddResult::added);
    }
    ASSERT_TRUE(book.cancel(2));
    EXPECT_FALSE(book.cancel(2));
    EXPECT_FALSE(book.find(2));
    EXPECT_EQ(book.size(), 2u);
    EXPECT_EQ(book.best_ask(), ask(1));
    ASSERT_TRUE(book.cancel(1));
    EXPECT_EQ(book.best_ask(), ask(3));
    ASSERT_TRUE(book.cancel(3));
    EXPECT_FALSE(book.best_ask());
}

TEST(OrderBook, DuplicateLiveIdsCannotOverwriteEitherSide) {
    OrderBook book;
    ASSERT_EQ(book.add_resting(bid(7)), AddResult::added);
    EXPECT_EQ(book.add_resting(bid(7, 101)), AddResult::duplicate_id);
    EXPECT_EQ(book.add_resting(ask(7)), AddResult::duplicate_id);
    EXPECT_EQ(book.find(7), bid(7));
    EXPECT_FALSE(book.best_ask());
    EXPECT_EQ(book.size(), 1u);
}

TEST(OrderBook, InvalidInputLeavesBookEmpty) {
    OrderBook book;
    for (Order order : {bid(0), bid(1, 0), ask(2, -1),
                        Order{3, Side::buy, Price{100}, Quantity{0}},
                        Order{4, Side::sell, Price{101}, Quantity{-1}},
                        Order{5, static_cast<Side>(42), Price{100}, Quantity{1}}}) {
        EXPECT_EQ(book.add_resting(order), AddResult::invalid);
    }
    EXPECT_EQ(book.size(), 0u);
    EXPECT_FALSE(book.best_ask());
    EXPECT_FALSE(book.best_bid());
}

TEST(OrderBook, CrossingOrEqualPricesRequireMatching) {
    OrderBook book;
    ASSERT_EQ(book.add_resting(bid(1)), AddResult::added);
    ASSERT_EQ(book.add_resting(ask(2)), AddResult::added);
    for (Order order : {bid(3, 110), bid(4, 111), ask(5, 100), ask(6, 99)}) {
        EXPECT_EQ(book.add_resting(order), AddResult::would_match);
        EXPECT_FALSE(book.find(order.id));
    }
    EXPECT_EQ(book.size(), 2u);
    EXPECT_EQ(book.best_bid(), bid(1));
    EXPECT_EQ(book.best_ask(), ask(2));
}

TEST(OrderBook, BuySweepsCheapestAsksInArrivalOrderAtMakerPrices) {
    OrderBook book;
    ASSERT_EQ(book.add_resting({3, Side::sell, Price{101}, Quantity{4}}), AddResult::added);
    ASSERT_EQ(book.add_resting({9, Side::sell, Price{100}, Quantity{3}}), AddResult::added);
    ASSERT_EQ(book.add_resting({2, Side::sell, Price{100}, Quantity{5}}), AddResult::added);
    ASSERT_EQ(book.add_resting({4, Side::sell, Price{102}, Quantity{10}}), AddResult::added);

    Order buyer{5, Side::buy, Price{101}, Quantity{10}};
    const std::vector<Trade> expected{
        {9, 5, Price{100}, Quantity{3}},
        {2, 5, Price{100}, Quantity{5}},
        {3, 5, Price{101}, Quantity{2}},
    };
    EXPECT_EQ(book.match_buy(buyer), expected);
    EXPECT_EQ(buyer.quantity.lots, 0);
    EXPECT_FALSE(book.find(9));
    EXPECT_FALSE(book.find(2));
    EXPECT_EQ(book.best_ask(), ask(3, 101));
    EXPECT_EQ(book.find(3), ask(3, 101));
    EXPECT_EQ(book.size(), 2u);
}

TEST(OrderBook, BuyStopsAtLimitAndLeavesRemainderWithCaller) {
    OrderBook book;
    ASSERT_EQ(book.add_resting(ask(1, 100)), AddResult::added);
    ASSERT_EQ(book.add_resting(ask(2, 101)), AddResult::added);
    Order buyer = bid(3, 100);
    const auto trades = book.match_buy(buyer);
    ASSERT_EQ(trades.size(), 1u);
    EXPECT_EQ(buyer.quantity.lots, 1);
    EXPECT_FALSE(book.best_bid());
    EXPECT_EQ(book.best_ask(), ask(2, 101));
    EXPECT_TRUE(book.match_buy(buyer).empty());
    EXPECT_EQ(buyer.quantity.lots, 1);
    EXPECT_EQ(book.add_resting(buyer), AddResult::added);
}

TEST(OrderBook, PartialMakerKeepsPriorityUntilExactFill) {
    OrderBook book;
    ASSERT_EQ(book.add_resting(ask(1, 100)), AddResult::added);
    ASSERT_EQ(book.add_resting(ask(2, 100)), AddResult::added);
    Order first{3, Side::buy, Price{100}, Quantity{1}};
    ASSERT_EQ(book.match_buy(first).size(), 1u);
    Order second = bid(4);
    const std::vector<Trade> expected{
        {1, 4, Price{100}, Quantity{1}},
        {2, 4, Price{100}, Quantity{2}},
    };
    EXPECT_EQ(book.match_buy(second), expected);
    EXPECT_EQ(second.quantity.lots, 0);
    EXPECT_FALSE(book.best_ask());
    EXPECT_EQ(book.size(), 0u);
}

TEST(OrderBook, BuyHandlesEmptyAndExhaustedBook) {
    OrderBook book;
    Order buyer = bid(1);
    EXPECT_TRUE(book.match_buy(buyer).empty());
    EXPECT_EQ(buyer, bid(1));
    ASSERT_EQ(book.add_resting(ask(2, 100)), AddResult::added);
    EXPECT_EQ(book.match_buy(buyer).size(), 1u);
    EXPECT_EQ(buyer.quantity.lots, 1);
    EXPECT_EQ(book.size(), 0u);
}

TEST(OrderBook, InvalidBuyCannotConsumeLiquidity) {
    OrderBook book;
    ASSERT_EQ(book.add_resting(ask(1, 100)), AddResult::added);
    for (Order order : {bid(1), bid(0), ask(2), bid(3, 0),
                        Order{4, Side::buy, Price{100}, Quantity{-1}}}) {
        const Order original = order;
        EXPECT_THROW((void)book.match_buy(order), std::invalid_argument);
        EXPECT_EQ(order, original);
        EXPECT_EQ(book.best_ask(), ask(1, 100));
    }
}

TEST(OrderBook, IndexSurvivesGrowthAndRemovalAcrossLevels) {
    OrderBook book;
    for (OrderId id = 1; id <= 4096; ++id) {
        ASSERT_EQ(book.add_resting(bid(id, 100 + id % 16)), AddResult::added);
    }
    for (OrderId id = 4096; id > 0; --id) {
        ASSERT_EQ(book.find(id), bid(id, 100 + id % 16));
        ASSERT_TRUE(book.cancel(id));
    }
    EXPECT_FALSE(book.best_bid());
    EXPECT_EQ(book.size(), 0u);
}

}  // namespace
}  // namespace exchange
