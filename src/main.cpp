#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/DialogLayer.hpp>

using namespace geode::prelude;

class $modify(CustomPortraitDialogLayer, DialogLayer) {
    void displayDialogObject(DialogObject* object) {
        DialogLayer::displayDialogObject(object);

        if (!object || !m_characterSprite) return;

        // Remove any previous custom portrait we added
        if (auto oldCustom = m_mainLayer->getChildByID("custom-portrait"_spr)) {
            oldCustom->removeFromParent();
        }
        m_characterSprite->setVisible(true);

        std::string speaker = object->m_character;
        std::string spriteName = "";

        if (speaker == "emoji") {
            spriteName = "emoji.png"_spr;
        } else if (speaker == "Javier") {
            spriteName = "javier.png"_spr;
        }

        if (spriteName.empty()) return;

        // Try loading from Geode's spritesheet first, then standalone file
        CCSprite* customSprite = CCSprite::createWithSpriteFrameName(spriteName.c_str());
        if (!customSprite || customSprite->getUserObject("geode.texture-loader/fallback")) {
            customSprite = CCSprite::create(spriteName.c_str());
        }

        if (customSprite) {
            // Hide vanilla portrait and match its position
            m_characterSprite->setVisible(false);
            customSprite->setID("custom-portrait"_spr);
            customSprite->setPosition(m_characterSprite->getPosition());

            // Auto-scale so large images fit neatly inside the dialog box (~65px)
            float maxSide = std::max(customSprite->getContentSize().width, customSprite->getContentSize().height);
            if (maxSide > 0.f) {
                customSprite->setScale(65.f / maxSide);
            }

            m_mainLayer->addChild(customSprite, m_characterSprite->getZOrder());
        }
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
