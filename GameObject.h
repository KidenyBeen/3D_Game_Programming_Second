#pragma once
#include "Mesh.h"
#include "Camera.h"
class CShader;
class CGameObject
{
public:
	CGameObject();
	virtual ~CGameObject();
	bool						m_bActive = true;		//오브젝트 active 상태 
	bool						m_moveActive = true;	//오브젝트가 독자적으로 움직일 수있을때. 큐브들 의미하는거고.
	bool						m_TargetActive = true;	//플레이어가 생존해 있다면 ture, 죽었다면 false

private:
	int m_nReferences = 0;
public:
	void AddRef() { m_nReferences++; }
	void Release() { if (--m_nReferences <= 0) delete this; }
protected:
	
	CMesh* m_pMesh = NULL;
	CShader* m_pShader = NULL;
	XMFLOAT4 m_xmcColor;		//버텍스 쉐이더에 단계에 연결되어있는 색상 값. COLOR 시멘틴 값을 갖은 정점에 정보에 더해진다.
public:

	XMFLOAT4X4 m_xmf4x4World;
	XMFLOAT3					m_xmf3MovingDirection = XMFLOAT3(0.0f, 0.0f, 1.0f);	//움직이는 평행이동 방향을 지정
	float							m_fMovingSpeed = 0.0f;
	float							m_fMovingRange = 0.0f;
	BoundingOrientedBox m_xmBoundingBox;	//
	XMFLOAT3					m_xmTargetDirection = XMFLOAT3(0.0f, 0.0f, 0.0f);//적이 player를 향하는 방향. ==> 평행이동으로만 구현할 예정.
	XMFLOAT3					m_xmTargetPosition = XMFLOAT3(0.0f, 0.0f, 0.0f);			//플레이어의 위치 값을 받아오기 위해서
	XMFLOAT4 m_xmf4DefaultColor = RANDOM_COLOR;
public:
	void ReleaseUploadBuffers();
	virtual void SetMesh(CMesh* pMesh);
	virtual void SetShader(CShader* pShader);
	virtual void SetColor(XMFLOAT4 xmf4Color);
	virtual void SetDefaultColor(XMFLOAT4 xmf4Color);
	XMFLOAT4	GetColor();
	virtual void Animate(float fTimeElapsed);
	void UpdateBoundingBox();
	virtual void OnPrepareRender();
	virtual void Render(ID3D12GraphicsCommandList* pd3dCommandList, CCamera* pCamera);
	virtual void CreateShaderVariables(ID3D12Device* pd3dDevice, ID3D12GraphicsCommandList
		* pd3dCommandList);
	

	//상수 버퍼의 내용을 갱신한다. 
	virtual void UpdateShaderVariables(ID3D12GraphicsCommandList *pd3dCommandList);
	virtual void ReleaseShaderVariables();

	//게임 객체가 카메라에 보인는 가를 검사한다. 
	bool IsVisible(CCamera *pCamera=NULL);

	//모델 좌표계의 픽킹 광선을 생성한다. 
	void GenerateRayForPicking(XMFLOAT3& xmf3PickPosition, XMFLOAT4X4& xmf4x4View, 
	XMFLOAT3* pxmf3PickRayOrigin, XMFLOAT3* pxmf3PickRayDirection);
	//카메라 좌표계의 한 점에 대한 모델 좌표계의 픽킹 광선을 생성하고 객체와의 교차를 검사한다. 
	int PickObjectByRayIntersection(XMFLOAT3& xmf3PickPosition, XMFLOAT4X4& xmf4x4View, 
	float* pfHitDistance);

public:
	void Rotate(XMFLOAT3* pxmf3Axis, float fAngle);	 //축을 주고 일정 각도로 회전
	//게임 객체의 월드 변환 행렬에서 위치 벡터와 방향(x-축, y-축, z-축) 벡터를 반환한다. 
	XMFLOAT3 GetPosition();	
	XMFLOAT3 GetLook();
	XMFLOAT3 GetUp();
	XMFLOAT3 GetRight();
	//게임 객체의 위치를 설정한다. 
	void SetPosition(float x, float y, float z);
	void SetPosition(XMFLOAT3 xmf3Position);
	void SetActive(bool bActive) { m_bActive = bActive; }
	//게임 객체를 로컬 x-축, y-축, z-축 방향으로 이동한다.
	void MoveStrafe(float fDistance = 1.0f);
	void MoveUp(float fDistance = 1.0f);
	void MoveForward(float fDistance = 1.0f);
	//게임 객체를 회전(x-축, y-축, z-축)한다. 
	void Rotate(float fPitch = 10.0f, float fYaw = 10.0f, float fRoll = 10.0f);	//특정 각도 축
	//오일러 각으로 회전하는 건데 우린 회전 함수인 쿼터니언 사용해서 해결.
	//평행이동.
	void Move(XMFLOAT3& vDirection, float fSpeed);
	//게임 오브젝트의 움직임 방향, 속도, 범위를 지정한다.
	void SetMovingDirection(XMFLOAT3& xmf3MovingDirection) { m_xmf3MovingDirection = Vector3::Normalize(xmf3MovingDirection); }
	void SetMovingSpeed(float fSpeed) { m_fMovingSpeed = fSpeed; }
	void SetMovingRange(float fRange) { m_fMovingRange = fRange; }

};

class CRotatingObject : public CGameObject
{
public:
	CRotatingObject();
	virtual ~CRotatingObject();
public:
	XMFLOAT3 m_xmf3RotationAxis;
	float m_fRotationSpeed;
public:
	void SetRotationSpeed(float fRotationSpeed) { m_fRotationSpeed = fRotationSpeed; }
	void SetRotationAxis(XMFLOAT3 xmf3RotationAxis) {
		m_xmf3RotationAxis =
			xmf3RotationAxis;
	}
	virtual void Animate(float fTimeElapsed);
};

class CBulletObject : public CRotatingObject
{
public:
	CBulletObject(float fEffectiveRange);
	virtual ~CBulletObject();

public:
	virtual void Animate(float fElapsedTime);

	float						m_fBulletEffectiveRange = 50.0f;			//움직일 수 있는 거리 ==> 여기 값은 안쓰이는데?
	float						m_fMovingDistance = 0.0f;					//여기다가 현재 움직인 거리를 fDistans를 프레임단위로 늘려서 집어넣어서 늘려줄꺼임.
	float						m_fRotationAngle = 0.0f;
	XMFLOAT3					m_xmf3FirePosition = XMFLOAT3(0.0f, 0.0f, 1.0f);

	float						m_fElapsedTimeAfterFire = 0.0f;
	float						m_fLockingDelayTime = 0.3f;
	float						m_fLockingTime = 10.0f;

	bool						playerorAnime = true;
	CGameObject* m_pLockedObject = NULL;

	void SetFirePosition(XMFLOAT3 xmf3FirePosition);
	void Reset();
};

class CExplosiveObject : public CRotatingObject
{
public:
	CExplosiveObject(ID3D12Device* pd3dDevice, ID3D12GraphicsCommandList
		* pd3dCommandList);
	virtual ~CExplosiveObject();

	float						m_fBulletEffectiveRange = 150.0f;	//==> 여기 값이 반영 된다.
	CBulletObject* m_ppBullets[10];

	BoundingBox			m_bbox = BoundingBox(center, extents);
	bool						m_bBlowingUp = false;

	XMFLOAT3					m_pxmf3Transforms[240];		//폭발을 구현할 친구들을 갖고있어.
	static XMFLOAT3			m_pxmf3SphereVectors[240];
	CRotatingObject*			m_pExplosiveParticle[240];

	float						m_fElapsedTimesB = 0.0f;											//발사 관련해서 작동하는 시간 타이머.
	float						m_fireDelay = 4.0f;													//4초 간격으로 발사.

	float						m_fElapsedTimes = 0.0f;					//시작 시간을 만들어서 비교해서
	float						m_fDuration = 2.0f;						//2 초동안 효과가 나오겠금.
	float						m_fExplosionSpeed = 10.0f;
	float						m_fExplosionRotation = 720.0f;



	virtual void Animate(float fElapsedTime);
	virtual void Render(ID3D12GraphicsCommandList* pd3dCommandList, CCamera* pCamera);

public:
								
	XMFLOAT3 center = XMFLOAT3(0.0f, 0.0f, 0.0f);
	XMFLOAT3 extents = XMFLOAT3(0.0f, 0.0f, 0.0f);

	static void PrepareExplosion();
};

class StartObject: public CRotatingObject
{
public:
	StartObject();
	virtual ~StartObject();
};