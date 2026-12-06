ScriptName SPE_Events Hidden

; Similar to the Vanilla RegisterForAnimationEvent(). Supports payload data (Sound.NPCHumanCartRidePlayerEnter, etc).
Function RegisterForAnimationEventEx(Actor akReference, String asEventName) global native
Function RegisterForAnimationEventEx_Alias(ReferenceAlias akAlias, String asEventName) global native
Function RegisterForAnimationEventEx_MgEff(ActiveMagicEffect akMagicEffect, String asEventName) global native
Function UnregisterForAnimationEventEx(Actor akReference, String asEventName) global native
Function UnregisterForAnimationEventEx_Alias(ReferenceAlias akAlias, String asEventName) global native
Function UnregisterForAnimationEventEx_MgEff(ActiveMagicEffect akMagicEffect, String asEventName) global native
Event OnAnimationEventEx(Actor akReference, String asEventName, String asPayload)
EndEvent

; Inverse of OnDying(); Send OnKilling to the recipient when akKiller is in the process of killing another actor.
Function RegisterForOnKilling(Actor akRecipient, Actor akKiller) global native
Function RegisterForOnKilling_Alias(ReferenceAlias akRecipient, Actor akKiller) global native
Function RegisterForOnKilling_MgEff(ActiveMagicEffect akRecipient, Actor akKiller) global native
Function UnregisterForOnKilling(Actor akRecipient, Actor akKiller) global native
Function UnregisterForOnKilling_Alias(ReferenceAlias akRecipient, Actor akKiller) global native
Function UnregisterForOnKilling_MgEff(ActiveMagicEffect akRecipient, Actor akKiller) global native
Event OnKilling(Actor akVictim)
EndEvent

; Inverse of OnDeath(); Send OnKilled to the recipient when akKiller has killed another actor.
Function RegisterForOnKilled(Actor akRecipient, Actor akKiller) global native
Function RegisterForOnKilled_Alias(ReferenceAlias akRecipient, Actor akKiller) global native
Function RegisterForOnKilled_MgEff(ActiveMagicEffect akRecipient, Actor akKiller) global native
Function UnregisterForOnKilled(Actor akRecipient, Actor akKiller) global native
Function UnregisterForOnKilled_Alias(ReferenceAlias akRecipient, Actor akKiller) global native
Function UnregisterForOnKilled_MgEff(ActiveMagicEffect akRecipient, Actor akKiller) global native
Event OnKilled(Actor akVictim)
EndEvent
