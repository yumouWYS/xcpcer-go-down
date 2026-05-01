#pragma once

#include <functional>
#include <vector>

// 多播委托模板 — 类似UE的MulticastDelegate
// 用法:
//   TMulticastDelegate<int, float> OnSomething;
//   OnSomething.Add([](int a, float b) { ... });
//   OnSomething.Broadcast(42, 3.14f);
template <typename... Args>
class TMulticastDelegate {
public:
    void Add(std::function<void(Args...)> fn) {
        handlers_.push_back(std::move(fn));
    }

    void Broadcast(Args... args) const {
        for (const auto& handler : handlers_) {
            handler(args...);
        }
    }

    void Clear() {
        handlers_.clear();
    }

    size_t Size() const {
        return handlers_.size();
    }

private:
    std::vector<std::function<void(Args...)>> handlers_;
};
