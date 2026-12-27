#pragma once
#include "AIParser.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

namespace autodeco {

class AutoDeco {
public:
    static AutoDeco& get() { static AutoDeco a; return a; }

    void run(const std::string& command) {
        auto it = parser_.parse(command);
        auto* editor = LevelEditorLayer::get();
        if (!editor) { log::warn("AutoDeco: no editor open"); return; }
        if (it.kind == "clear") { clearAll(editor); return; }

        auto* obj = makeObject(it.objId);
        if (!obj) { log::warn("AutoDeco: unknown object id {}", it.objId); return; }

        auto origin = editor->m_objectLayer->getPosition();
        int n = std::min(it.count, (int)Mod::get()->getSettingValue<int64_t>("max-objects-per-command"));

        for (int i = 0; i < n; ++i) {
            cocos2d::CCPoint pos = positionFor(it.pattern, i, n, it.spacing, origin);
            auto* placed = editor->duplicateObject(obj, pos);
            if (placed) tint(placed, it.color, i, n);
        }
        editor->updateObjectLabel();
        log::info("AutoDeco: placed {} kind={} shape={} pattern={} color={}",
                  n, it.kind, it.shape, it.pattern, it.color);
    }

private:
    AIParser parser_;

    GameObject* makeObject(int id) {
        return EditorUI::get()->objectFromString(std::to_string(id), 0, 0);
    }

    cocos2d::CCPoint positionFor(const std::string& pattern, int i, int n, float sp, cocos2d::CCPoint origin) {
        float x = origin.x, y = origin.y;
        if (pattern == "line")   { x += i * sp; }
        else if (pattern == "grid") {
            int cols = std::max(1, (int)std::ceil(std::sqrt((double)n)));
            x += (i % cols) * sp;
            y += (i / cols) * sp;
        } else if (pattern == "arc") {
            float a = (float)i / std::max(1, n - 1) * 3.14159f;
            x += std::cos(a) * 120.f;
            y += std::sin(a) * 120.f;
        } else if (pattern == "border") {
            float t = (float)i * sp;
            if (t < sp)              { x += t; }
            else if (t < 2 * sp)     { x += sp; y += t - sp; }
            else if (t < 3 * sp)     { x += sp - (t - 2 * sp); y += sp; }
            else                     { y += sp - (t - 3 * sp); }
        } else {
            x += (std::rand() % 400) - 200;
            y += (std::rand() % 200) - 100;
        }
        return {x, y};
    }

    void tint(GameObject* obj, const std::string& color, int i, int n) {
        if (color == "default") return;
        cocos2d::ccColor3B c{255,255,255};
        if (color == "red")     c = {255, 60, 60};
        if (color == "blue")    c = {60, 120, 255};
        if (color == "gold")    c = {255, 200, 60};
        if (color == "purple")  c = {160, 60, 255};
        if (color == "rainbow") {
            float h = (float)i / std::max(1, n);
            c = { (GLubyte)(255 * std::abs(std::sin(h * 6.283f))),
                  (GLubyte)(255 * std::abs(std::sin(h * 6.283f + 2.094f))),
                  (GLubyte)(255 * std::abs(std::sin(h * 6.283f + 4.189f))) };
        }
        obj->setColor(c);
    }

    void clearAll(LevelEditorLayer* editor) {
        auto objs = editor->m_objects;
        for (int i = (int)objs->count() - 1; i >= 0; --i) {
            auto* obj = static_cast<GameObject*>(objs->objectAtIndex(i));
            if (obj && obj->m_colorRole == 0) editor->removeObject(obj, false);
        }
        log::info("AutoDeco: cleared");
    }
};
}
