#include <gtest/gtest.h>
#include "headers/Vector.hpp"

TEST(VectorConstructor, DefaultConstructorCreatesEmptyVector)
{
    const Vector< int > v;
    EXPECT_EQ(0, v.size());
    EXPECT_EQ(0, v.capacity());
    EXPECT_TRUE(v.empty());
}

TEST(VectorConstructor, SizeConstructorCreatesCorrectSize)
{
    const Vector< int > v(5, 0);
    EXPECT_EQ(5, v.size());
    EXPECT_FALSE(v.empty());
}

TEST(VectorConstructor, SizeConstructorInitializesValues)
{
    const Vector< int > v(3, 42);
    EXPECT_EQ(42, v.at(0));
    EXPECT_EQ(42, v.at(1));
    EXPECT_EQ(42, v.at(2));
}

TEST(VectorConstructor, RangeConstructorCreatesCorrectSize)
{
    int arr[] = { 1, 2, 3, 4, 5 };
    const Vector< int > v( arr, arr + 5 );
    EXPECT_EQ(5, v.size());
}

TEST(VectorConstructor, RangeConstructorCopiesValues)
{
    int arr[] = { 10, 20, 30 };
    const Vector< int > v( arr, arr + 3 );
    EXPECT_EQ(10, v.at(0));
    EXPECT_EQ(20, v.at(1));
    EXPECT_EQ(30, v.at(2));
}

TEST(VectorConstructor, RangeConstructorEmptyRange)
{
    int arr[] = { 1, 2, 3 };
    const Vector< int > v( arr, arr );
    EXPECT_EQ(0, v.size());
    EXPECT_TRUE(v.empty());
}

TEST(VectorConstructor, CopyConstructorCopiesSize)
{
    Vector< int > original(3, 7);
    const Vector< int > other(original);
    EXPECT_EQ(original.size(), other.size());
}

TEST(VectorConstructor, CopyConstructorCopiesValues)
{
    Vector< int > original(3, 7);
    const Vector< int > other(original);
    EXPECT_EQ(7, other.at(0));
    EXPECT_EQ(7, other.at(1));
    EXPECT_EQ(7, other.at(2));
}

TEST(VectorConstructor, CopyConstructorIsDeep)
{
    Vector< int > original(3, 7);
    Vector< int > other(original);
    other.pushBack(99);
    EXPECT_EQ(3, original.size());
}

TEST(VectorAssignment, AssignmentCopiesValues)
{
    Vector< int > a(3, 1);
    Vector< int > b(2, 9);
    b = a;
    EXPECT_EQ(3, b.size());
    EXPECT_EQ(1, b.at(0));
    EXPECT_EQ(1, b.at(1));
    EXPECT_EQ(1, b.at(2));
}

TEST(VectorAssignment, SelfAssignmentIsSafe)
{
    Vector< int > v(3, 5);
    v = v;
    EXPECT_EQ(3, v.size());
    EXPECT_EQ(5, v.at(0));
}

TEST(VectorAssignment, AssignmentToLargerVector)
{
    Vector< int > a(2, 1);
    Vector< int > b(10, 9);
    b = a;
    EXPECT_EQ(2, b.size());
    EXPECT_EQ(1, b.at(0));
}

TEST(VectorPushBack, PushBackIncreasesSize)
{
    Vector< int > v;
    v.pushBack(10);
    EXPECT_EQ(1, v.size());
}

TEST(VectorPushBack, PushBackStoresValue)
{
    Vector< int > v;
    v.pushBack(42);
    EXPECT_EQ(42, v.at(0));
}

TEST(VectorPushBack, PushBackTriggersReserve)
{
    Vector< int > v(1, 0);
    const std::size_t oldCapacity = v.capacity();
    v.pushBack(99);
    EXPECT_GT(v.capacity(), oldCapacity);
}

TEST(VectorPushBack, PushBackMultipleValues)
{
    Vector< int > v;
    v.pushBack(1);
    v.pushBack(2);
    v.pushBack(3);
    EXPECT_EQ(3, v.size());
    EXPECT_EQ(1, v.at(0));
    EXPECT_EQ(2, v.at(1));
    EXPECT_EQ(3, v.at(2));
}

TEST(VectorPopBack, PopBackDecreasesSize)
{
    Vector< int > v;
    v.pushBack(10);
    v.pushBack(20);
    v.popBack();
    EXPECT_EQ(1, v.size());
}

TEST(VectorPopBack, PopBackRemovesLastValue)
{
    Vector< int > v;
    v.pushBack(10);
    v.pushBack(20);
    v.popBack();
    EXPECT_EQ(10, v.at(0));
}

TEST(VectorInsert, InsertIncreasesSize)
{
    Vector< int > v;
    v.pushBack(10);
    v.pushBack(30);
    v.insert( v.begin() + 1, 20 );
    EXPECT_EQ(3, v.size());
}

TEST(VectorInsert, InsertStoresValue)
{
    Vector< int > v;
    v.pushBack(10);
    v.pushBack(30);
    v.insert( v.begin() + 1, 20 );
    EXPECT_EQ(20, v.at(1));
}

TEST(VectorInsert, InsertShiftsElements)
{
    Vector< int > v;
    v.pushBack(10);
    v.pushBack(30);
    v.insert( v.begin() + 1, 20 );
    EXPECT_EQ(10, v.at(0));
    EXPECT_EQ(20, v.at(1));
    EXPECT_EQ(30, v.at(2));
}

TEST(VectorInsert, InsertAtBegin)
{
    Vector< int > v;
    v.pushBack(20);
    v.pushBack(30);
    v.insert( v.begin(), 10 );
    EXPECT_EQ(10, v.at(0));
    EXPECT_EQ(20, v.at(1));
    EXPECT_EQ(30, v.at(2));
}

TEST(VectorInsert, InsertAtEnd)
{
    Vector< int > v;
    v.pushBack(10);
    v.pushBack(20);
    v.insert( v.end(), 30 );
    EXPECT_EQ(30, v.at(2));
}

TEST(VectorErase, EraseDecreasesSize)
{
    Vector< int > v;
    v.pushBack(10);
    v.pushBack(20);
    v.pushBack(30);
    v.erase( v.begin() + 1 );
    EXPECT_EQ(2, v.size());
}

TEST(VectorErase, EraseRemovesCorrectValue)
{
    Vector< int > v;
    v.pushBack(10);
    v.pushBack(20);
    v.pushBack(30);
    v.erase( v.begin() + 1 );
    EXPECT_EQ(10, v.at(0));
    EXPECT_EQ(30, v.at(1));
}

TEST(VectorErase, EraseAtBegin)
{
    Vector< int > v;
    v.pushBack(10);
    v.pushBack(20);
    v.pushBack(30);
    v.erase( v.begin() );
    EXPECT_EQ(20, v.at(0));
    EXPECT_EQ(30, v.at(1));
}

TEST(VectorReserve, ReserveIncreasesCapacity)
{
    Vector< int > v;
    v.reserve(10);
    EXPECT_EQ(10, v.capacity());
}

TEST(VectorReserve, ReserveDoesNotChangeSize)
{
    Vector< int > v(3, 1);
    v.reserve(10);
    EXPECT_EQ(3, v.size());
}

TEST(VectorReserve, ReservePreservesValues)
{
    Vector< int > v;
    v.pushBack(1);
    v.pushBack(2);
    v.pushBack(3);
    v.reserve(20);
    EXPECT_EQ(1, v.at(0));
    EXPECT_EQ(2, v.at(1));
    EXPECT_EQ(3, v.at(2));
}

TEST(VectorReserve, ReserveSmallerDoesNothing)
{
    Vector< int > v;
    v.reserve(10);
    v.reserve(5);
    EXPECT_EQ(10, v.capacity());
}

TEST(VectorResize, ResizeIncreasesSize)
{
    Vector< int > v(3, 1);
    v.resize(6, 2);
    EXPECT_EQ(6, v.size());
}

TEST(VectorResize, ResizeInitializesNewValues)
{
    Vector< int > v(3, 1);
    v.resize(6, 2);
    EXPECT_EQ(2, v.at(3));
    EXPECT_EQ(2, v.at(4));
    EXPECT_EQ(2, v.at(5));
}

TEST(VectorResize, ResizeDecreasesSize)
{
    Vector< int > v(6, 1);
    v.resize(3);
    EXPECT_EQ(3, v.size());
}

TEST(VectorResize, ResizePreservesExistingValues)
{
    Vector< int > v;
    v.pushBack(10);
    v.pushBack(20);
    v.pushBack(30);
    v.resize(5, 0);
    EXPECT_EQ(10, v.at(0));
    EXPECT_EQ(20, v.at(1));
    EXPECT_EQ(30, v.at(2));
}

TEST(VectorClear, ClearResetsSize)
{
    Vector< int > v(5, 1);
    v.clear();
    EXPECT_EQ(0, v.size());
    EXPECT_TRUE(v.empty());
}

TEST(VectorClear, ClearDoesNotFreeCapacity)
{
    Vector< int > v;
    v.reserve(10);
    v.clear();
    EXPECT_EQ(10, v.capacity());
}

TEST(VectorIterator, BeginPointsToFirstElement)
{
    Vector< int > v;
    v.pushBack(10);
    v.pushBack(20);
    EXPECT_EQ(10, *v.begin());
}

TEST(VectorIterator, EndPointsPastLastElement)
{
    Vector< int > v;
    v.pushBack(10);
    v.pushBack(20);
    EXPECT_EQ(20, *( v.end() - 1 ));
}

TEST(VectorIterator, IteratorTraversal)
{
    Vector< int > v;
    v.pushBack(1);
    v.pushBack(2);
    v.pushBack(3);
    Vector< int >::iterator it = v.begin();
    EXPECT_EQ(1, *it);
    ++it;
    EXPECT_EQ(2, *it);
    ++it;
    EXPECT_EQ(3, *it);
}

TEST(VectorIterator, ReverseIteratorTraversal)
{
    Vector< int > v;
    v.pushBack(1);
    v.pushBack(2);
    v.pushBack(3);
    Vector< int >::reverse_iterator it = v.rbegin();
    EXPECT_EQ(3, *it);
    ++it;
    EXPECT_EQ(2, *it);
    ++it;
    EXPECT_EQ(1, *it);
}

TEST(VectorIterator, ReverseIteratorReachesRend)
{
    Vector< int > v;
    v.pushBack(1);
    v.pushBack(2);
    v.pushBack(3);
    Vector< int >::reverse_iterator it = v.rbegin();
    ++it;
    ++it;
    ++it;
    EXPECT_TRUE(it == v.rend());
}

TEST(VectorSize, SizeAndCapacityAndEmpty)
{
    Vector< int > v;
    EXPECT_EQ(0, v.size());
    EXPECT_EQ(0, v.capacity());
    EXPECT_TRUE(v.empty());
    v.pushBack(1);
    EXPECT_EQ(1, v.size());
    EXPECT_FALSE(v.empty());
}

TEST(VectorMaxSize, MaxSizeIsPositive)
{
    const Vector< int > v;
    EXPECT_GT(v.maxSize(), static_cast< std::size_t >(0));
}

int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
