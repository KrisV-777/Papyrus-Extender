#include "Actor.h"

#undef GetObject
#undef min
#undef max

#include <frozen/map.h>
#include <frozen/string.h>

#include "Data/ActorManager.h"
#include "common/KrisV/Util/Actor.h"
#include "common/KrisV/Util/Keywords.h"

namespace Papyrus::Actor
{
    RE::BSFixedString GetRaceType(STATICARGS, RE::Actor* a_actor)
    {
        if (!a_actor) {
            TRACESTACK("Actor is null");
            return "";
        }
        const auto ret = Util::GetRaceType(a_actor);
        if (ret.empty()) {
            TRACESTACK("Failed to get race type");
        }
        return ret;
    }

    void SetActorCalmed(STATICARGS, RE::Actor* a_actor, bool a_calmed)
    {
        if (!a_actor) {
            TRACESTACK("Actor is null");
            return;
        }
        Data::ActorManager::GetSingleton()->SetActorCalmed(a_actor, a_calmed);
    }

    void SetActorFrozen(STATICARGS, RE::Actor* a_target, bool a_frozen)
    {
        if (!a_target) {
            TRACESTACK("Actor is null");
            return;
        }
        Data::ActorManager::GetSingleton()->SetActorFrozen(a_target, a_frozen);
    }

    bool IsActorCalmed(STATICARGS, RE::Actor* a_actor)
    {
        if (!a_actor) {
            TRACESTACK("Actor is null");
            return false;
        }
        return Data::ActorManager::GetSingleton()->IsCalmed(a_actor);
    }

    bool IsActorFrozen(STATICARGS, RE::Actor* a_actor)
    {
        if (!a_actor) {
            TRACESTACK("Actor is null");
            return false;
        }
        return Data::ActorManager::GetSingleton()->IsCollisionFrozen(a_actor);
    }

    std::vector<RE::Actor*> GetDetectedActors(STATICARGS, RE::Actor* a_actor)
    {
        if (!a_actor) {
            TRACESTACK("Actor is null");
            return {};
        }
        std::vector<RE::Actor*> retval;
        const auto processLists = RE::ProcessLists::GetSingleton();
        for (const auto& actorHandle : processLists->highActorHandles) {
            const auto it = actorHandle.get().get();
            if (!it)
                continue;
            if (a_actor->RequestDetectionLevel(it) > 0) {
                retval.push_back(it);
            }
        }
        return retval;
    }

    std::vector<RE::Actor*> GetDetectedBy(STATICARGS, RE::Actor* a_actor)
    {
        if (!a_actor) {
            TRACESTACK("Actor is null");
            return {};
        }
        std::vector<RE::Actor*> retval;
        const auto processLists = RE::ProcessLists::GetSingleton();
        for (const auto& actorHandle : processLists->highActorHandles) {
            const auto it = actorHandle.get().get();
            if (!it)
                continue;
            if (it->RequestDetectionLevel(a_actor) > 0) {
                retval.push_back(it);
            }
        }
        return retval;
    }

    std::vector<RE::TESForm*> GetWornForms(STATICARGS, RE::Actor* a_actor)
    {
        if (!a_actor) {
            TRACESTACK("Actor is null");
            return {};
        }
        std::vector<RE::TESForm*> ret;
        auto inventory = a_actor->GetInventory([&](RE::TESBoundObject& a_object) {
            return a_object.GetPlayable() && a_object.GetName()[0] != '\0';
        });
        for (const auto& [form, data] : inventory) {
            if (!data.second->IsWorn()) {
                continue;
            }
            ret.push_back(form);
        }
        return ret;
    }

    std::vector<RE::TESObjectARMO*> GetWornArmor(STATICARGS, RE::Actor* a_actor, uint32_t a_slotmask)
    {
        if (!a_actor) {
            TRACESTACK("Actor is null");
            return {};
        }
        std::vector<RE::TESObjectARMO*> ret;
        auto inventory = a_actor->GetInventory([&](RE::TESBoundObject& a_object) {
            return a_object.IsArmor() && a_object.GetPlayable() && a_object.GetName()[0] != '\0';
        });
        for (const auto& [form, data] : inventory) {
            if (!data.second->IsWorn()) {
                continue;
            }
            const auto item = data.second.get();
            const auto armo = item ? item->GetObject()->As<RE::TESObjectARMO>() : nullptr;
            if (!armo) {
                continue;
            } else if (a_slotmask) {
                const auto slots = armo->GetSlotMask().underlying();
                if ((slots & a_slotmask) == 0) {
                    continue;
                }
            }
            ret.push_back(armo);
        }
        return ret;
    }

    std::vector<RE::BGSKeyword*> WornHasKeywords(STATICARGS, RE::Actor* a_actor, std::vector<RE::BGSKeyword*> a_kwds)
    {
        if (!a_actor) {
            TRACESTACK("Actor is nullptr");
            return std::vector<RE::BGSKeyword*>{};
        }
        std::unordered_set<RE::BGSKeyword*> worn{};
        const auto inv = a_actor->GetInventory([](RE::TESBoundObject& a_object) {
            return a_object.IsArmor();
        });
        for (const auto& [item, invData] : inv) {
            const auto& [count, entry] = invData;
            if (count <= 0 || !entry->IsWorn())
                continue;
            const auto kwdItm = Keywords::AsKeywordForm(item);
            if (!kwdItm)
                continue;
            for (const auto& kwd : a_kwds) {
                if (kwd && kwdItm->HasKeyword(kwd)) {
                    worn.insert(kwd);
                }
            }
        }
        return std::vector<RE::BGSKeyword*>{ worn.begin(), worn.end() };
    }

    std::vector<RE::BGSKeyword*> WornHasKeywordStrings(STATICARGS, RE::Actor* a_actor, std::vector<RE::BSFixedString> a_kwds, bool a_partialmatch)
    {
        if (!a_actor) {
            TRACESTACK("Actor is nullptr");
            return std::vector<RE::BGSKeyword*>{};
        }
        std::unordered_set<RE::BGSKeyword*> worn{};
        const auto inv = a_actor->GetInventory([](RE::TESBoundObject& a_object) {
            return a_object.IsArmor();
        });
        for (const auto& [item, invData] : inv) {
            const auto& [count, entry] = invData;
            if (count <= 0 || entry->IsWorn())
                continue;
            const auto kwdItm = Keywords::AsKeywordForm(item);
            if (!kwdItm)
                continue;
            for (auto& kwdStr : a_kwds) {
                if (kwdStr.empty())
                    continue;
                if (a_partialmatch) {
                    RE::BGSKeyword* kwd = nullptr;
                    kwdItm->ForEachKeyword([&](auto* a_keyword) {
                        if (a_keyword->formEditorID.contains(kwdStr)) {
                            kwd = a_keyword;
                            return RE::BSContainer::ForEachResult::kStop;
                        }
                        return RE::BSContainer::ForEachResult::kContinue;
                    });
                    if (kwd) {
                        worn.insert(kwd);
                    }
                } else {
                    const auto kwd = RE::TESForm::LookupByEditorID<RE::BGSKeyword>(kwdStr);
                    if (kwd && kwdItm->HasKeyword(kwd)) {
                        worn.insert(kwd);
                    }
                }
            }
        }
        return std::vector<RE::BGSKeyword*>{ worn.begin(), worn.end() };
    }

    float GetRunSpeed(STATICARGS, RE::Actor* a_actor)
    {
        if (!a_actor) {
            TRACESTACK("Actor is null");
            return 0.0f;
        }
        return a_actor->GetRunSpeed();
    }

    float GetJogSpeed(STATICARGS, RE::Actor* a_actor)
    {
        if (!a_actor) {
            TRACESTACK("Actor is null");
            return 0.0f;
        }
        return a_actor->GetJogSpeed();
    }

    float GetFastWalkSpeed(STATICARGS, RE::Actor* a_actor)
    {
        if (!a_actor) {
            TRACESTACK("Actor is null");
            return 0.0f;
        }
        return a_actor->GetFastWalkSpeed();
    }

    float GetWalkSpeed(STATICARGS, RE::Actor* a_actor)
    {
        if (!a_actor) {
            TRACESTACK("Actor is null");
            return 0.0f;
        }
        return a_actor->GetWalkSpeed();
    }

    RE::Actor* GetPlayerSpeechTarget(RE::StaticFunctionTag*)
    {
        if (auto speakerObjPtr = RE::MenuTopicManager::GetSingleton()->speaker) {
            if (auto speakerPtr = speakerObjPtr.get()) {
                if (auto speaker = speakerPtr.get()) {
                    return speaker->As<RE::Actor>();
                }
            }
        }
        return nullptr;
    }

    void Dismount(STATICARGS, RE::Actor* a_actor)
    {
        if (!a_actor) {
            TRACESTACK("Dismount: actor is null");
            return;
        }
        // source: BTPS (https://gitlab.com/Shrimperator/skyrim-mod-betterthirdpersonselection)
        typedef __int64(__fastcall DismountActor_func)(RE::Actor*);
        static auto DismountActor = RELOCATION_ID(36882, 37906);
        static auto dismount = REL::Relocation<DismountActor_func>{ DismountActor };
        dismount(a_actor);
    }

}  // namespace Papyrus::Actor
