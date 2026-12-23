#include "spinlock.hpp"
#include "wmalloc.hpp"
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <expected>
#include <thread>
#include <vector>

std::expected<void, std::string> spinlock_basic_lock_test() {
    wlock* lock = new wlock; // TODO: change to wmalloc once finished
    LOCK(lock);
    return {};
}

std::expected<void, std::string> spinlock_basic_hold_release_test() {
    wlock* lock = new wlock; // TODO: change to wmalloc once finished
    LOCK(lock);
    UNLOCK(lock);
    if (lock->flag != 0) {
        return std::unexpected("Error: lock has not been unlocked.");
    }
    return {};
}

void worker_single_attempt(wlock* lock) {
    LOCK(lock);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    UNLOCK(lock);
}

std::expected<void, std::string> spinlock_5_thread_test() {
    // TODO: use own thread class when ready
    std::vector<std::thread> threads;
    threads.reserve(1);

    wlock* lock = new wlock; // TODO: change to wmalloc once finished
    LOCK(lock);

    // Create and start the threads
    for (int i = 0; i < 1; i++) {
        threads.emplace_back(worker_single_attempt, lock);
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    UNLOCK(lock);

    // Wait for all threads to finish
    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }

    if (lock->flag != 0) {
        return std::unexpected("Error: lock has not been unlocked.");
    }

    return {};
}

std::expected<void, std::string> spinlock_100_thread_test() {
    return std::unexpected("Error: empty test!");
}

std::expected<void, std::string> mem_init_test() {
    return std::unexpected("Error: empty test!");
}

std::expected<void, std::string> empty_free_test() {
    return std::unexpected("Error: empty test!");
}

std::expected<void, std::string> single_allocation_test() {
    return std::unexpected("Error: empty test!");
}

std::expected<void, std::string> three_chunk_allocation_test() {
    return std::unexpected("Error: empty test!");
}

std::expected<void, std::string> many_chunk_allocation_test() {
    return std::unexpected("Error: empty test!");
}

int main() {
    std::cout << "==============================================\n\033[1mBegin Spinlock Tests\033[0m\n==============================================\n";
    auto res_1 = spinlock_basic_lock_test();
    if (res_1.has_value()) {
        std::cout << "\033[32mPassed spinlock_basic_lock_test\033[0m\n";
    } else {
        std::cout << "\033[0;31mFailed spinlock_basic_lock_test:\033[0m\n\t" << res_1.error() << "\n";
        return -1;
    }
    auto res_2 = spinlock_basic_hold_release_test();
    if (res_2.has_value()) {
        std::cout << "\033[32mPassed spinlock_basic_hold_release_test\033[0m\n";
    } else {
        std::cout << "\033[0;31mFailed spinlock_basic_hold_release_test:\033[0m\n\t" << res_2.error() << "\n";
        return -1;
    }
    auto res_3 = spinlock_5_thread_test();
    if (res_3.has_value()) {
        std::cout << "\033[32mPassed spinlock_5_thread_test\033[0m\n";
    } else {
        std::cout << "\033[0;31mFailed spinlock_5_thread_test:\033[0m\n\t" << res_3.error() << "\n";
        return -1;
    }
    auto res_4 = spinlock_100_thread_test();
    if (res_4.has_value()) {
        std::cout << "\033[32mPassed spinlock_100_thread_test\033[0m\n";
    } else {
        std::cout << "\033[0;31mFailed spinlock_100_thread_test:\033[0m\n\t" << res_4.error() << "\n";
        return -1;
    }
    std::cout << "==============================================\n\033[1;32mSpinlock Tests Passed!\033[0m\n==============================================\n\n\n";

    std::cout << "==============================================\n\033[1mBegin Memory Allocator Tests\033[0m\n==============================================\n";
    auto res_5 = mem_init_test();
    if (res_5.has_value()) {
        std::cout << "\033[32mPassed mem_init_test\033[0m\n";
    } else {
        std::cout << "\033[0;31mFailed mem_init_test:\033[0m\n\t" << res_5.error() << "\n";
        return -1;
    }
    auto res_6 = empty_free_test();
    if (res_6.has_value()) {
        std::cout << "\033[32mPassed empty_free_test\033[0m\n";
    } else {
        std::cout << "\033[0;31mFailed empty_free_test:\033[0m\n\t" << res_6.error() << "\n";
        return -1;
    }
    auto res_7 = single_allocation_test();
    if (res_7.has_value()) {
        std::cout << "\033[32mPassed single_allocation_test\033[0m\n";
    } else {
        std::cout << "\033[0;31mFailed single_allocation_test:\033[0m\n\t" << res_7.error() << "\n";
        return -1;
    }
    auto res_8 = three_chunk_allocation_test();
    if (res_8.has_value()) {
        std::cout << "\033[32mPassed three_chunk_allocation_test\033[0m\n";
    } else {
        std::cout << "\033[0;31mFailed three_chunk_allocation_test\033[0m\n\t" << res_8.error() << "\n";
        return -1;
    }
    auto res_9 = many_chunk_allocation_test();
    if (res_9.has_value()) {
        std::cout << "\033[32mPassed many_chunk_allocation_test\033[0m\n";
    } else {
        std::cout << "\033[0;31mFailed many_chunk_allocation_test\033[0m\n\t" << res_9.error() << "\n";
        return -1;
    }
    std::cout << "==============================================\n\033[1;32mMemory Allocator Tests Passed! \033[0m\n==============================================\n\n\n";
}
