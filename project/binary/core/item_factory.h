#pragma once

#include <memory>
#include "../items/item_carefully_BBQ/item_carefully_BBQ.h"
#include "../items/item_ctrl_Z/item_ctrl_Z.h"
#include "../items/item_helpme_awei/item_helpme_awei.h"
#include "../items/item_hiraijin/item_hiraijin.h"
#include "../items/item_once_again/item_once_again.h"
#include "../items/item_the_world/item_the_world.h"

class ItemFactory {
public:
    static std::unique_ptr<item> Create(int type, Player* player, Map_Msg* map_msg) {
        switch (type) {
            case 0: return std::make_unique<item_carefully_BBQ>(player, map_msg);
            case 1: return std::make_unique<item_ctrl_Z>(player, map_msg);
            case 2: return std::make_unique<item_helpme_awei>(player, map_msg);
            case 3: return std::make_unique<item_hiraijin>(player, map_msg);
            case 4: return std::make_unique<item_once_again>(player, map_msg);
            case 5: return std::make_unique<item_the_world>(player, map_msg);
            default: return nullptr;
        }
    }
};
