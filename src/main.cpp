#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(MyDialogPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Create a simple button sprite using a built-in GD icon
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
