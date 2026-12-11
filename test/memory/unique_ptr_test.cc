#include <gtest/gtest.h>
#include <ker/memory/unique_ptr.h>

#include <string>
#include <type_traits>
#include <vector>

namespace ker {
namespace memory {
struct Resource {
    Resource(int& counter) : counter_(counter) {
        counter_++;
    }
    ~Resource() {
        counter_--;
    }
    int& counter_;
};

struct Resource_deleter {
    Resource_deleter() = default;
    void operator()(Resource* ptr) const {
        ptr->counter_--;
        delete ptr;
    }
};

class unique_ptr_test : public testing::Test {
protected:
};

TEST(unique_ptr_test, constructor) {
    int counter = 0;
    {
        ker::memory::unique_ptr<Resource> ptr(new Resource(counter));
        EXPECT_EQ(counter, 1);
    }
    EXPECT_EQ(counter, 0);
}

TEST(unique_ptr_test, null_constructor) {
    int counter = 0;
    {
        ker::memory::unique_ptr<Resource> ptr(nullptr);
        EXPECT_EQ(counter, 0);
    }
    EXPECT_EQ(counter, 0);
}

TEST(unique_ptr_test, move_constructor) {
    int counter = 0;
    ker::memory::unique_ptr<Resource> ptr_1(new Resource(counter));
    EXPECT_EQ(counter, 1);
    {
        ker::memory::unique_ptr<Resource> ptr_2(std::move(ptr_1));
        EXPECT_EQ(counter, 1);
    }
    EXPECT_EQ(counter, 0);
}

TEST(unique_ptr_test, deleter_constructor) {

}

TEST(unique_ptr_test, operators) {
    static_assert(!std::is_copy_constructible_v<ker::memory::unique_ptr<int>>);
    static_assert(!std::is_copy_assignable_v<ker::memory::unique_ptr<int>>);
    static_assert(std::is_move_constructible_v<ker::memory::unique_ptr<int>>);
    static_assert(std::is_move_assignable_v<ker::memory::unique_ptr<int>>);
}
}  // namespace memory
}  // namespace ker
