#pragma once

#include "../button/button.h"

class GenericSceneButton : public Button {
public:
    GenericSceneButton(RECT rect, LPCTSTR path_img_idle, LPCTSTR path_img_hovered, LPCTSTR path_img_pushed,
                       int width, int height, SceneManager::SceneType target)
        : Button(rect, path_img_idle, path_img_hovered, path_img_pushed, width, height)
        , target_scene_(target) {}

    ~GenericSceneButton() = default;

protected:
    void OnClick() override {
        scene_manager.SwitchTo(target_scene_);
    }

private:
    SceneManager::SceneType target_scene_;
};
