#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;
using namespace cocos2d;

class $modify(AutoDecoV3, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto win = CCDirector::sharedDirector()->getWinSize();
        auto label = CCLabelBMFont::create("51", "bigFont.fnt");
        auto iconButton = CCMenuItemLabel::create(
            label, this, menu_selector(AutoDecoV3::openMenu)
        );

        auto buttonMenu = CCMenu::create();
        buttonMenu->setPosition({0, 0});
        buttonMenu->addChild(iconButton);
        iconButton->setPosition({win.width - 35, win.height / 2});
        this->addChild(buttonMenu, 100);
        return true;
    }

    void addButton(CCMenu* menu, const char* text, float x, float y,
                   cocos2d::SEL_MenuHandler callback) {
        auto label = CCLabelBMFont::create(text, "bigFont.fnt");
        label->setScale(0.42f);
        auto button = CCMenuItemLabel::create(label, this, callback);
        button->setPosition({x, y});
        menu->addChild(button);
    }

    void openMenu(CCObject*) {
        auto win = CCDirector::sharedDirector()->getWinSize();
        auto panel = CCLayerColor::create(ccc4(18, 18, 18, 245), 310, 290);
        panel->setPosition({(win.width - 310) / 2, (win.height - 290) / 2});
        this->addChild(panel, 200);

        auto title = CCLabelBMFont::create("AUTO DECO V3", "bigFont.fnt");
        title->setPosition({155, 260});
        title->setScale(0.65f);
        panel->addChild(title);

        auto subtitle = CCLabelBMFont::create("DECORATION TOOLKIT", "bigFont.fnt");
        subtitle->setPosition({155, 238});
        subtitle->setScale(0.34f);
        subtitle->setColor(ccc3(230, 40, 40));
        panel->addChild(subtitle);

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        panel->addChild(menu);

        addButton(menu, "FAST - 4 SECONDS", 155, 195, menu_selector(AutoDecoV3::onFast));
        addButton(menu, "GOOD - 2 MINUTES", 155, 160, menu_selector(AutoDecoV3::onGood));
        addButton(menu, "BALANCED - 5 MINUTES", 155, 125, menu_selector(AutoDecoV3::onBalanced));
        addButton(menu, "ABSOLUTE - 15-20 MIN", 155, 90, menu_selector(AutoDecoV3::onAbsolute));
        addButton(menu, "SCAN CURRENT LEVEL", 155, 52, menu_selector(AutoDecoV3::onScan));
        addButton(menu, "PASTE DECO", 155, 20, menu_selector(AutoDecoV3::onPaste));
    }

    void onFast(CCObject*) { showMessage("FAST MODE", "Fast scan preset selected."); }
    void onGood(CCObject*) { showMessage("GOOD MODE", "Good scan preset selected."); }
    void onBalanced(CCObject*) { showMessage("BALANCED MODE", "Balanced scan preset selected."); }
    void onAbsolute(CCObject*) {
        FLAlertLayer::create(
            "ABSOLUTE MODE",
            "This is a long scan preset. Continue only when you are ready to wait.",
            "OK"
        )->show();
    }

    void onScan(CCObject*) {
        showMessage(
            "SCAN ENGINE",
            "The V3 interface is ready, but automatic decoration extraction is not implemented yet. No scan has been performed."
        );
    }

    void onPaste(CCObject*) {
        showMessage(
            "PASTE DECO",
            "No saved decoration data is available. Scan and save support is still under development."
        );
    }

    void showMessage(const char* title, const char* message) {
        FLAlertLayer::create(title, message, "OK")->show();
    }
};
