#pragma once

#include <array>
#include <memory>
#include <cstddef>

class Platform;

class PlatformPool {
public:
    static constexpr size_t CAPACITY = 24;

private:
    std::array<std::unique_ptr<Platform>, CAPACITY> pool_;
    std::array<bool, CAPACITY> used_ = {};
    size_t active_count_ = 0;

public:
    template<typename T, typename... Args>
    Platform* Acquire(Args&&... args) {
        for (size_t i = 0; i < CAPACITY; ++i) {
            if (!used_[i]) {
                pool_[i] = std::make_unique<T>(std::forward<Args>(args)...);
                used_[i] = true;
                ++active_count_;
                return pool_[i].get();
            }
        }
        return nullptr;
    }

    void Release(Platform* platform);
    void ReleaseAll();

    template<typename Fn>
    void ForEach(Fn&& fn) {
        for (size_t i = 0; i < CAPACITY; ++i) {
            if (used_[i]) {
                fn(*pool_[i]);
            }
        }
    }

    Platform* operator[](size_t i) {
        if (i < CAPACITY && used_[i]) return pool_[i].get();
        return nullptr;
    }

    size_t Capacity() const { return CAPACITY; }
    size_t ActiveCount() const { return active_count_; }
    bool empty() const { return active_count_ == 0; }
    void clear() { ReleaseAll(); }
};
