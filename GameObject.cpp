#include "GameObject.h"
#include "Shader.h"

inline float RandF(float fMin, float fMax)
{
	return(fMin + ((float)rand() / (float)RAND_MAX) * (fMax - fMin));
}

XMVECTOR RandomUnitVectorOnSphere()
{
	XMVECTOR xmvOne = XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);
	XMVECTOR xmvZero = XMVectorZero();

	while (true)
	{
		XMVECTOR v = XMVectorSet(RandF(-1.0f, 1.0f), RandF(-1.0f, 1.0f), RandF(-1.0f, 1.0f), 0.0f);
		if (!XMVector3Greater(XMVector3LengthSq(v), xmvOne)) return(XMVector3Normalize(v));
	}
}

CGameObject::CGameObject()
{
	XMStoreFloat4x4(&m_xmf4x4World, XMMatrixIdentity());
}
CGameObject::~CGameObject()
{
	if (m_pMesh) m_pMesh->Release();
	if (m_pShader)
	{
		m_pShader->ReleaseShaderVariables();
		m_pShader->Release();
	}
}


void CGameObject::CreateShaderVariables(ID3D12Device* pd3dDevice, ID3D12GraphicsCommandList* pd3dCommandList)	//세이더 단계에 Set 해주는걸로 추정.
{

}
void CGameObject::ReleaseShaderVariables()
{

}

void CGameObject::UpdateShaderVariables(ID3D12GraphicsCommandList* pd3dCommandList)	//세이더 단계에 매핑되는 내용을 업데이트 최신화 시켜주는 부분.
{
	XMFLOAT4X4 xmf4x4World;
	XMFLOAT4 xmf4Color;
	XMStoreFloat4x4(&xmf4x4World, XMMatrixTranspose(XMLoadFloat4x4(&m_xmf4x4World)));
	XMStoreFloat4(&xmf4Color, XMLoadFloat4(&m_xmcColor));
	//객체의 월드 변환 행렬을 루트 상수(32-비트 값)를 통하여 셰이더 변수(상수 버퍼)로 복사한다. 
	pd3dCommandList->SetGraphicsRoot32BitConstants(0, 16, &xmf4x4World, 0);	// 쉐이더 코드에 전역 변수랑 매핑.b0번 레지스터에 16개 값을 0번 순서부터 넣어줄꺼다. 그리고 해당 값은 xmf4x4World 월드변환행렬에 행렬 값이다.
	pd3dCommandList->SetGraphicsRoot32BitConstants(2, 4, &xmf4Color, 0);	// 
}
void CGameObject::SetShader(CShader* pShader)
{
	if (m_pShader) m_pShader->Release();
	m_pShader = pShader;
	if (m_pShader) m_pShader->AddRef();
}
void CGameObject::SetMesh(CMesh* pMesh)
{
	if (m_pMesh) m_pMesh->Release();
	m_pMesh = pMesh;
	if (m_pMesh) m_pMesh->AddRef();
}
void CGameObject::SetColor(XMFLOAT4 xmf4Color)
{
	m_xmcColor = xmf4Color;
}
void CGameObject::SetDefaultColor(XMFLOAT4 xmf4Color)
{
	m_xmf4DefaultColor = xmf4Color;
	m_xmcColor = xmf4Color;
}
XMFLOAT4 CGameObject::GetColor()
{
	return m_xmcColor;
}
void CGameObject::ReleaseUploadBuffers()
{
	//정점 버퍼를 위한 업로드 버퍼를 소멸시킨다. 
	if (m_pMesh) m_pMesh->ReleaseUploadBuffers();
}
void CGameObject::UpdateBoundingBox()
{
	if (m_pMesh)
	{
		m_pMesh->GetBoundingBox().Transform(m_xmBoundingBox, XMLoadFloat4x4(&m_xmf4x4World));
		XMStoreFloat4(&m_xmBoundingBox.Orientation, XMQuaternionNormalize(XMLoadFloat4(&m_xmBoundingBox.Orientation)));
	}
}
void CGameObject::Animate(float fTimeElapsed)
{
	if (m_fMovingSpeed != 0.0f && m_moveActive) Move(m_xmf3MovingDirection, m_fMovingSpeed * fTimeElapsed);	//이건 게임내 cube들 움직임.
	else
	{
		if (Vector3::Distance(m_xmTargetPosition, GetPosition()) > 30)
		{
			Move(m_xmTargetDirection, m_fMovingSpeed * fTimeElapsed);
		}
	}

	UpdateBoundingBox();	//충돌 판정 obb박스를 회전마다 재정의 해주는 함수.
}
void CGameObject::OnPrepareRender()
{

}
void CGameObject::Render(ID3D12GraphicsCommandList* pd3dCommandList, CCamera* pCamera)
{
	if (IsVisible(pCamera))
	{
		//객체의 정보를 셰이더 변수(상수 버퍼)로 복사한다.  ==> 객체의 정보는 월드변환행렬을 의미한다.
		UpdateShaderVariables(pd3dCommandList);
		//게임 객체에 셰이더 객체가 연결되어 있으면 셰이더 상태 객체를 설정한다. 
		//if (m_pShader)
		//{
		//	//게임 객체의 월드 변환 행렬을 셰이더의 상수 버퍼로 전달(복사)한다. 
		//	m_pShader->UpdateShaderVariable(pd3dCommandList, &m_xmf4x4World);
		//	m_pShader->Render(pd3dCommandList, pCamera);
		//}
		if (m_pShader) m_pShader->Render(pd3dCommandList, pCamera);	//그래픽 파이프라인에 저장한다는 의미지.
		//게임 객체에 메쉬가 연결되어 있으면 메쉬를 렌더링한다. 
		if (m_pMesh) m_pMesh->Render(pd3dCommandList);
	}

}

void CGameObject::SetPosition(float x, float y, float z)
{
	m_xmf4x4World._41 = x;
	m_xmf4x4World._42 = y;
	m_xmf4x4World._43 = z;
}
void CGameObject::SetPosition(XMFLOAT3 xmf3Position)
{
	SetPosition(xmf3Position.x, xmf3Position.y, xmf3Position.z);
}
XMFLOAT3 CGameObject::GetPosition()
{
	return(XMFLOAT3(m_xmf4x4World._41, m_xmf4x4World._42, m_xmf4x4World._43));
}
//게임 객체의 로컬 z-축 벡터를 반환한다. 
XMFLOAT3 CGameObject::GetLook()
{
	return(Vector3::Normalize(XMFLOAT3(m_xmf4x4World._31, m_xmf4x4World._32,
		m_xmf4x4World._33)));
}
//게임 객체의 로컬 y-축 벡터를 반환한다. 
XMFLOAT3 CGameObject::GetUp()
{
	return(Vector3::Normalize(XMFLOAT3(m_xmf4x4World._21, m_xmf4x4World._22,
		m_xmf4x4World._23)));
}
//게임 객체의 로컬 x-축 벡터를 반환한다. 
XMFLOAT3 CGameObject::GetRight()
{
	return(Vector3::Normalize(XMFLOAT3(m_xmf4x4World._11, m_xmf4x4World._12,
		m_xmf4x4World._13)));
}
//게임 객체를 로컬 x-축 방향으로 이동한다. 
void CGameObject::MoveStrafe(float fDistance)
{
	XMFLOAT3 xmf3Position = GetPosition();
	XMFLOAT3 xmf3Right = GetRight();
	xmf3Position = Vector3::Add(xmf3Position, xmf3Right, fDistance);
	CGameObject::SetPosition(xmf3Position);
}
//게임 객체를 로컬 y-축 방향으로 이동한다. 
void CGameObject::MoveUp(float fDistance)
{
	XMFLOAT3 xmf3Position = GetPosition();
	XMFLOAT3 xmf3Up = GetUp();
	xmf3Position = Vector3::Add(xmf3Position, xmf3Up, fDistance);
	CGameObject::SetPosition(xmf3Position);
}
//게임 객체를 로컬 z-축 방향으로 이동한다. 
void CGameObject::MoveForward(float fDistance)
{
	XMFLOAT3 xmf3Position = GetPosition();
	XMFLOAT3 xmf3Look = GetLook();
	xmf3Position = Vector3::Add(xmf3Position, xmf3Look, fDistance);
	CGameObject::SetPosition(xmf3Position);
}
//게임 객체를 주어진 각도로 회전한다. 오일러각으로
void CGameObject::Rotate(float fPitch, float fYaw, float fRoll)
{
	XMMATRIX mtxRotate = XMMatrixRotationRollPitchYaw(XMConvertToRadians(fPitch),
		XMConvertToRadians(fYaw), XMConvertToRadians(fRoll));
	m_xmf4x4World = Matrix4x4::Multiply(mtxRotate, m_xmf4x4World);
}
//게임 객체를 주어진 벡터 방향에따라 회전 시켜주는 것.
void CGameObject::Rotate(XMFLOAT3* pxmf3Axis, float fAngle)
{
	XMMATRIX mtxRotate = XMMatrixRotationAxis(XMLoadFloat3(pxmf3Axis),
		XMConvertToRadians(fAngle));
	m_xmf4x4World = Matrix4x4::Multiply(mtxRotate, m_xmf4x4World);
}

void CGameObject::Move(XMFLOAT3& vDirection, float fSpeed)	//평행이동 (오브젝트의 방향 상관없이)
{
	SetPosition(m_xmf4x4World._41 + vDirection.x * fSpeed, m_xmf4x4World._42 + vDirection.y * fSpeed, m_xmf4x4World._43 + vDirection.z * fSpeed);
}


bool CGameObject::IsVisible(CCamera* pCamera)
{
	OnPrepareRender();
	bool bIsVisible = false;
	BoundingOrientedBox xmBoundingBox = m_pMesh->GetBoundingBox();
	//모델 좌표계의 바운딩 박스를 월드 좌표계로 변환한다. 
	xmBoundingBox.Transform(xmBoundingBox, XMLoadFloat4x4(&m_xmf4x4World));
	if (pCamera) bIsVisible = pCamera->IsInFrustum(xmBoundingBox);
	return(bIsVisible);
}
void CGameObject::GenerateRayForPicking(XMFLOAT3& xmf3PickPosition, XMFLOAT4X4&
	xmf4x4View, XMFLOAT3* pxmf3PickRayOrigin, XMFLOAT3* pxmf3PickRayDirection)
{
	XMFLOAT4X4 xmf4x4WorldView = Matrix4x4::Multiply(m_xmf4x4World, xmf4x4View);
	XMFLOAT4X4 xmf4x4Inverse = Matrix4x4::Inverse(xmf4x4WorldView);
	XMFLOAT3 xmf3CameraOrigin(0.0f, 0.0f, 0.0f);
	//카메라 좌표계의 원점을 모델 좌표계로 변환한다. 
	*pxmf3PickRayOrigin = Vector3::TransformCoord(xmf3CameraOrigin, xmf4x4Inverse);
	//카메라 좌표계의 점(마우스 좌표를 역변환하여 구한 점)을 모델 좌표계로 변환한다. 
	*pxmf3PickRayDirection= Vector3::TransformCoord(xmf3PickPosition, xmf4x4Inverse);
	//광선의 방향 벡터를 구한다. 
	*pxmf3PickRayDirection = Vector3::Normalize(Vector3::Subtract(*pxmf3PickRayDirection, *pxmf3PickRayOrigin));
}
int CGameObject::PickObjectByRayIntersection(XMFLOAT3& xmf3PickPosition, XMFLOAT4X4&
	xmf4x4View, float* pfHitDistance)
{
	int nIntersected = 0;
	if (m_pMesh)
	{
		XMFLOAT3 xmf3PickRayOrigin, xmf3PickRayDirection;
		//모델 좌표계의 광선을 생성한다. 
		GenerateRayForPicking(xmf3PickPosition, xmf4x4View, &xmf3PickRayOrigin, 
		&xmf3PickRayDirection);
		//모델 좌표계의 광선과 메쉬의 교차를 검사한다. 
		nIntersected = m_pMesh->CheckRayIntersection(xmf3PickRayOrigin, 
		xmf3PickRayDirection, pfHitDistance);
	}
	return(nIntersected);
}
CRotatingObject::CRotatingObject()
{
	m_xmf3RotationAxis = XMFLOAT3(0.0f, 1.0f, 0.0f);
	m_fRotationSpeed = 90.0f;
}
CRotatingObject::~CRotatingObject()
{
}

void CRotatingObject::Animate(float fTimeElapsed)
{
	CGameObject::Rotate(&m_xmf3RotationAxis, m_fRotationSpeed * fTimeElapsed);
	CGameObject::Animate(fTimeElapsed);
}

CExplosiveObject::CExplosiveObject(ID3D12Device* pd3dDevice, ID3D12GraphicsCommandList
	* pd3dCommandList)
{CExplosiveObject::PrepareExplosion();
	CCubeMeshDiffused* pBulletMesh = new CCubeMeshDiffused(pd3dDevice, pd3dCommandList, 1.0f, 1.0f, 3.0f);	//총알의 형태는 큐브당.
	for (int i = 0; i < 10; i++)
	{
		m_ppBullets[i] = new CBulletObject(m_fBulletEffectiveRange);
		m_ppBullets[i]->SetMesh(pBulletMesh);
		m_ppBullets[i]->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
		m_ppBullets[i]->SetRotationSpeed(0.0f);		//
		m_ppBullets[i]->SetMovingSpeed(10.0f);		//아 이거 움직이는 속도
		m_ppBullets[i]->SetActive(false);
	}
	CCubeMeshDiffused* pExlpoMesh = new CCubeMeshDiffused(pd3dDevice, pd3dCommandList, 0.5f, 0.5f, 0.5f);
	for (int i = 0; i < 240; i++)
	{
		m_pExplosiveParticle[i] = new CRotatingObject();
		m_pExplosiveParticle[i]->SetMesh(pExlpoMesh);
		m_pExplosiveParticle[i]->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
		m_pExplosiveParticle[i]->SetRotationSpeed(0.0f);		//
		m_pExplosiveParticle[i]->SetDefaultColor(XMFLOAT4(1.0f,0.0f,0.0f,0.0f));
		m_pExplosiveParticle[i]->SetActive(false);
	}
}
XMFLOAT3 CExplosiveObject::m_pxmf3SphereVectors[240];
CExplosiveObject::~CExplosiveObject()
{
	//
}
void CExplosiveObject::PrepareExplosion()
{
	for (int i = 0; i < 240; i++) XMStoreFloat3(&m_pxmf3SphereVectors[i], ::RandomUnitVectorOnSphere());
}
void CExplosiveObject::Animate(float fElapsedTime)
{

	if (m_bBlowingUp)
	{
		m_fElapsedTimes += fElapsedTime;
		if (m_fElapsedTimes <= m_fDuration)
		{
			XMFLOAT3 xmf3Position = GetPosition();
			for (int i = 0; i < 240; i++)
			{
				
				m_pxmf3Transforms[i].x = xmf3Position.x + m_pxmf3SphereVectors[i].x * m_fExplosionSpeed * m_fElapsedTimes;
				m_pxmf3Transforms[i].y = xmf3Position.y + m_pxmf3SphereVectors[i].y * m_fExplosionSpeed * m_fElapsedTimes;
				m_pxmf3Transforms[i].z = xmf3Position.z + m_pxmf3SphereVectors[i].z * m_fExplosionSpeed * m_fElapsedTimes;
				m_pExplosiveParticle[i]->SetPosition(m_pxmf3Transforms[i]);
				m_pExplosiveParticle[i]->Animate(fElapsedTime);
			}
		}
		else
		{
			m_bBlowingUp = false;
			m_bActive = false;
			m_fElapsedTimes = 0.0f;
			//SetColor(m_dwDefaultColor);
		}
	}
	else
	{
		XMFLOAT3 position = XMFLOAT3(m_xmf4x4World._41, m_xmf4x4World._42, m_xmf4x4World._43);	//영역 범위 지정.
		XMFLOAT3 extents = XMFLOAT3(70.0f, 70.0f, 70.0f);
		m_bbox.Center = position;
		m_bbox.Extents = extents;
		CRotatingObject::Animate(fElapsedTime);	//회전 => 평행이동 자전과 같은 효과(평행이동 위치에서 제자리 회전을 구현한다고 볼 수있다.)


		if (!m_moveActive && m_bActive)	// 이 친구는 플레이어가 해당 오브젝트 범위에 들어왔을때 false값을 갖고있기에
		{
			m_fElapsedTimesB += fElapsedTime;
			if (m_fElapsedTimesB > m_fireDelay)	//일정 이상 초가 지나면 0.0f로 다시 초기화.
			{
				CBulletObject* pBulletObject = NULL;
				for (int i = 0; i < 10; i++)
				{
					if (!m_ppBullets[i]->m_bActive)
					{
						pBulletObject = m_ppBullets[i];
						break;
					}
				}

				if (pBulletObject)
				{
					XMFLOAT3 xmf3Position = GetPosition();
					XMFLOAT3 xmf3Direction;
					XMStoreFloat3(&xmf3Direction, XMVector3Normalize(XMVectorSubtract(XMLoadFloat3(&m_xmTargetPosition), XMLoadFloat3(&xmf3Position))));
					XMFLOAT3 xmf3FirePosition = Vector3::Add(xmf3Position, Vector3::ScalarProduct(xmf3Direction, 4.0f, false));

					pBulletObject->m_xmf4x4World = m_xmf4x4World;
					XMFLOAT3 target = Vector3::Subtract(GetPosition(), m_xmTargetPosition);
					XMFLOAT3 xmRotation = Vector3::CrossProduct(GetLook(), m_xmf3MovingDirection);
					float rotationAxisLength = XMVectorGetX(XMVector3Length(XMLoadFloat3(&xmRotation)));
					if (rotationAxisLength < 0.00001f);
					else
					{
						float angle = XMVectorGetX(XMVector3Dot(XMLoadFloat3(&GetLook()), XMLoadFloat3(&target)));
						float rotationAngle = atan2(rotationAxisLength, angle);
						Rotate(&xmRotation, rotationAngle);
					}
					pBulletObject->SetFirePosition(xmf3FirePosition);
					pBulletObject->SetMovingDirection(xmf3Direction);
					pBulletObject->SetColor(XMFLOAT4(0.5f, 0.5f, 0.1f, 0.0f));
					pBulletObject->SetActive(true);
				}
				m_fElapsedTimesB = 0.0f;
			}

		}
	}
		for (int i = 0; i < 10; i++)
		{
			if (m_ppBullets[i]->m_bActive)
			{
				m_ppBullets[i]->m_moveActive = m_moveActive;
				m_ppBullets[i]->m_xmTargetPosition = m_xmTargetPosition;
				m_ppBullets[i]->playerorAnime = false;
				m_ppBullets[i]->Animate(fElapsedTime);

			}
		}
}

void CExplosiveObject::Render(ID3D12GraphicsCommandList* pd3dCommandList, CCamera* pCamera)
{
	if (m_bActive)
	{
		if (m_bBlowingUp)
		{
			for (int i = 0; i < 240; i++)
			{
				m_pExplosiveParticle[i]->Render(pd3dCommandList, pCamera);
			}
		}
		else
		{
			CGameObject::Render(pd3dCommandList, pCamera);
		}
	}
	for (int i = 0; i < 10; i++) if (m_ppBullets[i]->m_bActive) m_ppBullets[i]->Render(pd3dCommandList, pCamera);
}

CBulletObject::CBulletObject(float fEffectiveRange)
{
	m_fBulletEffectiveRange = fEffectiveRange;
}

CBulletObject::~CBulletObject()
{

}

void CBulletObject::SetFirePosition(XMFLOAT3 xmf3FirePosition)
{
	m_xmf3FirePosition = xmf3FirePosition;
	SetPosition(xmf3FirePosition);
}

void CBulletObject::Reset()
{
	m_pLockedObject = NULL;	// 조준 되어있는 오브젝트를 NULL로 바꿔준다.
	m_fElapsedTimeAfterFire = 0;	//시간 초기화
	m_fMovingDistance = 0;	// 사정거리 초기화
	m_fRotationAngle = 0.0f;	// 발사 방향 초기화.
	playerorAnime = true;
	m_bActive = false;		//총알의 Active상태를 false로 바꿔준다.
}

void CBulletObject::Animate(float fElapsedTime)
{
	m_fElapsedTimeAfterFire += fElapsedTime;

	float fDistance = m_fMovingSpeed * fElapsedTime;

	if (!playerorAnime)	 //false 추적. 플레이어를 추적하는거.
	{
		XMFLOAT3 xmf3Position = GetPosition();	//총알의 좌표
		XMVECTOR xmvPosition = XMLoadFloat3(&xmf3Position);	//계산을 빨리하기위해 Load

		XMFLOAT3 xmf3LockedObjectPosition = m_xmTargetPosition;	//락온된 오브젝트의 좌표
		XMVECTOR xmvLockedObjectPosition = XMLoadFloat3(&xmf3LockedObjectPosition);//계산을 위해 여기도 Load
		XMVECTOR xmvToLockedObject = xmvLockedObjectPosition - xmvPosition;	//둘의 벡터를 가지고 방향벡터 계산.
		xmvToLockedObject = XMVector3Normalize(xmvToLockedObject);	//정규화처리를 하여 벡터의 방향성만 중시.

		XMVECTOR xmvMovingDirection = XMLoadFloat3(&m_xmf3MovingDirection);
		xmvMovingDirection = XMVector3Normalize(XMVectorLerp(xmvMovingDirection, xmvToLockedObject, 0.25f));	//선형보간계산 현재 나아가는 방향과 락온된 오브젝트를향한 방향벡터의 중간값을 찾는것. 부드럽게 움직이기 위해서.
		XMStoreFloat3(&m_xmf3MovingDirection, xmvMovingDirection);

		m_xmf4x4World._31 = m_xmf3MovingDirection.x, m_xmf4x4World._32 = m_xmf3MovingDirection.y, m_xmf4x4World._33 = m_xmf3MovingDirection.z;
	}

	else if ((m_fElapsedTimeAfterFire > m_fLockingDelayTime) && m_pLockedObject && playerorAnime)		//락된 오브젝트가 있다면 이거 판정은 
	{
		XMFLOAT3 xmf3Position = GetPosition();	//총알의 좌표
		XMVECTOR xmvPosition = XMLoadFloat3(&xmf3Position);	//계산을 빨리하기위해 Load

		XMFLOAT3 xmf3LockedObjectPosition = m_pLockedObject->GetPosition();	//락온된 오브젝트의 좌표
		XMVECTOR xmvLockedObjectPosition = XMLoadFloat3(&xmf3LockedObjectPosition);//계산을 위해 여기도 Load
		XMVECTOR xmvToLockedObject = xmvLockedObjectPosition - xmvPosition;	//둘의 벡터를 가지고 방향벡터 계산.
		xmvToLockedObject = XMVector3Normalize(xmvToLockedObject);	//정규화처리를 하여 벡터의 방향성만 중시.

		XMVECTOR xmvMovingDirection = XMLoadFloat3(&m_xmf3MovingDirection);
		xmvMovingDirection = XMVector3Normalize(XMVectorLerp(xmvMovingDirection, xmvToLockedObject, 0.25f));	//선형보간계산 현재 나아가는 방향과 락온된 오브젝트를향한 방향벡터의 중간값을 찾는것. 부드럽게 움직이기 위해서.
		XMStoreFloat3(&m_xmf3MovingDirection, xmvMovingDirection);
	}
#ifdef _WITH_VECTOR_OPERATION
	XMFLOAT3 xmf3Position = GetPosition();

	m_fRotationAngle += m_fRotationSpeed * fElapsedTime;
	if (m_fRotationAngle > 360.0f) m_fRotationAngle = m_fRotationAngle - 360.0f;

	XMFLOAT4X4 mtxRotate1 = Matrix4x4::RotationYawPitchRoll(0.0f, m_fRotationAngle, 0.0f);

	XMFLOAT3 xmf3RotationAxis = Vector3::CrossProduct(m_xmf3RotationAxis, m_xmf3MovingDirection, true);
	float fDotProduct = Vector3::DotProduct(m_xmf3RotationAxis, m_xmf3MovingDirection);
	float fRotationAngle = ::IsEqual(fDotProduct, 1.0f) ? 0.0f : (float)XMConvertToDegrees(acos(fDotProduct));
	XMFLOAT4X4 mtxRotate2 = Matrix4x4::RotationAxis(xmf3RotationAxis, fRotationAngle);

	m_xmf4x4World = Matrix4x4::Multiply(mtxRotate1, mtxRotate2);

	XMFLOAT3 xmf3Movement = Vector3::ScalarProduct(m_xmf3MovingDirection, fDistance, false);
	xmf3Position = Vector3::Add(xmf3Position, xmf3Movement);
	SetPosition(xmf3Position);
#else
	XMMATRIX xmRotate = XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.0f), XMConvertToRadians(m_fRotationSpeed * fElapsedTime), XMConvertToRadians(0.0f));
	XMStoreFloat4x4(&m_xmf4x4World, xmRotate * XMLoadFloat4x4(&m_xmf4x4World));
	XMFLOAT3 xmf3Position = GetPosition();
	XMStoreFloat3(&xmf3Position, XMLoadFloat3(&xmf3Position) + (XMLoadFloat3(&m_xmf3MovingDirection) * fDistance));
	m_xmf4x4World._41 = xmf3Position.x; m_xmf4x4World._42 = xmf3Position.y; m_xmf4x4World._43 = xmf3Position.z;
	m_fMovingDistance += fDistance;
#endif

	CGameObject::Animate(fElapsedTime);

	if ((m_fMovingDistance > m_fBulletEffectiveRange) || (m_fElapsedTimeAfterFire > m_fLockingTime)) Reset();

}

StartObject::StartObject()
{

}
StartObject::~StartObject()
{

}

