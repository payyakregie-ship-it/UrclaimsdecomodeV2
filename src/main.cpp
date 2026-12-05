#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <vector>

using namespace geode::prelude;
using namespace cocos2d;

static CCNode* makeAutoDecoLogo(float scale) {
    auto root = CCNode::create();
    root->setContentSize({100, 100});
    root->setScale(scale);

    auto outer = CCLayerColor::create(ccc4(235, 20, 35, 255), 100, 100);
    outer->setPosition({0, 0});
    root->addChild(outer);

    auto inner = CCLayerColor::create(ccc4(8, 8, 8, 255), 90, 90);
    inner->setPosition({5, 5});
    root->addChild(inner);

    auto ring = CCLayerColor::create(ccc4(255, 35, 48, 255), 82, 3);
    ring->setPosition({9, 9});
    root->addChild(ring);
    auto ringTop = CCLayerColor::create(ccc4(255, 35, 48, 255), 82, 3);
    ringTop->setPosition({9, 88});
    root->addChild(ringTop);

    auto face = CCLabelBMFont::create("><", "bigFont.fnt");
    face->setPosition({50, 66});
    face->setScale(0.8f);
    face->setColor(ccc3(255, 255, 255));
    root->addChild(face);

    auto name = CCLabelBMFont::create("AUTO DECO", "bigFont.fnt");
    name->setPosition({50, 43});
    name->setScale(0.38f);
    name->setColor(ccc3(255, 255, 255));
    root->addChild(name);

    auto version = CCLabelBMFont::create("V3", "bigFont.fnt");
    version->setPosition({50, 20});
    version->setScale(0.65f);
    version->setColor(ccc3(255, 35, 45));
    root->addChild(version);
    return root;
}

class $modify(AutoDecoV3, EditorUI) {
    struct SavedTint {
        GameObject* object;
        cocos2d::ccColor3B color;
    };
    inline static std::vector<SavedTint> s_backup;
    inline static LevelEditorLayer* s_backupLayer = nullptr;
    inline static cocos2d::ccColor3B s_selectedColor = cocos2d::ccc3(235, 35, 55);
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto win = CCDirector::sharedDirector()->getWinSize();
        auto buttonMenu = CCMenu::create();
        buttonMenu->setPosition({0, 0});
        auto logo = makeAutoDecoLogo(0.62f);
        auto iconButton = CCMenuItemSpriteExtra::create(
            logo, this, menu_selector(AutoDecoV3::openMenu)
        );
        buttonMenu->addChild(iconButton);
        iconButton->setPosition({win.width - 42, win.height / 2});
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

        auto logo = makeAutoDecoLogo(0.48f);
        logo->setPosition({48, panelH - 52});
        panel->addChild(logo);

        auto title = CCLabelBMFont::create("AUTO DECO V3", "bigFont.fnt");
        title->setPosition({panelW / 2 + 20, panelH - 34});
        title->setScale(0.58f);
        title->setColor(ccc3(255, 45, 55));
        panel->addChild(title);

        auto subtitle = CCLabelBMFont::create("BY URCLAIM222", "bigFont.fnt");
        subtitle->setPosition({panelW / 2 + 20, panelH - 57});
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
        addButton(menu, "PASTE DECO", leftX, panelH - 281, menu_selector(AutoDecoV3::onPaste));
        addButton(menu, "RESTORE ORIGINAL", leftX, panelH - 310, menu_selector(AutoDecoV3::onRestore));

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

        auto footer = CCLabelBMFont::create("AUTO DECO V3  |  BY URCLAIM222", "bigFont.fnt");
        footer->setPosition({panelW / 2, 12});
        footer->setScale(0.22f);
        footer->setColor(ccc3(190, 190, 190));
        panel->addChild(footer);
    }

    void closeMenu(CCObject*) {
        if (auto panel = this->getChildByTag(9001)) panel->removeFromParent();
    }
    void selectPreset(cocos2d::ccColor3B color, const char* name) {
        s_selectedColor = color;
        showMessage("PRESET SELECTED", name);
    }
    void onFast(CCObject*) { selectPreset(cocos2d::ccc3(255, 70, 70), "FAST / RED preset selected."); }
    void onGood(CCObject*) { selectPreset(cocos2d::ccc3(70, 180, 255), "GOOD / BLUE preset selected."); }
    void onBalanced(CCObject*) { selectPreset(cocos2d::ccc3(160, 80, 255), "BALANCED / PURPLE preset selected."); }
    void onAbsolute(CCObject*) { selectPreset(cocos2d::ccc3(255, 190, 55), "ABSOLUTE / GOLD preset selected."); }

    void onScan(CCObject*) {
        auto layer = this->m_editorLayer;
        if (!layer) {
            showMessage("SCAN FAILED", "The level editor is not available.");
            return;
        }
        s_backup.clear();
        s_backupLayer = layer;
        for (auto object : layer->m_objectVector) {
            if (!object) continue;
            s_backup.push_back({object, object->getColor()});
        }
        auto count = s_backup.size();
        showMessage("SCAN COMPLETE",
            fmt::format("Scanned {} level objects. Original object colors are backed up for this editor session. Choose a preset, then press PASTE DECO.", count).c_str());
    }

    void onPaste(CCObject*) {
        auto layer = this->m_editorLayer;
        if (!layer) {
            showMessage("PASTE FAILED", "The level editor is not available.");
            return;
        }
        if (s_backupLayer != layer || s_backup.empty()) {
            showMessage("SCAN FIRST", "Press SCAN CURRENT LEVEL first. This creates a restore point before applying a preset.");
            return;
        }
        size_t changed = 0;
        for (auto const& saved : s_backup) {
            if (!saved.object) continue;
            saved.object->setObjectColor(s_selectedColor);
            ++changed;
        }
        showMessage("PRESET APPLIED",
            fmt::format("Applied the selected color style to {} objects. Press RESTORE ORIGINAL to return to the saved colors.", changed).c_str());
    }

    void onRestore(CCObject*) {
        auto layer = this->m_editorLayer;
        if (!layer || s_backupLayer != layer || s_backup.empty()) {
            showMessage("NO RESTORE POINT", "Scan the current level first to create a restore point.");
            return;
        }
        size_t restored = 0;
        for (auto const& saved : s_backup) {
            if (!saved.object) continue;
            saved.object->setObjectColor(saved.color);
            ++restored;
        }
        showMessage("RESTORED",
            fmt::format("Restored the original colors of {} objects.", restored).c_str());
    }
    void showMessage(const char* title, const char* message) {
        FLAlertLayer::create(title, message, "OK")->show();
    }
};
