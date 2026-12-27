#include "AutoDeco.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;
using namespace autodeco;

class $modify(AutoDecoUI, EditorUI) {
    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel)) return false;
        if (Mod::get()->getSettingValue<bool>("enable-hotkey")) {
            auto* listener = EventListenerKeyboard::create();
            listener->onKeyPressed = [this](enumKeyCodes key, double) {
                if (key == KEY_F8) promptAI(nullptr);
            };
            this->addChild(listener);
        }
        auto* btn = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png"),
            this, menu_selector(AutoDecoUI::promptAI));
        if (auto* menu = this->getChildByType<CCMenu>(0)) {
            menu->addChild(btn);
            btn->setPosition(menu->getContentSize() / 2 + CCPoint{40, 0});
        }
        return true;
    }

    void promptAI(CCObject*) {
        auto* popup = geode::Popup<>::create("Auto Deco AI", {380, 200});
        if (!popup) return;
        auto* input = TextInput::create(320, "e.g. 20 red spikes line");
        input->setPosition({190, 120});
        input->setCommonFilter(CommonFilter::Any);
        popup->addChild(input);

        auto* go = ButtonSprite::create("Place");
        auto* goBtn = CCMenuItemSpriteExtra::create(go, this, menu_selector(AutoDecoUI::onGo));
        goBtn->setUserData(input);
        auto* menu = CCMenu::create();
        menu->addChild(goBtn);
        menu->setPosition({190, 60});
        popup->addChild(menu);

        popup->setID("autodeco-popup");
        popup->show();
    }

    void onGo(CCObject* sender) {
        auto* btn = static_cast<CCMenuItemSpriteExtra*>(sender);
        auto* input = static_cast<TextInput*>(btn->getUserData());
        if (input) AutoDeco::get().run(input->getString());
    }
};

$on_mod(Loaded) {
    log::info("AutoDeco AI loaded — F8 or toolbar button opens the prompt");
}
