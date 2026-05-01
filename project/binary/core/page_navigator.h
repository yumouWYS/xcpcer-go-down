#pragma once

#include <graphics.h>

class PageNavigator {
public:
    int current_page = 0;
    int total_pages = 1;
    bool is_A_down = false;
    bool is_D_down = false;

    void Init(int total) {
        total_pages = total;
        current_page = 0;
        is_A_down = false;
        is_D_down = false;
    }

    bool HandleInput(const ExMessage& msg) {
        if (msg.message == WM_KEYDOWN) {
            switch (msg.vkcode) {
                case 'A':
                    current_page = (current_page - 1 + total_pages) % total_pages;
                    is_A_down = true;
                    return true;
                case 'D':
                    current_page = (current_page + 1) % total_pages;
                    is_D_down = true;
                    return true;
            }
        }
        if (msg.message == WM_KEYUP) {
            switch (msg.vkcode) {
                case 'A': is_A_down = false; return true;
                case 'D': is_D_down = false; return true;
            }
        }
        return false;
    }
};
