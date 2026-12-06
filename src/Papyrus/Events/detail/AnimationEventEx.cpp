#include "AnimationEventEx.h"

namespace Papyrus::Events::detail
{
    namespace
    {
        const RE::Actor* GetActor(const RE::Actor* a_ref) { return a_ref; }
        const RE::Actor* GetActor(const RE::ActiveEffect* a_ref) { return a_ref->GetTargetActor(); }
        const RE::Actor* GetActor(const RE::BGSRefAlias* a_ref) { return a_ref->GetActorReference(); }

        template <class T>
        void RegisterEvent(VM* a_vm, StackID a_stackID, T* a_obj, const RE::BSFixedString& a_filter)
        {
            if (!a_obj) {
                a_vm->TraceStack("obj is none", a_stackID);
                return;
            }
            EventManager::GetSingleton()->_AnimationEventEx.Register(a_obj, AnimationEventEx_Filter{ a_filter }, true);
            if (const auto actor = GetActor(a_obj)) {
                actor->AddAnimationGraphEventSink(AnimationEventEx::GetSingleton());
            }
        }

        template <class T>
        void UnregisterEvent(VM* a_vm, StackID a_stackID, T* a_obj, const RE::BSFixedString& a_filter)
        {
            if (!a_obj) {
                a_vm->TraceStack("obj is none", a_stackID);
                return;
            }
            EventManager::GetSingleton()->_AnimationEventEx.Unregister(a_obj, AnimationEventEx_Filter{ a_filter }, true);
            if (const auto actor = GetActor(a_obj)) {
                actor->RemoveAnimationGraphEventSink(AnimationEventEx::GetSingleton());
            }
        }
    }

    void AnimationEventEx::RegisterForAnimationEventEx(STATICARGS, RE::Actor* obj, RE::BSFixedString filter)
    {
        RegisterEvent(a_vm, a_stackID, obj, filter);
    }
    void AnimationEventEx::RegisterForAnimationEventEx_Alias(STATICARGS, RE::BGSRefAlias* obj, RE::BSFixedString filter)
    {
        RegisterEvent(a_vm, a_stackID, obj, filter);
    }
    void AnimationEventEx::RegisterForAnimationEventEx_MgEff(STATICARGS, RE::ActiveEffect* obj, RE::BSFixedString filter)
    {
        RegisterEvent(a_vm, a_stackID, obj, filter);
    }
    void AnimationEventEx::UnregisterForAnimationEventEx(STATICARGS, RE::Actor* obj, RE::BSFixedString filter)
    {
        UnregisterEvent(a_vm, a_stackID, obj, filter);
    }
    void AnimationEventEx::UnregisterForAnimationEventEx_Alias(STATICARGS, RE::BGSRefAlias* obj, RE::BSFixedString filter)
    {
        UnregisterEvent(a_vm, a_stackID, obj, filter);
    }
    void AnimationEventEx::UnregisterForAnimationEventEx_MgEff(STATICARGS, RE::ActiveEffect* obj, RE::BSFixedString filter)
    {
        UnregisterEvent(a_vm, a_stackID, obj, filter);
    }
}  // namespace Papyrus::Events::detail
