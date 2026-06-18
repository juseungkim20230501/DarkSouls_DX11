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

void CBone::Blend_TransformationMatrix(fmatrix_t FromMatrix, f32_t fWeight)
{
	vector_t vFromScale{}, vFromRotation{}, vFromTranslation{};
	vector_t vToScale{}, vToRotation{}, vToTranslation{};

	XMMatrixDecompose(&vFromScale, &vFromRotation, &vFromTranslation, FromMatrix);
	XMMatrixDecompose(&vToScale, &vToRotation, &vToTranslation, XMLoadFloat4x4(&m_TransformationMatrix));

	vector_t vScale       = XMVectorLerp(vFromScale, vToScale, fWeight);
	vector_t vRotation    = XMQuaternionSlerp(vFromRotation, vToRotation, fWeight);
	vector_t vTranslation = XMVectorLerp(vFromTranslation, vToTranslation, fWeight);

	XMStoreFloat4x4(&m_TransformationMatrix,
		XMMatrixAffineTransformation(vScale, XMVectorSet(0.f, 0.f, 0.f, 1.f), vRotation, vTranslation));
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
