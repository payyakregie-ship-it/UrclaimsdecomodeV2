
void addButton(
    CCMenu* menu,
    const char* text,
    float x,
    float y,
    SEL_MenuHandler callback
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
