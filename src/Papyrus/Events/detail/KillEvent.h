#pragma once

#include "Papyrus/Events/EventManager.h"

namespace Papyrus::Events::detail
{
    struct KillEvent :
      public Singleton<KillEvent>,
      public RE::BSTEventSink<RE::TESDeathEvent>
    {
#define KILL_REGISTRATION(type, method)                             \
    if (!obj || !killer) {                                          \
        a_vm->TraceStack("recipient or killer is none", a_stackID); \
        return;                                                     \
    }                                                               \
    EventManager::GetSingleton()->_##type.method(obj, killer->GetFormID());

        static void RegisterForOnKilling(STATICARGS, RE::Actor* obj, RE::Actor* killer) { KILL_REGISTRATION(Killing, Register); }
        static void RegisterForOnKilling_Alias(STATICARGS, RE::BGSRefAlias* obj, RE::Actor* killer) { KILL_REGISTRATION(Killing, Register); }
        static void RegisterForOnKilling_MgEff(STATICARGS, RE::ActiveEffect* obj, RE::Actor* killer) { KILL_REGISTRATION(Killing, Register); }
        static void UnregisterForOnKilling(STATICARGS, RE::Actor* obj, RE::Actor* killer) { KILL_REGISTRATION(Killing, Unregister); }
        static void UnregisterForOnKilling_Alias(STATICARGS, RE::BGSRefAlias* obj, RE::Actor* killer) { KILL_REGISTRATION(Killing, Unregister); }
        static void UnregisterForOnKilling_MgEff(STATICARGS, RE::ActiveEffect* obj, RE::Actor* killer) { KILL_REGISTRATION(Killing, Unregister); }

        static void RegisterForOnKilled(STATICARGS, RE::Actor* obj, RE::Actor* killer) { KILL_REGISTRATION(Killed, Register); }
        static void RegisterForOnKilled_Alias(STATICARGS, RE::BGSRefAlias* obj, RE::Actor* killer) { KILL_REGISTRATION(Killed, Register); }
        static void RegisterForOnKilled_MgEff(STATICARGS, RE::ActiveEffect* obj, RE::Actor* killer) { KILL_REGISTRATION(Killed, Register); }
        static void UnregisterForOnKilled(STATICARGS, RE::Actor* obj, RE::Actor* killer) { KILL_REGISTRATION(Killed, Unregister); }
        static void UnregisterForOnKilled_Alias(STATICARGS, RE::BGSRefAlias* obj, RE::Actor* killer) { KILL_REGISTRATION(Killed, Unregister); }
        static void UnregisterForOnKilled_MgEff(STATICARGS, RE::ActiveEffect* obj, RE::Actor* killer) { KILL_REGISTRATION(Killed, Unregister); }

#undef KILL_REGISTRATION

      protected:
        using EventResult = RE::BSEventNotifyControl;
        EventResult ProcessEvent(const RE::TESDeathEvent* a_event, RE::BSTEventSource<RE::TESDeathEvent>*) override
        {
            if (!a_event) {
                return EventResult::kContinue;
            }
            const auto killer = a_event->actorKiller ? a_event->actorKiller->As<RE::Actor>() : nullptr;
            const auto victim = a_event->actorDying ? a_event->actorDying->As<RE::Actor>() : nullptr;
            if (!killer || !victim) {
                return EventResult::kContinue;
            }
            const auto mnger = Papyrus::Events::EventManager::GetSingleton();
            if (a_event->dead) {
                mnger->_Killed.QueueEvent(killer->GetFormID(), victim);
            } else {
                mnger->_Killing.QueueEvent(killer->GetFormID(), victim);
            }
            return EventResult::kContinue;
        }

      public:
        static inline void Register(VM* a_vm)
        {
            REGISTERFUNC(RegisterForOnKilling, "SPE_Events", true);
            REGISTERFUNC(RegisterForOnKilling_Alias, "SPE_Events", true);
            REGISTERFUNC(RegisterForOnKilling_MgEff, "SPE_Events", true);
            REGISTERFUNC(UnregisterForOnKilling, "SPE_Events", true);
            REGISTERFUNC(UnregisterForOnKilling_Alias, "SPE_Events", true);
            REGISTERFUNC(UnregisterForOnKilling_MgEff, "SPE_Events", true);

            REGISTERFUNC(RegisterForOnKilled, "SPE_Events", true);
            REGISTERFUNC(RegisterForOnKilled_Alias, "SPE_Events", true);
            REGISTERFUNC(RegisterForOnKilled_MgEff, "SPE_Events", true);
            REGISTERFUNC(UnregisterForOnKilled, "SPE_Events", true);
            REGISTERFUNC(UnregisterForOnKilled_Alias, "SPE_Events", true);
            REGISTERFUNC(UnregisterForOnKilled_MgEff, "SPE_Events", true);

            const auto script = RE::ScriptEventSourceHolder::GetSingleton();
            script->AddEventSink<RE::TESDeathEvent>(GetSingleton());

            logger::info("Initialized KillEvent"sv);
        }
    };
}  // namespace Papyrus::Events::detail
