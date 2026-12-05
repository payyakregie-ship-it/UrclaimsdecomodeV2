#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;
using namespace cocos2d;

class $modify(AutoDecoV3, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto win = CCDirector::sharedDirector()->getWinSize();
        auto buttonMenu = CCMenu::create();
        buttonMenu->setPosition({0, 0});

        auto logoPath = (Mod::get()->getResourcesDir() / "logo.png").string();
        auto logo = CCSprite::create(logoPath.c_str());
        CCMenuItem* iconButton = nullptr;
        if (logo) {
            logo->setScale(0.105f);
            iconButton = CCMenuItemSpriteExtra::create(
                logo, this, menu_selector(AutoDecoV3::openMenu)
            );
        } else {
            auto fallback = CCLabelBMFont::create("AD", "bigFont.fnt");
            fallback->setScale(0.65f);
            iconButton = CCMenuItemLabel::create(
                fallback, this, menu_selector(AutoDecoV3::openMenu)
            );
        }

        buttonMenu->addChild(iconButton);
        iconButton->setPosition({win.width - 38, win.height / 2});
        this->addChild(buttonMenu, 100);
        return true;
    }

    void addButton(CCMenu* menu, const char* text, float x, float y,
                   cocos2d::SEL_MenuHandler callback) {
        auto label = CCLabelBMFont::create(text, "bigFont.fnt");
        label->setScale(0.36f);
        auto button = CCMenuItemLabel::create(label, this, callback);
        button->setPosition({x, y});
        menu->addChild(button);
    }

    void openMenu(CCObject*) {
        if (this->getChildByTag(9001)) return;

        auto win = CCDirector::sharedDirector()->getWinSize();
        const float panelW = std::min(680.f, win.width - 36.f);
        const float panelH = std::min(340.f, win.height - 36.f);
        auto panel = CCLayerColor::create(ccc4(12, 12, 12, 248), panelW, panelH);
        panel->setTag(9001);
        panel->setPosition({(win.width - panelW) / 2, (win.height - panelH) / 2});
        this->addChild(panel, 200);

        auto border = CCLayerColor::create(ccc4(220, 20, 35, 255), panelW, 3);
        border->setPosition({0, panelH - 3});
        panel->addChild(border);

        auto logoPath = (Mod::get()->getResourcesDir() / "logo.png").string();
        auto logo = CCSprite::create(logoPath.c_str());
        if (logo) {
            logo->setPosition({42, panelH - 42});
            logo->setScale(0.105f);
            panel->addChild(logo);
        }

        auto title = CCLabelBMFont::create("AUTO DECO V3", "bigFont.fnt");
        title->setPosition({panelW / 2, panelH - 34});
        title->setScale(0.58f);
        title->setColor(ccc3(255, 45, 55));
        panel->addChild(title);

        auto subtitle = CCLabelBMFont::create("BY URCLAIM222", "bigFont.fnt");
        subtitle->setPosition({panelW / 2, panelH - 57});
        subtitle->setScale(0.28f);
        panel->addChild(subtitle);

        auto closeMenu = CCMenu::create();
        closeMenu->setPosition({0, 0});
        panel->addChild(closeMenu);
        auto closeLabel = CCLabelBMFont::create("X", "bigFont.fnt");
        closeLabel->setScale(0.5f);
        auto close = CCMenuItemLabel::create(
            closeLabel, this, menu_selector(AutoDecoV3::closeMenu)
        );
        close->setPosition({panelW - 22, panelH - 22});
        closeMenu->addChild(close);

        // Left column: scan presets and actions.
        auto scanTitle = CCLabelBMFont::create("SCAN DECO", "bigFont.fnt");
        scanTitle->setPosition({panelW * 0.25f, panelH - 91});
        scanTitle->setScale(0.38f);
        scanTitle->setColor(ccc3(255, 55, 55));
        panel->addChild(scanTitle);

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        panel->addChild(menu);

        const float leftX = panelW * 0.25f;
        addButton(menu, "FAST - 4 SECONDS", leftX, panelH - 123, menu_selector(AutoDecoV3::onFast));
        addButton(menu, "GOOD - 2 MINUTES", leftX, panelH - 153, menu_selector(AutoDecoV3::onGood));
        addButton(menu, "BALANCED - 5 MIN", leftX, panelH - 183, menu_selector(AutoDecoV3::onBalanced));
        addButton(menu, "ABSOLUTE - 15-20 MIN", leftX, panelH - 213, menu_selector(AutoDecoV3::onAbsolute));
        addButton(menu, "SCAN CURRENT LEVEL", leftX, panelH - 254, menu_selector(AutoDecoV3::onScan));
        addButton(menu, "PASTE DECO", leftX, panelH - 291, menu_selector(AutoDecoV3::onPaste));

        // Right column: level decoration preview area.
        const float previewX = panelW * 0.73f;
        auto preview = CCLayerColor::create(ccc4(28, 8, 12, 255),
                                             panelW * 0.43f, panelH * 0.57f);
        preview->setPosition({panelW * 0.515f, panelH * 0.22f});
        panel->addChild(preview);

        auto previewTitle = CCLabelBMFont::create("LEVEL PREVIEW", "bigFont.fnt");
        previewTitle->setPosition({preview->getContentSize().width / 2,
                                   preview->getContentSize().height - 18});
        previewTitle->setScale(0.34f);
        previewTitle->setColor(ccc3(255, 55, 55));
        preview->addChild(previewTitle);

        // Decorative sample blocks make the preview area visible. This is a
        // placeholder until the level scanning and decoration renderer exist.
        const float groundY = 34.f;
        for (int i = 0; i < 7; ++i) {
            auto block = CCLayerColor::create(ccc4(115, 15 + i * 2, 25, 255), 24, 24);
            block->setPosition({14.f + i * 29.f, groundY});
            preview->addChild(block);
            auto topLine = CCLayerColor::create(ccc4(255, 45, 55, 255), 24, 3);
            topLine->setPosition({14.f + i * 29.f, groundY + 21.f});
            preview->addChild(topLine);
        }
        auto previewNote = CCLabelBMFont::create("PREVIEW PLACEHOLDER", "bigFont.fnt");
        previewNote->setPosition({preview->getContentSize().width / 2, 15});
        previewNote->setScale(0.22f);
        previewNote->setColor(ccc3(220, 220, 220));
        preview->addChild(previewNote);

        auto footer = CCLabelBMFont::create(
            "LEVEL PREVIEW WILL UPDATE WHEN SCAN / DECO ENGINE IS READY",
            "bigFont.fnt"
        );
        footer->setPosition({panelW / 2, 12});
        footer->setScale(0.19f);
        footer->setColor(ccc3(190, 190, 190));
        panel->addChild(footer);
    }

    void closeMenu(CCObject*) {
        if (auto panel = this->getChildByTag(9001)) panel->removeFromParent();
    }

    void onFast(CCObject*) { showMessage("FAST MODE", "Fast scan preset selected."); }
    void onGood(CCObject*) { showMessage("GOOD MODE", "Good scan preset selected."); }
    void onBalanced(CCObject*) { showMessage("BALANCED MODE", "Balanced scan preset selected."); }
    void onAbsolute(CCObject*) {
        showMessage("ABSOLUTE MODE", "Long scan preset selected. The scan engine is not implemented yet.");
    }
    void onScan(CCObject*) {
        showMessage("SCAN ENGINE", "The scan interface is ready, but automatic level scanning and decoration rendering are not implemented yet.");
    }
    void onPaste(CCObject*) {
        showMessage("PASTE DECO", "No saved decoration data is available yet. Scan, save, and paste support are still under development.");
    }
    void showMessage(const char* title, const char* message) {
        FLAlertLayer::create(title, message, "OK")->show();
    }
};
