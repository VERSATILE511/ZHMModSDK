#include "Sprint.h"
#include "SprintMath.h"

#include "Logging.h"
#include "IconsMaterialDesign.h"

#include <Glacier/ZGameLoopManager.h>
#include <Glacier/SGameUpdateEvent.h>
#include <Glacier/ZHitman5.h>

#include "Glacier/ZInputActionManager.h"
#include "Glacier/ZSpatialEntity.h"

Sprint::Sprint() : m_SprintAction("Boost") {}

Sprint::~Sprint() {
    const ZMemberDelegate<Sprint, void(const SGameUpdateEvent&)> s_Delegate(this, &Sprint::OnFrameUpdate);
    Globals::GameLoopManager->UnregisterFrameUpdate(s_Delegate, 1, EUpdateMode::eUpdatePlayMode);
}

void Sprint::OnEngineInitialized() {
    const ZMemberDelegate<Sprint, void(const SGameUpdateEvent&)> s_Delegate(this, &Sprint::OnFrameUpdate);
    Globals::GameLoopManager->RegisterFrameUpdate(s_Delegate, 1, EUpdateMode::eUpdatePlayMode);

    // Change lshift here to use a different key.
    const char* binds = "SprintInput={Boost=hold(kb,lshift);};";

    if (!ZInputActionManager::AddBindings(binds))
        Logger::Error("[Sprint] Failed to add key binding.");
}

void Sprint::OnDrawMenu() {
    ImGui::Checkbox(ICON_MD_MAN " SPRINT", &m_Enabled);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(ImGui::GetFrameHeight() * 4.f);
    ImGui::SliderFloat("##SprintMultiplier", &m_Multiplier, 1.f, 2.5f, "%.1fx");
}

void Sprint::OnFrameUpdate(const SGameUpdateEvent& p_UpdateEvent) {
    auto s_LocalHitman = SDK()->GetLocalPlayer();

    if (!s_LocalHitman) {
        m_HasLastPosition = false;
        return;
    }

    const auto s_Spatial = s_LocalHitman.m_entityRef.QueryInterface<ZSpatialEntity>();

    if (!s_Spatial) {
        m_HasLastPosition = false;
        return;
    }

    auto s_Transform = s_Spatial->GetObjectToWorldMatrix();

    if (m_Enabled && m_HasLastPosition && Functions::ZInputAction_Digital->Call(&m_SprintAction, -1)) {
        float s_ExtraX = 0.f;
        float s_ExtraY = 0.f;

        if (SprintMath::ExtraStep(
            s_Transform.Trans.x - m_LastX,
            s_Transform.Trans.y - m_LastY,
            s_Transform.Trans.z - m_LastZ,
            static_cast<float>(p_UpdateEvent.m_GameTimeDelta.ToSeconds()),
            m_Multiplier, s_ExtraX, s_ExtraY
        )) {
            s_Transform.Trans.x += s_ExtraX;
            s_Transform.Trans.y += s_ExtraY;
            s_Spatial->SetObjectToWorldMatrixFromEditor(s_Transform);
        }
    }

    // Remember where he ended up, so the boost is never counted twice.
    m_LastX = s_Transform.Trans.x;
    m_LastY = s_Transform.Trans.y;
    m_LastZ = s_Transform.Trans.z;
    m_HasLastPosition = true;
}

DEFINE_ZHM_PLUGIN(Sprint);
