#include "platform_pool.h"
#include "../platform/platform/platform.h"

void PlatformPool::Release(Platform* platform) {
    if (!platform) return;
    for (size_t i = 0; i < CAPACITY; ++i) {
        if (pool_[i].get() == platform) {
            pool_[i]->Reset();
            pool_[i].reset();
            used_[i] = false;
            --active_count_;
            return;
        }
    }
}

void PlatformPool::ReleaseAll() {
    for (size_t i = 0; i < CAPACITY; ++i) {
        pool_[i].reset();
        used_[i] = false;
    }
    active_count_ = 0;
}
