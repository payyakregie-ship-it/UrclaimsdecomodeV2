
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AutoDecoV2, EditorUI) {

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto win = CCDirector::sharedDirector()->getWinSize();

        // Right-side menu button
        auto iconLabel = CCLabelBMFont::create("51", "bigFont.fnt");

        auto iconButton = CCMenuItemLabel::create(
            iconLabel,
            this,
            menu_selector(AutoDecoV2::openMenu)
        );

        auto buttonMenu = CCMenu::create();
        buttonMenu->addChild(iconButton);
        buttonMenu->setPosition({0, 0});

        iconButton->setPosition({
            win.width - 35,
            win.height / 2
        });

        iconButton->setScale(0.8f);
        this->addChild(buttonMenu, 100);

        return true;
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

        panel->setID("auto-deco-panel");
        this->addChild(panel, 200);

        auto title = CCLabelBMFont::create(
            "AUTO DECO V2",
            "bigFont.fnt"
        );
        title->setPosition({155, 250});
        title->setScale(0.65f);
        panel->addChild(title);

        auto subtitle = CCLabelBMFont::create(
            "CHOOSE SCAN QUALITY",
            "goldFont.fnt"
        );
        subtitle->setPosition({155, 220});
        subtitle->setScale(0.45f);
        panel->addChild(subtitle);

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        panel->addChild(menu);

        addButton(menu, "FAST - 4 SECONDS",
            155, 185, &AutoDecoV2::onFast);

        addButton(menu, "GOOD - 2 MINUTES",
            155, 150, &AutoDecoV2::onGood);

        addButton(menu, "BALANCED - 5 MINUTES",
            155, 115, &AutoDecoV2::onBalanced);

        addButton(menu, "ABSOLUTE - 15-20 MIN",
            155, 80, &AutoDecoV2::onAbsolute);

        addButton(menu, "PASTE DECO",
            155, 40, &AutoDecoV2::onPaste);

        addButton(menu, "SAVE DECORATION",
            155, 10, &AutoDecoV2::onSave);
    }

    template <typename Callback>
    void addButton(
        CCMenu* menu,
        const char* text,
        float x,
        float y,
        Callback callback
    ) {
        auto label = CCLabelBMFont::create(
            text,
            "bigFont.fnt"
        );

        label->setScale(0.42f);

        auto button = CCMenuItemLabel::create(
            label,
            this,
            callback
        );

        button->setPosition({x, y});
        menu->addChild(button);
    }

    void onFast(CCObject*) {
        showMessage("FAST", "4-second scan selected. Scanner engine is not implemented yet.");
    }

    void onGood(CCObject*) {
        showMessage("GOOD", "2-minute scan selected. Scanner engine is not implemented yet.");
    }

    void onBalanced(CCObject*) {
        showMessage("BALANCED", "5-minute scan selected. Scanner engine is not implemented yet.");
    }

    void onAbsolute(CCObject*) {
        showMessage("ABSOLUTE", "15-20-minute scan selected. Scanner engine is not implemented yet.");
    }

    void onPaste(CCObject*) {
        showMessage("PASTE DECO", "No completed decoration scan is available yet.");
    }

    void onSave(CCObject*) {
        showMessage("SAVE DECORATION", "Decoration naming and permanent saving are coming next.");
    }

    void showMessage(const char* title, const char* message) {
        FLAlertLayer::create(title, message, "OK")->show();
    }
};

