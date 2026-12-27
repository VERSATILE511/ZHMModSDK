#pragma once

#include "IPluginInterface.h"
#include "Glacier/ZEntity.h"
#include "Glacier/ZInput.h"

class Sprint : public IPluginInterface {
public:
    Sprint();
    ~Sprint() override;

    void OnEngineInitialized() override;
    void OnDrawMenu() override;

private:
    void OnFrameUpdate(const SGameUpdateEvent& p_UpdateEvent);

private:
    bool m_Enabled = true;
    float m_Multiplier = 1.5f;
    bool m_HasLastPosition = false;
    float m_LastX = 0.f;
    float m_LastY = 0.f;
    float m_LastZ = 0.f;
    ZInputAction m_SprintAction;
};

DECLARE_ZHM_PLUGIN(Sprint)
