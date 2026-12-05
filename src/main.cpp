#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <vector>
#include <unordered_set>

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
    inline static gd::string s_decorationData = "";
    inline static size_t s_decorationCount = 0;
    inline static size_t s_colorTriggerCount = 0;
    inline static size_t s_totalCopyCount = 0;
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

        // Drag the floating tab anywhere on the editor screen. A tap still opens the menu.
        auto dragState = std::make_shared<bool>(false);
        auto movedState = std::make_shared<bool>(false);
        auto touchOffset = std::make_shared<CCPoint>(CCPointZero);
        auto dragListener = CCEventListenerTouchOneByOne::create();
        dragListener->setSwallowsTouches(true);
        dragListener->onTouchBegan = [buttonMenu, iconButton, dragState, movedState, touchOffset](CCTouch* touch, CCEvent*) {
            auto p = buttonMenu->convertToNodeSpace(touch->getLocation());
            if (!iconButton->getBoundingBox().containsPoint(p)) return false;
            *dragState = true;
            *movedState = false;
            *touchOffset = ccpSub(iconButton->getPosition(), p);
            return true;
        };
        dragListener->onTouchMoved = [buttonMenu, iconButton, dragState, movedState, touchOffset, win](CCTouch* touch, CCEvent*) {
            if (!*dragState) return;
            auto p = buttonMenu->convertToNodeSpace(touch->getLocation());
            auto next = ccpAdd(p, *touchOffset);
            auto halfW = iconButton->getContentSize().width * iconButton->getScale() * 0.5f;
            auto halfH = iconButton->getContentSize().height * iconButton->getScale() * 0.5f;
            next.x = std::max(halfW, std::min(win.width - halfW, next.x));
            next.y = std::max(halfH, std::min(win.height - halfH, next.y));
            if (ccpDistance(next, iconButton->getPosition()) > 2.f) *movedState = true;
            iconButton->setPosition(next);
        };
        dragListener->onTouchEnded = [this, dragState, movedState](CCTouch*, CCEvent*) {
            if (*dragState && !*movedState) this->openMenu(nullptr);
            *dragState = false;
        };
        dragListener->onTouchCancelled = [dragState](CCTouch*, CCEvent*) {
            *dragState = false;
        };
        CCDirector::sharedDirector()->getEventDispatcher()->addEventListenerWithFixedPriority(dragListener, -128);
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
        // Auto-capture once; preserve the source scan when opening the destination.
        if (s_decorationData.empty()) scanCurrentLevel(false);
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
        addButton(menu, "SCAN ALL DECO OBJECTS", leftX, panelH - 132, menu_selector(AutoDecoV3::onScan));
        addButton(menu, "PASTE DECO NOW", leftX, panelH - 174, menu_selector(AutoDecoV3::onPaste));
        addButton(menu, "CLEAR COPY BUFFER", leftX, panelH - 216, menu_selector(AutoDecoV3::onClear));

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
        auto previewNote = CCLabelBMFont::create("DECORATION COPY BUFFER", "bigFont.fnt");
        previewNote->setPosition({preview->getContentSize().width / 2, 15});
        previewNote->setScale(0.22f);
        previewNote->setColor(ccc3(220, 220, 220));
        preview->addChild(previewNote);

        auto creators = CCLabelBMFont::create("CREATORS: CREATE ROWAN + CREATE REGIE", "bigFont.fnt");
        creators->setPosition({panelW / 2, 31});
        creators->setScale(0.22f);
        creators->setColor(ccc3(255, 75, 85));
        panel->addChild(creators);

        auto footer = CCLabelBMFont::create("AUTO DECO V3  |  BY URCLAIM222", "bigFont.fnt");
        footer->setPosition({panelW / 2, 12});
        footer->setScale(0.22f);
        footer->setColor(ccc3(190, 190, 190));
        panel->addChild(footer);
    }

    void closeMenu(CCObject*) {
        if (auto panel = this->getChildByTag(9001)) panel->removeFromParent();
    }
    void onScan(CCObject*) {
        scanCurrentLevel(true);
    }

    void scanCurrentLevel(bool showResult) {
        auto layer = this->m_editorLayer;
        if (!layer) {
            s_decorationData = "";
            s_decorationCount = 0;
            s_colorTriggerCount = 0;
            s_totalCopyCount = 0;
            if (showResult) showMessage("SCAN FAILED", "The level editor is not available.");
            return;
        }

        // Use the editor's authoritative all-objects array. The internal
        // object vector can omit entries while the editor is updating.
        auto allObjects = layer->getAllObjects();
        auto objects = CCArray::create();
        std::unordered_set<GameObject*> seen;
        size_t scanned = 0;
        size_t decorations = 0;
        size_t colorTriggers = 0;

        // Primary source: the editor's complete object array. Fallback to the
        // live editor vector if the array is unavailable or temporarily empty.
        if (allObjects) {
            scanned = allObjects->count();
            for (unsigned int i = 0; i < allObjects->count(); ++i) {
                auto object = static_cast<GameObject*>(allObjects->objectAtIndex(i));
                if (!object || !seen.insert(object).second) continue;
                const bool isColorTrigger = object->isColorTrigger();
                const bool isDecoration = object->m_isDecoration || object->m_isDecoration2;
                if (!isDecoration && !isColorTrigger) continue;
                objects->addObject(object);
                if (isDecoration) ++decorations;
                if (isColorTrigger) ++colorTriggers;
            }
        }

        if (objects->count() == 0) {
            for (auto object : layer->m_objectVector) {
                if (!object || !seen.insert(object).second) continue;
                ++scanned;
                const bool isColorTrigger = object->isColorTrigger();
                const bool isDecoration = object->m_isDecoration || object->m_isDecoration2;
                if (!isDecoration && !isColorTrigger) continue;
                objects->addObject(object);
                if (isDecoration) ++decorations;
                if (isColorTrigger) ++colorTriggers;
            }
        }

        if (scanned == 0) {
            if (showResult) showMessage("SCAN FAILED", "The editor returned no level objects. Open a level in the editor and try again.");
            return;
        }

        s_decorationData = "";
        s_decorationCount = 0;
        s_colorTriggerCount = 0;
        s_totalCopyCount = 0;

        if (objects->count() == 0) {
            if (showResult) showMessage("NO COPYABLE OBJECTS",
                fmt::format("Checked {} editor entries. No decoration objects or standard color triggers were found.", scanned).c_str());
            return;
        }

        auto serialized = this->copyObjects(objects, true, true);
        if (serialized.empty()) {
            if (showResult) showMessage("SCAN FAILED",
                fmt::format("Found {} decorations and {} color triggers, but Geometry Dash returned no copy data.", decorations, colorTriggers).c_str());
            return;
        }

        s_decorationData = serialized;
        s_decorationCount = decorations;
        s_colorTriggerCount = colorTriggers;
        s_totalCopyCount = objects->count();

        if (showResult) showMessage("SCAN COMPLETE",
            fmt::format("Checked {} editor entries. Saved {} objects: {} decorations + {} color triggers.", scanned, s_totalCopyCount, decorations, colorTriggers).c_str());
    }

    void onPaste(CCObject*) {
        auto layer = this->m_editorLayer;
        if (!layer) {
            showMessage("PASTE FAILED", "The level editor is not available.");
            return;
        }
        if (s_decorationData.empty() || s_totalCopyCount == 0) {
            showMessage("SCAN FIRST", "Open the source level and press SCAN ALL DECO OBJECTS first.");
            return;
        }

        // Snapshot the destination before inserting so we can reliably find
        // newly-created objects even if GD returns an empty result array.
        std::unordered_set<GameObject*> before;
        for (auto object : layer->m_objectVector) {
            if (object) before.insert(object);
        }

        // Use Geometry Dash's native level-string parser. noUndo=false keeps
        // the operation undoable; noLimit=true avoids the normal paste cap.
        auto returnedObjects = layer->createObjectsFromString(s_decorationData, false, true);

        auto pasted = CCArray::create();
        std::unordered_set<GameObject*> added;
        if (returnedObjects) {
            for (unsigned int i = 0; i < returnedObjects->count(); ++i) {
                auto object = static_cast<GameObject*>(returnedObjects->objectAtIndex(i));
                if (object && added.insert(object).second) pasted->addObject(object);
            }
        }
        for (auto object : layer->m_objectVector) {
            if (object && !before.count(object) && added.insert(object).second) {
                pasted->addObject(object);
            }
        }

        const auto actualCount = pasted->count();
        if (actualCount == 0) {
            showMessage("PASTE FAILED", "Geometry Dash did not add any objects. Make sure you scanned a source level first, then open the destination level and try again.");
            return;
        }

        // Select every newly inserted object so the user can immediately
        // inspect the pasted decoration set with the normal editor tools.
        if (auto ui = EditorUI::get()) ui->selectObjects(pasted, true);

        showMessage("PASTE COMPLETE",
            fmt::format("Pasted {} objects: {} decorations + {} color triggers. Save the destination level when you are happy with it.", actualCount, s_decorationCount, s_colorTriggerCount).c_str());
    }

    void onClear(CCObject*) {
        s_decorationData = "";
        s_decorationCount = 0;
        s_colorTriggerCount = 0;
        s_totalCopyCount = 0;
        showMessage("COPY BUFFER CLEARED", "The saved decoration copy has been cleared.");
    }
    void showMessage(const char* title, const char* message) {
        FLAlertLayer::create(title, message, "OK")->show();
    }
};
