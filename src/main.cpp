#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

#include <algorithm>
#include <cstdio>
#include <cstdint>

using namespace geode::prelude;

class $modify(WaveAssistantPlayer, PlayerObject) {
    struct Fields {
        cocos2d::CCLabelBMFont* hud = nullptr;
        float heldSeconds = 0.0f;
    };

    void update(float dt) {
        PlayerObject::update(dt);

        auto* mod = Mod::get();
        const bool enabled = mod->getSettingValue<bool>("enabled");
        const bool showHud = mod->getSettingValue<bool>("show-player-hud");

        // Only display the assistant while this player is actively in Wave mode.
        if (!enabled || !showHud || !m_isDart || m_isDead) {
            m_fields->heldSeconds = 0.0f;
            if (m_fields->hud) {
                m_fields->hud->setVisible(false);
            }
            return;
        }

        if (!m_fields->hud) {
            m_fields->hud = cocos2d::CCLabelBMFont::create("WAVE  DOWN", "bigFont.fnt");
            if (!m_fields->hud) {
                return;
            }

            m_fields->hud->setAnchorPoint(cocos2d::CCPoint(0.5f, 0.0f));
            this->addChild(m_fields->hud, 1000);
        }

        const bool isHolding = this->buttonDown(PlayerButton::Jump);
        const float safeDt = std::clamp(dt, 0.0f, 0.05f);
        if (isHolding) {
            m_fields->heldSeconds = std::min(m_fields->heldSeconds + safeDt, 2.0f);
        } else {
            m_fields->heldSeconds = 0.0f;
        }

        const double sensitivity = std::clamp(
            mod->getSettingValue<double>("visual-sensitivity"), 0.5, 5.0
        );
        const bool showMeter = mod->getSettingValue<bool>("show-hold-meter");
        const double meterValue = std::clamp(
            static_cast<double>(m_fields->heldSeconds) * sensitivity * 100.0,
            0.0,
            100.0
        );

        char status[64] = {};
        if (isHolding) {
            if (showMeter) {
                std::snprintf(status, sizeof(status), "WAVE  UP  %d%%", static_cast<int>(meterValue));
            } else {
                std::snprintf(status, sizeof(status), "WAVE  UP");
            }
            m_fields->hud->setColor(cocos2d::ccColor3B{90, 220, 255});
        } else {
            std::snprintf(status, sizeof(status), "WAVE  DOWN");
            m_fields->hud->setColor(cocos2d::ccColor3B{255, 205, 115});
        }

        m_fields->hud->setString(status);
        m_fields->hud->setScale(static_cast<float>(std::clamp(
            mod->getSettingValue<double>("hud-scale"), 0.25, 0.8
        )));
        const auto offsetY = std::clamp<std::int64_t>(
            mod->getSettingValue<std::int64_t>("hud-offset-y"), 18, 90
        );
        m_fields->hud->setPosition(cocos2d::CCPoint(0.0f, static_cast<float>(offsetY)));

        // Keep the text upright while the Wave icon rotates.
        m_fields->hud->setRotation(-this->getRotation());
        m_fields->hud->setVisible(true);
    }
};
