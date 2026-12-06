#include "CustomMenu.h"

#include "common/KrisV/Interface/Interface.h"

namespace Internal::Interface
{
    CustomMenu::CustomMenu() :
      RE::IMenu()
    {
        this->inputContext = Context::kNone;
        this->depthPriority = RE::UI_DEPTH_PRIORITY::kStandard;
        this->menuFlags.set(
            Flag::kCustomRendering,
            Flag::kAssignCursorToRenderer,
            Flag::kUsesMenuContext,
            Flag::kDisablePauseMenu);

        auto scaleform = RE::BSScaleformManager::GetSingleton();
        bool success = scaleform->LoadMovieEx(this, filepath, [](RE::GFxMovieDef* a_def) -> void {
            a_def->SetState(
                RE::GFxState::StateType::kLog,
                RE::make_gptr<FlashLogger<CustomMenu>>().get());
        });
        if (!success)
            throw std::exception("Failed to load movie");

        auto& view = this->uiMovie;
        view->SetMouseCursorCount(0);
        FunctionManager::AttachSKSEFunctions(view);
    }

    void CustomMenu::Register()
    {
        RE::UI::GetSingleton()->Register(NAME, Create);
        logger::info("Registered Custom Menu");
    }

    RE::UI_MESSAGE_RESULTS CustomMenu::ProcessMessage(RE::UIMessage& a_message)
    {
        return RE::IMenu::ProcessMessage(a_message);
    }
}
