#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <deque>
#include <numeric>

using namespace geode::prelude;

class $modify(WaveAssistantPlayer, PlayerObject) {
    struct Fields {
        cocos2d::CCLabelBMFont* hud = nullptr;
        cocos2d::CCSprite* icon = nullptr;
        bool wasHolding = false;
        float gameTime = 0.0f;
        float lastPressTime = -1.0f;
        std::deque<float> pressTimes;
        std::deque<float> intervals;
    };

    void update(float dt) {
        PlayerObject::update(dt);

        auto* mod = Mod::get();
        const bool enabled = mod->getSettingValue<bool>("enabled");
        const bool showHud = mod->getSettingValue<bool>("show-player-hud");

        if (!enabled || !showHud || !m_isDart || m_isDead) {
            m_fields->wasHolding = false;
            m_fields->lastPressTime = -1.0f;
            m_fields->pressTimes.clear();
            m_fields->intervals.clear();
            if (m_fields->hud) m_fields->hud->setVisible(false);
            if (m_fields->icon) m_fields->icon->setVisible(false);
            return;
        }

        const float safeDt = std::clamp(dt, 0.0f, 0.05f);
        m_fields->gameTime += safeDt;
        const bool holding = this->buttonDown(PlayerButton::Jump);

        // Record one event for each new press. The mod observes input only;
        // it never generates or changes player input.
        if (holding && !m_fields->wasHolding) {
            const float now = m_fields->gameTime;
            if (m_fields->lastPressTime >= 0.0f) {
                const float interval = now - m_fields->lastPressTime;
                if (interval > 0.015f && interval < 2.0f) {
                    m_fields->intervals.push_back(interval);
                    while (m_fields->intervals.size() > 8) m_fields->intervals.pop_front();
                }
            }
            m_fields->lastPressTime = now;
            m_fields->pressTimes.push_back(now);
        }
        m_fields->wasHolding = holding;

        while (!m_fields->pressTimes.empty() &&
               m_fields->gameTime - m_fields->pressTimes.front() > 1.0f) {
            m_fields->pressTimes.pop_front();
        }

        if (!m_fields->hud) {
            m_fields->hud = cocos2d::CCLabelBMFont::create("WAVE ASSIST", "bigFont.fnt");
            if (!m_fields->hud) return;
            m_fields->hud->setAnchorPoint({0.5f, 0.0f});
            this->addChild(m_fields->hud, 1000);
        }

        const bool showIcon = mod->getSettingValue<bool>("show-icon");
        if (showIcon && !m_fields->icon) {
            auto iconPath = (Mod::get()->getResourcesDir() / "icon.png").string();
            m_fields->icon = cocos2d::CCSprite::create(iconPath.c_str());
            if (m_fields->icon) {
                m_fields->icon->setScale(0.12f);
                this->addChild(m_fields->icon, 1001);
            }
        }

        const int targetCps = static_cast<int>(std::clamp<std::int64_t>(
            mod->getSettingValue<std::int64_t>("target-cps"), 4, 20));
        const double tolerance = std::clamp(
            mod->getSettingValue<double>("timing-tolerance"), 0.10, 0.60);
        const float targetInterval = 1.0f / static_cast<float>(targetCps);
        const float currentCps = static_cast<float>(m_fields->pressTimes.size());

        float stability = 0.0f;
        float averageInterval = 0.0f;
        if (!m_fields->intervals.empty()) {
            averageInterval = std::accumulate(
                m_fields->intervals.begin(), m_fields->intervals.end(), 0.0f) /
                static_cast<float>(m_fields->intervals.size());
            if (m_fields->intervals.size() >= 2 && averageInterval > 0.0f) {
                float variance = 0.0f;
                for (float value : m_fields->intervals) {
                    const float delta = value - averageInterval;
                    variance += delta * delta;
                }
                variance /= static_cast<float>(m_fields->intervals.size());
                const float coefficient = std::sqrt(variance) / averageInterval;
                stability = std::clamp(100.0f - coefficient * 180.0f, 0.0f, 100.0f);
            } else {
                stability = 100.0f;
            }
        }

        const bool hasRhythm = !m_fields->intervals.empty();
        const float intervalError = hasRhythm
            ? std::abs(averageInterval - targetInterval) / targetInterval
            : 1.0f;
        const bool onTarget = hasRhythm && intervalError <= static_cast<float>(tolerance);

        const bool showRhythm = mod->getSettingValue<bool>("show-rhythm-feedback");
        char status[128] = {};
        if (showRhythm) {
            const char* pace = !hasRhythm ? "START" :
                (onTarget ? "ON BEAT" : (averageInterval > targetInterval ? "SLOW" : "FAST"));
            std::snprintf(status, sizeof(status), "WAVE  %.0f/ %d CPS  |  %s  |  %.0f%%",
                currentCps, targetCps, pace, stability);
        } else {
            std::snprintf(status, sizeof(status), "WAVE  %.0f CPS", currentCps);
        }
        m_fields->hud->setString(status);

        if (onTarget) {
            m_fields->hud->setColor({105, 245, 160});
        } else if (hasRhythm && intervalError <= static_cast<float>(tolerance) * 1.8f) {
            m_fields->hud->setColor({255, 215, 105});
        } else if (holding) {
            m_fields->hud->setColor({90, 205, 255});
        } else {
            m_fields->hud->setColor({255, 165, 115});
        }

        m_fields->hud->setScale(static_cast<float>(std::clamp(
            mod->getSettingValue<double>("hud-scale"), 0.25, 0.8)));
        const auto offsetY = std::clamp<std::int64_t>(
            mod->getSettingValue<std::int64_t>("hud-offset-y"), 18, 90);
        m_fields->hud->setPosition({0.0f, static_cast<float>(offsetY)});
        m_fields->hud->setRotation(-this->getRotation());
        m_fields->hud->setVisible(true);

        if (m_fields->icon) {
            m_fields->icon->setVisible(showIcon);
            m_fields->icon->setPosition({-72.0f, static_cast<float>(offsetY) + 10.0f});
            m_fields->icon->setRotation(-this->getRotation());
        }
    }
};
