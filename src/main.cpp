#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "LevelDatabase.hpp"
#include <algorithm>
#include <iomanip>
#include <sstream>

using namespace geode::prelude;
using precision::Kind;

namespace {
Kind objectKind(GameObject* object) {
    using T = GameObjectType;
    switch (object->m_objectType) {
        case T::Hazard: case T::AnimatedHazard: return Kind::Hazard;
        case T::YellowJumpRing: case T::PinkJumpRing: case T::GravityRing:
        case T::GreenRing: case T::DropRing: case T::RedJumpRing:
        case T::CustomRing: case T::DashRing: case T::GravityDashRing:
        case T::SpiderOrb: case T::TeleportOrb: return Kind::Orb;
        case T::YellowJumpPad: case T::PinkJumpPad: case T::GravityPad:
        case T::RedJumpPad: case T::SpiderPad: return Kind::Pad;
        case T::InverseGravityPortal: case T::NormalGravityPortal:
        case T::ShipPortal: case T::CubePortal: case T::BallPortal:
        case T::UfoPortal: case T::WavePortal: case T::RobotPortal:
        case T::SpiderPortal: case T::SwingPortal: case T::RegularSizePortal:
        case T::MiniSizePortal: case T::DualPortal: case T::SoloPortal:
        case T::TeleportPortal: case T::GravityTogglePortal: return Kind::Portal;
        case T::Solid: case T::Slope: case T::Breakable: return Kind::Solid;
        default: return Kind::Other;
    }
}
std::string clean(std::string text) {
    for (char& c : text) if (c == '<' || c == '>' || c == '\n' || c == '\r') c = ' ';
    if (text.size() > 45) text.resize(45);
    return text;
}
}

class $modify(PrecisionEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;
        auto menu = CCMenu::create();
        menu->setID("precision-analyzer-menu"_spr);
        auto size = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({size.width - 47.f, size.height - 72.f});
        auto sprite = ButtonSprite::create("Scan");
        sprite->setScale(0.65f);
        auto button = CCMenuItemSpriteExtra::create(sprite, this, menu_selector(PrecisionEditorUI::onPrecisionScan));
        menu->addChild(button);
        this->addChild(menu, 100);
        return true;
    }

    void onPrecisionScan(CCObject*) {
        auto* layer = m_editorLayer;
        if (!layer || !layer->m_level || !layer->getAllObjects()) return;
        std::vector<precision::Object> objects;
        for (auto* o : CCArrayExt<GameObject*>(layer->getAllObjects())) {
            auto p = o->getPosition();
            objects.push_back({p.x, p.y, objectKind(o)});
        }
        auto scan = precision::analyze(objects);
        if (scan.objects == 0) {
            FLAlertLayer::create("Precision Analyzer", "There are no objects to scan.", "OK")->show();
            return;
        }
        auto* level = layer->m_level;
        std::string name = clean(level->m_levelName);
        if (name.empty()) name = "Untitled";
        auto id = level->m_levelID.value();
        // Local levels can have ID 0. Their name and creator form a best-effort key.
        std::string key = id > 0 ? "id:" + std::to_string(id) : "local:" + level->m_creatorName + ":" + level->m_levelName;
        auto db = precision::readDatabase(Mod::get()->getSavedValue<std::string>("scans", ""));
        auto matches = precision::findMatches(scan, key, db);
        precision::upsert(db, {key, name, scan});
        Mod::get()->setSavedValue("scans", precision::writeDatabase(db));

        std::ostringstream text;
        text << std::fixed << std::setprecision(1)
             << "<cy>" << name << "</c>  |  " << scan.objects << " objects\n"
             << "Span: " << scan.lengthBlocks << " blocks\n"
             << "Orbs: " << scan.orbs << "  Pads: " << scan.pads << "  Hazards: " << scan.hazards << "\n"
             << "Orbs / 100 blocks: " << scan.orbDensity << "\n"
             << "Hazards / 100 blocks: " << scan.hazardDensity << "\n";
        if (scan.hasOrbGap) text << "Orb x-gap: min " << scan.minOrbGap << ", median " << scan.medianOrbGap << " blocks\n";
        else text << "Orb x-gap: unavailable\n";
        text << "\n<cy>Closest saved scans</c> (layout only):\n";
        if (matches.empty()) text << "None yet. Scan other levels in the editor.\n";
        else for (auto const& match : matches) text << clean(match.record.name) << " (distance " << match.distance << ")\n";
        text << "\nNot measured: click/release windows or difficulty. Objects can be optional or moved by triggers.";
        FLAlertLayer::create("Precision Analyzer", text.str(), "OK")->show();
    }
};
