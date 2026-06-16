#include "Bone.h"

CBone::CBone()
{
}

CBone::~CBone()
{
}

HRESULT CBone::Initialize(ifstream& file)
{
	BONE_HEADER boneHeader{};
	file.read(reinterpret_cast<char*>(&boneHeader), sizeof(BONE_HEADER));

	strcpy_s(m_szName, boneHeader.szName);
	m_iParentBoneIndex = boneHeader.iParentBoneIndex;
	m_TransformationMatrix = boneHeader.TransformationMatrix;

	return S_OK;
}

void CBone::Update_TransformationMatrix(fmatrix_t TransformationMatrix)
{
	XMStoreFloat4x4(&m_TransformationMatrix, TransformationMatrix);
}

void CBone::Update_CombinedTransformationMatrix(const vector<shared_ptr<CBone>>& Bones, fmatrix_t PreTransformMatrix)
{
	if (-1 == m_iParentBoneIndex)
	{
		XMStoreFloat4x4(&m_CombinedTransformationMatrix,
			XMLoadFloat4x4(&m_TransformationMatrix) * PreTransformMatrix);
	}
	else
	{
		XMStoreFloat4x4(&m_CombinedTransformationMatrix,
			XMLoadFloat4x4(&m_TransformationMatrix) * Bones[m_iParentBoneIndex]->Get_CombinedTransformationMatrix());
	}
}

shared_ptr<CBone> CBone::Create(ifstream& file)
{
	auto pInstance = shared_ptr<CBone>(new CBone());

	if (FAILED(pInstance->Initialize(file)))
		return nullptr;

	return pInstance;
}

shared_ptr<CBone> CBone::Clone()
{
	return shared_ptr<CBone>(new CBone(*this));
}
