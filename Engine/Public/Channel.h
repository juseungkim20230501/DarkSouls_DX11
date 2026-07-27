#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

class CChannel
{
private:
    CChannel();
public:
    ~CChannel();

public:
    int32_t Get_BoneIndex() const { return m_iBoneIndex; }

public:
    HRESULT  Initialize(ifstream& file, const vector<shared_ptr<class CBone>>& Bones);
    void     Update_TransformationMatrix(f32_t fCurrentTrackPosition, const vector<shared_ptr<class CBone>>& Bones, uint32_t* pLeftKeyFrameIndex);
    matrix_t Compute_TransformationMatrix(f32_t fCurrentTrackPosition, uint32_t* pLeftKeyFrameIndex);

private:
    char_t           m_szName[MAX_PATH] = {};

    uint32_t         m_iNumKeyFrames = {};
    vector<KEYFRAME> m_KeyFrames;

    int32_t          m_iBoneIndex = { -1 };

public:
    static shared_ptr<CChannel> Create(ifstream& file, const vector<shared_ptr<class CBone>>& Bones);
};

NS_END
