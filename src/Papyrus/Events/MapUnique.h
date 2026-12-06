#pragma once

#include "detail/AnimationEventEx.h"
#include "detail/KillEvent.h"

namespace Papyrus::Events::MapUnique
{
    inline bool Register(VM* a_vm)
    {
        detail::AnimationEventEx::GetSingleton()->Register(a_vm);
        detail::KillEvent::GetSingleton()->Register(a_vm);
        return true;
    }

}  // namespace Papyrus::Events
