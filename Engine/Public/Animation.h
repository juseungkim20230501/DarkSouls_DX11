#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CAnimation final
{
private:
    CAnimation();
public:
    ~CAnimation();

public:
    const char_t* Get_Name() const { return m_szName; }
    f32_t         Get_Progress_Ratio() const { return (0.f < m_fDuration) ? (m_fCurrentTrackPosition / m_fDuration) : 1.f; }

public:
    HRESULT Initialize(ifstream& file, const vector<shared_ptr<class CBone>>& Bones);
    bool_t  Update_TransformationMatrix(f32_t fTimeDelta, const vector<shared_ptr<class CBone>>& Bones, bool_t isLoop);
    void    Update_TransformationMatrix_Masked(f32_t fTimeDelta, const vector<shared_ptr<class CBone>>& Bones, bool_t isLoop, const vector<bool_t>& BoneMask, f32_t fWeight, int32_t iAnchorBoneIndex);
    void    Reset() {
        m_fCurrentTrackPosition = 0.f;
        for (auto& iLeftKeyFrameIndex : m_iLeftKeyFrameIndices)
            iLeftKeyFrameIndex = 0;
    }

private:
    char_t   m_szName[MAX_PATH]       = {};
    f32_t    m_fDuration              = {};
    f32_t    m_fTickPerSecond         = {};
    f32_t    m_fCurrentTrackPosition  = {};

private:
    uint32_t                           m_iNumChannels = {};
    vector<shared_ptr<class CChannel>> m_Channels;
    vector<uint32_t>                   m_iLeftKeyFrameIndices;

public:
    static shared_ptr<CAnimation> Create(ifstream& file, const vector<shared_ptr<class CBone>>& Bones);
    shared_ptr<CAnimation>        Clone();
};

NS_END