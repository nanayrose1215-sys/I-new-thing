#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/DialogLayer.hpp>

using namespace geode::prelude;

// Helper to swap the portrait sprite with a custom PNG from resources/
void applyCustomPortrait(CCSprite* portraitSprite, std::string const& filename) {
    if (!portraitSprite) return;
    if (auto custom = CCSprite::create(filename.c_str())) {
        portraitSprite->setTexture(custom->getTexture());
        portraitSprite->setTextureRect(custom->getTextureRect());
    }
}

class $modify(CustomPortraitDialogLayer, DialogLayer) {
    void displayDialogObject(DialogObject* object) {
        DialogLayer::displayDialogObject(object);

        if (!object || !m_characterSprite) return;

        std::string speaker = object->m_character;

        // Match speaker names to your PNGs in resources/
        if (speaker == "emoji") {
            applyCustomPortrait(m_characterSprite, "emoji.png"_spr);
        } else if (speaker == "Javier") {
            applyCustomPortrait(m_characterSprite, "javier.png"_spr);
        }
        // Vanilla characters (Scratch, Potbor, The Wraith, etc.) keep their normal icons!
    }
};

class $modify(MyDialogPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto winSize = CCDirector::get()->getWinSize();

        auto btnSprite = CCSprite::createWithSpriteFrameName("GJ_chatBtn_001.png");
        btnSprite->setScale(0.8f);

        auto dialogBtn = CCMenuItemSpriteExtra::create(
            btnSprite,
            this,
            menu_selector(MyDialogPauseLayer::onPlayDialog)
        );

        auto menu = CCMenu::create();
        menu->addChild(dialogBtn);
        menu->setPosition({ winSize.width - 40.f, winSize.height / 2.f });
        this->addChild(menu);
    }

    void onPlayDialog(CCObject*) {
        int backgroundColor = 2;
        auto dialogLines = CCArray::create();

        dialogLines->addObject(DialogObject::create(
            "Scratch",
            "...my <cy>full name</c>?\nOh, it's <cx>Scratch Gaster</c>.",
            8, 1.0f, false, ccWHITE
        ));

        dialogLines->addObject(DialogObject::create(
            "Scratch",
            "my full names suck",
            8, 1.0f, false, ccWHITE
        ));

        dialogLines->addObject(DialogObject::create(
            "emoji",
            "AAAAAAAAAAA",
            2, 1.0f, false, ccWHITE
        ));

        dialogLines->addObject(DialogObject::create(
            "The Shopkeeper",
            "somebody eat me",
            5, 1.0f, false, ccWHITE
        ));

        dialogLines->addObject(DialogObject::create(
            "Potbor",
            "nah",
            19, 1.0f, false, ccWHITE
        ));

        dialogLines->addObject(DialogObject::create(
            "Potbor",
            "don't do it",
            19, 1.0f, false, ccWHITE
        ));

        dialogLines->addObject(DialogObject::create(
            "The Gatekeeper",
            "eat him NOW.",
            3, 1.0f, false, ccWHITE
        ));

        dialogLines->addObject(DialogObject::create(
            "...",
            "num num num",
            16, 1.0f, false, ccWHITE
        ));

        dialogLines->addObject(DialogObject::create(
            "...",
            "tasty",
            16, 1.0f, false, ccWHITE
        ));

        dialogLines->addObject(DialogObject::create(
            "Javier",
            "dis guy sucks",
            2, 1.0f, false, ccWHITE
        ));

        dialogLines->addObject(DialogObject::create(
            "Javier",
            "he's poop",
            2, 1.0f, false, ccWHITE
        ));

        dialogLines->addObject(DialogObject::create(
            "The Wraith",
            "What I am doing with my life...",
            53, 1.0f, false, ccWHITE
        ));

        DialogLayer* dialog = DialogLayer::createWithObjects(dialogLines, backgroundColor);
        dialog->updateChatPlacement(DialogChatPlacement::Center);
        dialog->animateInRandomSide();
        dialog->addToMainScene();
    }
};
