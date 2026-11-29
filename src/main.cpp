
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AutoDecoEditor, EditorUI) {
    void onCreate() {
        EditorUI::onCreate();

        auto button = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName(
                "GJ_optionsBtn_001.png"
            ),
            this,
            menu_selector(AutoDecoEditor::onScan)
        );

        if (button) {
            auto menu = CCMenu::create();
            menu->addChild(button);
            menu->setPosition({0, 0});
            button->setPosition({-25, 150});
            this->addChild(menu, 100);
        }
    }

    void onScan(CCObject*) {
        FLAlertLayer::create(
            "AUTO DECO",
            "Choose your scan mode in the mod settings.",
            "OK"
        )->show();
    }
};
