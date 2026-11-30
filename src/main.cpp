
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;
using namespace cocos2d;

class $modify(AutoDecoV2, EditorUI) {

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto win = CCDirector::sharedDirector()->getWinSize();

        auto label = CCLabelBMFont::create("51", "bigFont.fnt");

        auto iconButton = CCMenuItemLabel::create(
            label,
            this,
            menu_selector(AutoDecoV2::openMenu)
        );

        auto buttonMenu = CCMenu::create();
        buttonMenu->setPosition({0, 0});
        buttonMenu->addChild(iconButton);

        iconButton->setPosition({
            win.width - 35,
            win.height / 2
        });

        this->addChild(buttonMenu, 100);

        return true;
    }

    void addButton(
        CCMenu* menu,
        const char* text,
        float x,
        float y,
        cocos2d::SEL_MenuHandler callback
    ) {
        auto label = CCLabelBMFont::create(text, "bigFont.fnt");
        label->setScale(0.42f);

        auto button = CCMenuItemLabel::create(
            label,
            this,
            callback
        );

        button->setPosition({x, y});
        menu->addChild(button);
    }

    void openMenu(CCObject*) {
        auto win = CCDirector::sharedDirector()->getWinSize();

        auto panel = CCLayerColor::create(
            ccc4(30, 20, 60, 245),
            310,
            280
        );

        panel->setPosition({
            (win.width - 310) / 2,
            (win.height - 280) / 2
        });

        this->addChild(panel, 200);

        auto title = CCLabelBMFont::create(
            "AUTO DECO V2", "bigFont.fnt"
        );
        title->setPosition({155, 250});
        title->setScale(0.65f);
        panel->addChild(title);

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        panel->addChild(menu);

        addButton(menu, "FAST - 4 SECONDS",
            155, 195, menu_selector(AutoDecoV2::onFast));

        addButton(menu, "GOOD - 2 MINUTES",
            155, 160, menu_selector(AutoDecoV2::onGood));

        addButton(menu, "BALANCED - 5 MINUTES",
            155, 125, menu_selector(AutoDecoV2::onBalanced));

        addButton(menu, "ABSOLUTE - 15-20 MIN",
            155, 90, menu_selector(AutoDecoV2::onAbsolute));

        addButton(menu, "PASTE DECO",
            155, 50, menu_selector(AutoDecoV2::onPaste));

        addButton(menu, "SAVE DECORATION",
            155, 20, menu_selector(AutoDecoV2::onSave));
    }

    void onFast(CCObject*) {
        showMessage("FAST", "4-second mode selected.");
    }

    void onGood(CCObject*) {
        showMessage("GOOD", "2-minute mode selected.");
    }

    void onBalanced(CCObject*) {
        showMessage("BALANCED", "5-minute mode selected.");
    }

    void onAbsolute(CCObject*) {
        showMessage("ABSOLUTE", "15-20-minute mode selected.");
    }

    void onPaste(CCObject*) {
        showMessage("PASTE DECO",
            "No completed decoration scan is available yet.");
    }

    void onSave(CCObject*) {
        showMessage("SAVE DECORATION",
            "Decoration saving is coming next.");
    }

    void showMessage(const char* title, const char* message) {
        FLAlertLayer::create(title, message, "OK")->show();
    }
};
