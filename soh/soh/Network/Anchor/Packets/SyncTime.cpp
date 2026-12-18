#include <nlohmann/json.hpp>
#include <cstdlib>

#include "soh/Network/Anchor/Anchor.h"
#include "soh/Network/Anchor/ActorSync.h"

extern "C" {
#include "macros.h"
#include "variables.h"
extern PlayState* gPlayState;
}

// SYNC_TIME: one clock for everyone. Areas like Hyrule Field differ by day and night, and enemies only sync between
// players in the same version of an area. The time authority sends every second; a jump (Sun's Song, an inn) is sent by
// whoever made it and taken by all.

namespace {
constexpr u16 SNAP_THRESHOLD = 0x300; // ~16 in-game minutes, ~3.5 seconds of normal time
constexpr u16 JUMP_THRESHOLD = 0x1000; // More than a frame's worth: something changed the time
constexpr double SEND_INTERVAL_MS = 1000;

bool sTracking = false;
u16 sLastDayTime = 0;
double sLastSent = 0;

u16 TimeDiff(u16 a, u16 b) {
    return (u16)std::abs((s16)(a - b));
}

// Not while the game is moving the clock itself, or in the middle of anything that depends on it
bool CanSetTime() {
    return gPlayState != nullptr && gPlayState->csCtx.state == CS_STATE_IDLE &&
           gPlayState->transitionMode == TRANS_MODE_OFF && gSaveContext.nextDayTime == 0xFFFF &&
           gSaveContext.gameMode == GAMEMODE_NORMAL;
}

void SetTime(u16 dayTime) {
    gSaveContext.dayTime = dayTime;
    // The sky only moves forward on its own (Environment_Update)
    gSaveContext.skyboxTime = dayTime;
    sLastDayTime = dayTime;
}
} // namespace

uint32_t Anchor::TimeAuthorityId() {
    auto inGame = [&](const AnchorClient& client) {
        return client.self ? IsSaveLoaded()
                           : client.online && client.isSaveLoaded && client.clientVersion == clientVersion;
    };
    auto owner = clients.find(roomState.ownerClientId);
    if (owner != clients.end() && inGame(owner->second)) {
        return owner->first;
    }
    uint32_t lowest = 0;
    for (auto& [clientId, client] : clients) {
        if (inGame(client) && (lowest == 0 || clientId < lowest)) {
            lowest = clientId;
        }
    }
    return lowest;
}

void Anchor::SendPacket_SyncTime(bool jump) {
    nlohmann::json payload;
    payload["type"] = SYNC_TIME;
    payload["dayTime"] = gSaveContext.dayTime;
    payload["jump"] = jump;
    payload["quiet"] = true;
    SendJsonToRemote(payload);
}

// Every frame on the game thread (ProcessIncomingPacketQueue)
void Anchor::UpdateTimeSync() {
    if (!isConnected || !sessionReady || !IsSaveLoaded() || gPlayState == nullptr) {
        sTracking = false; // A save loading in changes the time; that isn't a jump to share
        return;
    }
    u16 now = gSaveContext.dayTime;
    if (!sTracking) {
        sTracking = true;
        sLastDayTime = now;
        return;
    }

    bool jumped = TimeDiff(now, sLastDayTime) > JUMP_THRESHOLD;
    sLastDayTime = now;
    double ms = AnchorActorSync::NowMs();
    if (jumped) {
        SendPacket_SyncTime(true);
        sLastSent = ms;
    } else if (TimeAuthorityId() == ownClientId && ms - sLastSent >= SEND_INTERVAL_MS) {
        SendPacket_SyncTime(false);
        sLastSent = ms;
    }
}

void Anchor::HandlePacket_SyncTime(nlohmann::json payload) {
    if (!IsSaveLoaded() || !payload.contains("dayTime") || !payload.contains("clientId")) {
        return;
    }
    uint32_t sender = payload["clientId"].get<uint32_t>();
    bool jump = payload.value("jump", false);
    if (!jump && sender != TimeAuthorityId()) {
        return;
    }
    u16 dayTime = payload["dayTime"].get<u16>();
    if (CanSetTime() && (jump || TimeDiff(dayTime, gSaveContext.dayTime) > SNAP_THRESHOLD)) {
        SetTime(dayTime);
    }
}
