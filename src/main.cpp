#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

static constexpr std::array<std::pair<int, cocos2d::ccColor3B>, 6> specialColors = {{
    {1000, {40, 125, 255}},
    {1001, {0, 102, 255}},
    {1002, {255, 255, 255}},
    {1004, {255, 255, 255}},
    {1013, {40, 125, 255}},
    {1014, {40, 125, 255}}
}};

void setColorActionValues(auto* colorAction, const cocos2d::ccColor3B& color) {
    if (!colorAction) return;

    colorAction->m_color = color;
    colorAction->m_fromColor = color;
    colorAction->m_toColor = color;
    colorAction->m_currentOpacity = 1.f;
    colorAction->m_fromOpacity = 1.f;
    colorAction->m_toOpacity = 1.f;
    colorAction->m_blending = false;

    if (colorAction->m_colorSprite) {
        colorAction->m_colorSprite->m_color = color;
        colorAction->m_colorSprite->m_opacity = 1.f;
    }
}

class $modify(MyEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto menu = typeinfo_cast<CCMenu*>(this->querySelector("delete-category-menu > delete-button-menu"));
        if (!menu) return true;

        CCLabelBMFont* label = CCLabelBMFont::create("Delete\nDeco", "goldFont.fnt");
        label->setScale(.375f);
        label->setAlignment(kCCTextAlignmentCenter);

        CCMenuItemSpriteExtra* trashButton = EditorUI::getSpriteButton("edit_delBtn_001.png", menu_selector(MyEditorUI::onDeleteDeco), 0, menu, .9f, 4, {0.f, 0.f});
        trashButton->setID("delete-deco-button"_spr);
        trashButton->addChildAtPosition(label, Anchor::Center);
        menu->addChild(trashButton);
        menu->updateLayout();
        return true;
    }

    void onDeleteDeco(CCObject* sender) {
        if (!m_editorLayer) return;

        CCArray* objectsToDelete = CCArray::create();
        for (GameObject* obj : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            if (obj && obj->m_objectType == GameObjectType::Decoration && obj->m_groups.empty()) {
                objectsToDelete->addObject(obj);
            }
        }

        if (m_editorLayer->m_undoObjects) {
            for (GameObject* obj : CCArrayExt<GameObject*>(objectsToDelete)) {
                if (obj) EditorUI::deleteObject(obj, true);
            }
            m_editorLayer->m_undoObjects->addObject(UndoObject::createWithArray(objectsToDelete, UndoCommand::Delete));
        }

        auto* em = m_editorLayer->m_levelSettings->m_effectManager;
        if (!em) return;
        
        for (int id = 1; id < 1000; ++id) {
            setColorActionValues(em->getColorAction(id), {255, 255, 255});
        }
        
        for (const auto& [id, color] : specialColors) {
            setColorActionValues(em->getColorAction(id), color);
        }
    }
};