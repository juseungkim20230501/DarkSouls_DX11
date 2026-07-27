#pragma once

#include "Engine_Defines.h"

/* aiNode     : 뼈의 상속 구조 */
/* aiBone     : 이 뼈가 어떤 정점에게, 얼마나 영향을 주는지? */
/* aiNodeAnim : 채널, 이 뼈가 특정 애니메이션 내에서 재생위치에 따라 어떤 상태들을 취해야하는가 */

NS_BEGIN(Engine)

class CBone final
{
private:
	CBone();
public:
	~CBone();

public:
	matrix_t Get_CombinedTransformationMatrix() const {
		return XMLoadFloat4x4(&m_CombinedTransformationMatrix);
	}
	matrix_t Get_TransformationMatrix() const {
		return XMLoadFloat4x4(&m_TransformationMatrix);
	}
	bool_t   Is_Root()         const { return m_iParentBoneIndex == -1; }
	int32_t  Get_ParentBoneIndex() const { return m_iParentBoneIndex; }
	vector_t Get_Translation() const {
		return XMVectorSet(m_TransformationMatrix._41, m_TransformationMatrix._42, m_TransformationMatrix._43, 0.f);
	}
	void Clear_Translation() {
		m_TransformationMatrix._41 = 0.f;
		m_TransformationMatrix._42 = 0.f;
		m_TransformationMatrix._43 = 0.f;
	}
	vector_t Get_Rotation() const {
		vector_t vScale, vRotation, vTranslation;
		XMMatrixDecompose(&vScale, &vRotation, &vTranslation, XMLoadFloat4x4(&m_TransformationMatrix));
		return vRotation;
	}
	void Set_Rotation(fvector_t vRotation) {
		vector_t vScale, vOldRotation, vTranslation;
		XMMatrixDecompose(&vScale, &vOldRotation, &vTranslation, XMLoadFloat4x4(&m_TransformationMatrix));
		XMStoreFloat4x4(&m_TransformationMatrix,
			XMMatrixScalingFromVector(vScale) * XMMatrixRotationQuaternion(vRotation) * XMMatrixTranslationFromVector(vTranslation));
	}
	void Clear_Y_Rotation() {
		vector_t vScale, vQuat, vTrans;
		XMMatrixDecompose(&vScale, &vQuat, &vTrans, XMLoadFloat4x4(&m_TransformationMatrix));
		float4_t q;
		XMStoreFloat4(&q, vQuat);
		vector_t vTwist = XMQuaternionNormalize(XMVectorSet(0.f, q.y, 0.f, q.w));
		vector_t vSwing = XMQuaternionNormalize(XMQuaternionMultiply(vQuat, XMQuaternionConjugate(vTwist)));
		XMStoreFloat4x4(&m_TransformationMatrix,
			XMMatrixScalingFromVector(vScale) *
			XMMatrixRotationQuaternion(vSwing) *
			XMMatrixTranslationFromVector(vTrans));
	}

public:
	HRESULT Initialize(ifstream& file);
	void    Update_TransformationMatrix(fmatrix_t TransformationMatrix);
	void    Blend_TransformationMatrix(fmatrix_t FromMatrix, f32_t fWeight);
	void    Update_CombinedTransformationMatrix(const vector<shared_ptr<CBone>>& Bones, fmatrix_t PreTransformMatrix);

public:
	bool_t Compare_Name(const char_t* pName) {
		return !strcmp(pName, m_szName);
	}

private:
	char_t     m_szName[MAX_PATH]             = {};
	int32_t    m_iParentBoneIndex             = { -1 };
	float4x4_t m_TransformationMatrix         = {};
	float4x4_t m_CombinedTransformationMatrix = {};

public:
	static shared_ptr<CBone> Create(ifstream& file);
	shared_ptr<CBone>        Clone();
};

NS_END
