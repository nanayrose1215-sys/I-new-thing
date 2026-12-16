#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/DialogLayer.hpp>

using namespace geode::prelude;

class $modify(CustomPortraitDialogLayer, DialogLayer) {
    void displayDialogObject(DialogObject* object) {
        DialogLayer::displayDialogObject(object);

        if (!object || !m_characterSprite) return;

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

        // Load directly as a mod sprite ("sprites" in mod.json)
        if (auto customSprite = CCSprite::create(spriteName.c_str())) {
            m_characterSprite->setVisible(false);
            customSprite->setID("custom-portrait"_spr);
            customSprite->setPosition(m_characterSprite->getPosition());

            float maxSide = std::max(customSprite->getContentSize().width, customSprite->getContentSize().height);
            if (maxSide > 0.f) {
                customSprite->setScale(65.f / maxSide);
            }

            m_mainLayer->addChild(customSprite, m_characterSprite->getZOrder());
        }
    }
};
