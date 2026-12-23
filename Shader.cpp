#include "Shader.h"
#include "stdafx.h"

CShader::CShader()
{

}
CShader::~CShader()
{
	if (m_ppd3dPipelineStates)
	{
		for (int i = 0; i < m_nPipelineStates; i++) if (m_ppd3dPipelineStates[i])
			m_ppd3dPipelineStates[i]->Release();
		delete[] m_ppd3dPipelineStates;
	}
}


// 래스터라이저 상태를 설정하기 위한 구조체를 반환한다.
D3D12_RASTERIZER_DESC CShader::CreateRasterizerState()
{
	D3D12_RASTERIZER_DESC d3dRasterizerDesc;
	::ZeroMemory(&d3dRasterizerDesc, sizeof(D3D12_RASTERIZER_DESC));
	d3dRasterizerDesc.FillMode = D3D12_FILL_MODE_SOLID;
	d3dRasterizerDesc.CullMode = D3D12_CULL_MODE_BACK;			//은면 안보이게 하는거
	//d3dRasterizerDesc.CullMode = D3D12_CULL_MODE_NONE;		//은면 보이게 하는거
	d3dRasterizerDesc.FrontCounterClockwise = FALSE;
	d3dRasterizerDesc.DepthBias = 0;
	d3dRasterizerDesc.DepthBiasClamp = 0.0f;
	d3dRasterizerDesc.SlopeScaledDepthBias = 0.0f;
	d3dRasterizerDesc.DepthClipEnable = TRUE;
	d3dRasterizerDesc.MultisampleEnable = FALSE;
	d3dRasterizerDesc.AntialiasedLineEnable = FALSE;
	d3dRasterizerDesc.ForcedSampleCount = 0;
	d3dRasterizerDesc.ConservativeRaster = D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF;
	return(d3dRasterizerDesc);
}

//깊이-스텐실 검사를 위한 상태를 설정하기 위한 구조체를 반환한다. 
D3D12_DEPTH_STENCIL_DESC CShader::CreateDepthStencilState()
{
	D3D12_DEPTH_STENCIL_DESC d3dDepthStencilDesc;
	::ZeroMemory(&d3dDepthStencilDesc, sizeof(D3D12_DEPTH_STENCIL_DESC));
	d3dDepthStencilDesc.DepthEnable = TRUE;		//이거 FALSE로 바꾸면 깊이 계산이 꺼져서 엄청 겹쳐지는 걸로 그려질꺼야.
	d3dDepthStencilDesc.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
	d3dDepthStencilDesc.DepthFunc = D3D12_COMPARISON_FUNC_LESS;
	d3dDepthStencilDesc.StencilEnable = FALSE;
	d3dDepthStencilDesc.StencilReadMask = 0x00;
	d3dDepthStencilDesc.StencilWriteMask = 0x00;
	d3dDepthStencilDesc.FrontFace.StencilFailOp = D3D12_STENCIL_OP_KEEP;
	d3dDepthStencilDesc.FrontFace.StencilDepthFailOp = D3D12_STENCIL_OP_KEEP;
	d3dDepthStencilDesc.FrontFace.StencilPassOp = D3D12_STENCIL_OP_KEEP;
	d3dDepthStencilDesc.FrontFace.StencilFunc = D3D12_COMPARISON_FUNC_NEVER;
	d3dDepthStencilDesc.BackFace.StencilFailOp = D3D12_STENCIL_OP_KEEP;
	d3dDepthStencilDesc.BackFace.StencilDepthFailOp = D3D12_STENCIL_OP_KEEP;
	d3dDepthStencilDesc.BackFace.StencilPassOp = D3D12_STENCIL_OP_KEEP;
	d3dDepthStencilDesc.BackFace.StencilFunc = D3D12_COMPARISON_FUNC_NEVER;
	return(d3dDepthStencilDesc);
}

//블렌딩 상태를 설정하기 위한 구조체를 반환한다. 
D3D12_BLEND_DESC CShader::CreateBlendState()
{
	D3D12_BLEND_DESC d3dBlendDesc;
	::ZeroMemory(&d3dBlendDesc, sizeof(D3D12_BLEND_DESC));
	d3dBlendDesc.AlphaToCoverageEnable = FALSE;
	d3dBlendDesc.IndependentBlendEnable = FALSE;
	d3dBlendDesc.RenderTarget[0].BlendEnable = FALSE;
	d3dBlendDesc.RenderTarget[0].LogicOpEnable = FALSE;
	d3dBlendDesc.RenderTarget[0].SrcBlend = D3D12_BLEND_ONE;
	d3dBlendDesc.RenderTarget[0].DestBlend = D3D12_BLEND_ZERO;
	d3dBlendDesc.RenderTarget[0].BlendOp = D3D12_BLEND_OP_ADD;
	d3dBlendDesc.RenderTarget[0].SrcBlendAlpha = D3D12_BLEND_ONE;
	d3dBlendDesc.RenderTarget[0].DestBlendAlpha = D3D12_BLEND_ZERO;
	d3dBlendDesc.RenderTarget[0].BlendOpAlpha = D3D12_BLEND_OP_ADD;
	d3dBlendDesc.RenderTarget[0].LogicOp = D3D12_LOGIC_OP_NOOP;
	d3dBlendDesc.RenderTarget[0].RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
	return(d3dBlendDesc);
}

//입력 조립기에게 정점 버퍼의 구조를 알려주기 위한 구조체를 반환한다. 
D3D12_INPUT_LAYOUT_DESC CShader::CreateInputLayout()
{
	D3D12_INPUT_LAYOUT_DESC d3dInputLayoutDesc;
	d3dInputLayoutDesc.pInputElementDescs = NULL;
	d3dInputLayoutDesc.NumElements = 0;
	return(d3dInputLayoutDesc);
}

//정점 셰이더 바이트 코드를 생성(컴파일)한다. 
D3D12_SHADER_BYTECODE CShader::CreateVertexShader(ID3DBlob **ppd3dShaderBlob)
{
	D3D12_SHADER_BYTECODE d3dShaderByteCode;
	d3dShaderByteCode.BytecodeLength = 0;
	d3dShaderByteCode.pShaderBytecode = NULL;
	return(d3dShaderByteCode);
}
//픽셀 셰이더 바이트 코드를 생성(컴파일)한다. 
// 
D3D12_SHADER_BYTECODE CShader::CreatePixelShader(ID3DBlob **ppd3dShaderBlob)
{
	D3D12_SHADER_BYTECODE d3dShaderByteCode;
	d3dShaderByteCode.BytecodeLength = 0;
	d3dShaderByteCode.pShaderBytecode = NULL;
	return(d3dShaderByteCode);
}
//셰이더 소스 코드를 컴파일하여 바이트 코드 구조체를 반환한다. 
D3D12_SHADER_BYTECODE CShader::CompileShaderFromFile(WCHAR* pszFileName, LPCSTR
pszShaderName, LPCSTR pszShaderProfile, ID3DBlob** ppd3dShaderBlob)
{
	UINT nCompileFlags = 0;
#if defined(_DEBUG)
	nCompileFlags = D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif
	::D3DCompileFromFile(pszFileName, NULL, NULL, pszShaderName, pszShaderProfile,
		nCompileFlags, 0, ppd3dShaderBlob, NULL);
	D3D12_SHADER_BYTECODE d3dShaderByteCode;
	d3dShaderByteCode.BytecodeLength = (*ppd3dShaderBlob)->GetBufferSize();
	d3dShaderByteCode.pShaderBytecode = (*ppd3dShaderBlob)->GetBufferPointer();
	return(d3dShaderByteCode);
}

//그래픽스 파이프라인 상태 객체를 생성한다. 
void CShader::CreateShader(ID3D12Device* pd3dDevice, ID3D12RootSignature
	* pd3dGraphicsRootSignature)
{
	ID3DBlob* pd3dVertexShaderBlob = NULL, * pd3dPixelShaderBlob = NULL;	//
	D3D12_GRAPHICS_PIPELINE_STATE_DESC d3dPipelineStateDesc;
	::ZeroMemory(&d3dPipelineStateDesc, sizeof(D3D12_GRAPHICS_PIPELINE_STATE_DESC));
	d3dPipelineStateDesc.pRootSignature = pd3dGraphicsRootSignature;	//미리 사전에 Create해둔 루트 시그니쳐를 연결
	d3dPipelineStateDesc.VS = CreateVertexShader(&pd3dVertexShaderBlob);	//정점 쉐이더에 연결
	d3dPipelineStateDesc.PS = CreatePixelShader(&pd3dPixelShaderBlob); // 픽셀 쉐이더에 연결
	d3dPipelineStateDesc.RasterizerState = CreateRasterizerState();	//레스터라이져 설정
	d3dPipelineStateDesc.BlendState = CreateBlendState(); //블렌드 설정
	d3dPipelineStateDesc.DepthStencilState = CreateDepthStencilState(); // 깊이-스텐실 설정
	d3dPipelineStateDesc.InputLayout = CreateInputLayout(); 
	d3dPipelineStateDesc.SampleMask = UINT_MAX;
	d3dPipelineStateDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
	d3dPipelineStateDesc.NumRenderTargets = 1;
	d3dPipelineStateDesc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;
	d3dPipelineStateDesc.DSVFormat = DXGI_FORMAT_D24_UNORM_S8_UINT;
	d3dPipelineStateDesc.SampleDesc.Count = 1;
	d3dPipelineStateDesc.Flags = D3D12_PIPELINE_STATE_FLAG_NONE;
	pd3dDevice->CreateGraphicsPipelineState(&d3dPipelineStateDesc,
		__uuidof(ID3D12PipelineState), (void**)&m_ppd3dPipelineStates[0]);
	if (pd3dVertexShaderBlob) pd3dVertexShaderBlob->Release();	//연결했으니까 이제 Release해준다.
	if (pd3dPixelShaderBlob) pd3dPixelShaderBlob->Release();
	if (d3dPipelineStateDesc.InputLayout.pInputElementDescs) delete[]
		d3dPipelineStateDesc.InputLayout.pInputElementDescs;
}

void CShader::CreateShaderVariables(ID3D12Device* pd3dDevice, ID3D12GraphicsCommandList
	* pd3dCommandList)
{

}
void CShader::UpdateShaderVariables(ID3D12GraphicsCommandList* pd3dCommandList)
{
}
void CShader::UpdateShaderVariable(ID3D12GraphicsCommandList* pd3dCommandList, XMFLOAT4X4
	* pxmf4x4World)
{
	XMFLOAT4X4 xmf4x4World;
	XMStoreFloat4x4(&xmf4x4World, XMMatrixTranspose(XMLoadFloat4x4(pxmf4x4World)));
	pd3dCommandList->SetGraphicsRoot32BitConstants(0, 16, &xmf4x4World, 0);	//32비트 상수 버퍼를 레지스터 b0에 매핑시키고 쉐이더와 연결해준다.

}
void CShader::ReleaseShaderVariables()
{
}
void CShader::OnPrepareRender(ID3D12GraphicsCommandList* pd3dCommandList)
{
	//파이프라인에 그래픽스 상태 객체를 설정한다. 
	pd3dCommandList->SetPipelineState(m_ppd3dPipelineStates[0]);
}
void CShader::Render(ID3D12GraphicsCommandList* pd3dCommandList, CCamera* pCamera)
{
	OnPrepareRender(pd3dCommandList);
}

CPlayerShader::CPlayerShader()
{
}
CPlayerShader::~CPlayerShader()
{
}

D3D12_INPUT_LAYOUT_DESC CPlayerShader::CreateInputLayout()	//정점 버퍼에 구조는 위치, 색상 값만 갖는다.
{
	UINT nInputElementDescs = 2;
	D3D12_INPUT_ELEMENT_DESC* pd3dInputElementDescs = new
		D3D12_INPUT_ELEMENT_DESC[nInputElementDescs];
	pd3dInputElementDescs[0] = { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	pd3dInputElementDescs[1] = { "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	D3D12_INPUT_LAYOUT_DESC d3dInputLayoutDesc;
	d3dInputLayoutDesc.pInputElementDescs = pd3dInputElementDescs;
	d3dInputLayoutDesc.NumElements = nInputElementDescs;
	return(d3dInputLayoutDesc);
}

D3D12_SHADER_BYTECODE CPlayerShader::CreateVertexShader(ID3DBlob** ppd3dShaderBlob)
{
	return(CShader::CompileShaderFromFile(L"Shaders.hlsl", "VSDiffused", "vs_5_1",
		ppd3dShaderBlob));
}
D3D12_SHADER_BYTECODE CPlayerShader::CreatePixelShader(ID3DBlob** ppd3dShaderBlob)
{
	return(CShader::CompileShaderFromFile(L"Shaders.hlsl", "PSDiffused", "ps_5_1",
		ppd3dShaderBlob));
}

void CPlayerShader::CreateShader(ID3D12Device* pd3dDevice, ID3D12RootSignature
	* pd3dGraphicsRootSignature)
{
	m_nPipelineStates = 1;
	m_ppd3dPipelineStates = new ID3D12PipelineState * [m_nPipelineStates];
	CShader::CreateShader(pd3dDevice, pd3dGraphicsRootSignature);
}

CObjectsShader::CObjectsShader()
{
}
CObjectsShader::~CObjectsShader()
{
}

void CObjectsShader::OnProcessingKeyboardMessage(HWND hWnd, UINT nMessageID, WPARAM wParam, LPARAM lParam)
{

	switch (nMessageID)
	{
	case WM_KEYDOWN:
		switch (wParam)
		{
		case '1':
		case '2':
		case '3':
		case '4':
		case '5':
		case '6':
		case '7':
		case '8':
		case '9':
		{
			CExplosiveObject* pExplosiveObject = (CExplosiveObject*)m_ppObjects[int(wParam - '1')];
			pExplosiveObject->m_bBlowingUp = true;
			break;
		}
		case 'Z':
			for (int i = 0; i < m_nObjects; i++)
			{
				CExplosiveObject* pExplosiveObject = (CExplosiveObject*)m_ppObjects[i];
				pExplosiveObject->m_bBlowingUp = true;
			}
			break;

		default:
			break;
		}
		break;
	default:
		break;
	}
}

D3D12_INPUT_LAYOUT_DESC CObjectsShader::CreateInputLayout()	//입력 조립기에 연결될 inputLayout 만들어주는 부분이지.
{
	UINT nInputElementDescs = 2;
	D3D12_INPUT_ELEMENT_DESC* pd3dInputElementDescs = new
		D3D12_INPUT_ELEMENT_DESC[nInputElementDescs];
	pd3dInputElementDescs[0] = { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	pd3dInputElementDescs[1] = { "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	D3D12_INPUT_LAYOUT_DESC d3dInputLayoutDesc;
	d3dInputLayoutDesc.pInputElementDescs = pd3dInputElementDescs;
	d3dInputLayoutDesc.NumElements = nInputElementDescs;
	return(d3dInputLayoutDesc);
}

D3D12_SHADER_BYTECODE CObjectsShader::CreateVertexShader(ID3DBlob** ppd3dShaderBlob)
{
	return(CShader::CompileShaderFromFile(L"Shaders.hlsl", "VSDiffused", "vs_5_1",
		ppd3dShaderBlob));
}
D3D12_SHADER_BYTECODE CObjectsShader::CreatePixelShader(ID3DBlob** ppd3dShaderBlob)
{
	return(CShader::CompileShaderFromFile(L"Shaders.hlsl", "PSDiffused", "ps_5_1",
		ppd3dShaderBlob));
}

void CObjectsShader::CreateShader(ID3D12Device* pd3dDevice, ID3D12RootSignature* pd3dGraphicsRootSignature)
{
	m_nPipelineStates = 1;
	m_ppd3dPipelineStates = new ID3D12PipelineState * [m_nPipelineStates];
	CShader::CreateShader(pd3dDevice, pd3dGraphicsRootSignature);
}

void CObjectsShader::BuildObjects(ID3D12Device* pd3dDevice, ID3D12GraphicsCommandList
	* pd3dCommandList)
{
	
	//모델을 읽어오는거.
	CMesh* StartMesh = new CMesh(pd3dDevice, pd3dCommandList, "Models/StartMesh.bin", false);

	StartObject* startObject = new StartObject();
	startObject->SetMesh(StartMesh);
	startObject->SetPosition(0.0f, 0.0f, 0.0f);
	startObject->SetDefaultColor(XMFLOAT4(0.0f, 0.0f, 0.5f, 1.0f));
	startObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	startObject->SetRotationSpeed(30.0f);

	m_pStartObejct = startObject;

	//가로x세로x높이가 12x12x12인 정육면체 메쉬를 생성한다. 
	CCubeMeshDiffused *pCubeMesh = new CCubeMeshDiffused(pd3dDevice, pd3dCommandList, 
	4.0f, 4.0f, 4.0f);
	
	int i = 0;
	m_nObjects = 10;
	m_ppObjects = new CGameObject * [m_nObjects];
	CExplosiveObject* pExplosiveObject = NULL;
	
	pExplosiveObject = new CExplosiveObject(pd3dDevice, pd3dCommandList);

	pExplosiveObject->SetMesh((CMesh*)pCubeMesh);
	pExplosiveObject->SetDefaultColor(XMFLOAT4(0.0f, 0.5f, 0.0f, 0.0f));
	pExplosiveObject->SetPosition(30.0f,30.0f,30.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(10.0f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetMovingSpeed(5.0f);
	m_ppObjects[i++] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject(pd3dDevice, pd3dCommandList);

	pExplosiveObject->SetMesh((CMesh*)pCubeMesh);
	pExplosiveObject->SetDefaultColor(XMFLOAT4(0.0f, 0.5f, 0.0f, 0.0f));
	pExplosiveObject->SetPosition(30.0f, -30.0f, 30.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(10.0f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetMovingSpeed(5.0f);
	m_ppObjects[i++] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject(pd3dDevice, pd3dCommandList);
	pExplosiveObject->SetMesh((CMesh*)pCubeMesh);
	pExplosiveObject->SetDefaultColor(XMFLOAT4(0.0f, 0.5f, 0.0f, 0.0f));
	pExplosiveObject->SetPosition(30.0f, 30.0f, -30.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(10.0f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetMovingSpeed(5.0f);
	m_ppObjects[i++] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject(pd3dDevice, pd3dCommandList);
	pExplosiveObject->SetMesh((CMesh*)pCubeMesh);
	pExplosiveObject->SetDefaultColor(XMFLOAT4(0.0f, 0.5f, 0.0f, 0.0f));
	pExplosiveObject->SetPosition(-30.0f, 30.0f, 30.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(10.0f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetMovingSpeed(5.0f);
	m_ppObjects[i++] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject(pd3dDevice, pd3dCommandList);
	pExplosiveObject->SetMesh((CMesh*)pCubeMesh);
	pExplosiveObject->SetDefaultColor(XMFLOAT4(0.0f, 0.5f, 0.0f, 0.0f));
	pExplosiveObject->SetPosition(-30.0f, -30.0f, 30.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(10.0f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetMovingSpeed(5.0f);
	m_ppObjects[i++] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject(pd3dDevice, pd3dCommandList);
	pExplosiveObject->SetMesh((CMesh*)pCubeMesh);
	pExplosiveObject->SetDefaultColor(XMFLOAT4(0.0f, 0.5f, 0.0f, 0.0f));
	pExplosiveObject->SetPosition(30.0f, -30.0f, -30.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(10.0f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetMovingSpeed(5.0f);
	m_ppObjects[i++] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject(pd3dDevice, pd3dCommandList);
	pExplosiveObject->SetMesh((CMesh*)pCubeMesh);
	pExplosiveObject->SetDefaultColor(XMFLOAT4(0.0f, 0.5f, 0.0f, 0.0f));
	pExplosiveObject->SetPosition(-30.0f, 30.0f, -30.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(10.0f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetMovingSpeed(5.0f);
	m_ppObjects[i++] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject(pd3dDevice, pd3dCommandList);
	pExplosiveObject->SetMesh((CMesh*)pCubeMesh);
	pExplosiveObject->SetDefaultColor(XMFLOAT4(0.0f, 0.5f, 0.0f, 0.0f));
	pExplosiveObject->SetPosition(-30.0f, -30.0f, -30.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(10.0f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetMovingSpeed(5.0f);
	m_ppObjects[i++] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject(pd3dDevice, pd3dCommandList);
	pExplosiveObject->SetMesh((CMesh*)pCubeMesh);
	pExplosiveObject->SetDefaultColor(XMFLOAT4(0.0f, 0.5f, 0.0f, 0.0f));
	pExplosiveObject->SetPosition(50.0f, 50.0f, 30.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(10.0f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetMovingSpeed(5.0f);
	m_ppObjects[i++] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject(pd3dDevice, pd3dCommandList);
	pExplosiveObject->SetMesh((CMesh*)pCubeMesh);
	pExplosiveObject->SetDefaultColor(XMFLOAT4(0.0f, 0.5f, 0.0f, 0.0f));
	pExplosiveObject->SetPosition(30.0f, 50.0f, 50.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(10.0f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetMovingSpeed(5.0f);
	m_ppObjects[i++] = pExplosiveObject;
		
	CreateShaderVariables(pd3dDevice, pd3dCommandList);	//오브젝트를 빌드할때 한 번 선언해줘야 쉐이더가 제대로 Set된다.
}

void CObjectsShader::ReleaseObjects()
{
	if (m_ppObjects)
	{
		for (int j = 0; j < m_nObjects; j++)
		{
			if (m_ppObjects[j]) delete m_ppObjects[j];
		}
		delete[] m_ppObjects;
	}
}

void CObjectsShader::AnimateObjects(float fTimeElapsed, CPlayer* pPlayer)
{
	if (m_pStartObejct->m_bActive)
		m_pStartObejct->Animate(fTimeElapsed);
	else
	{
		for (int j = 0; j < m_nObjects; j++)
		{
			m_ppObjects[j]->m_xmTargetPosition = pPlayer->GetPosition();
			m_ppObjects[j]->Animate(fTimeElapsed);
		}
	}
}

void CObjectsShader::ReleaseUploadBuffers()
{
	if (m_ppObjects)
	{
		for (int j = 0; j < m_nObjects; j++) m_ppObjects[j]->ReleaseUploadBuffers();
	}
}

void CObjectsShader::Render(ID3D12GraphicsCommandList* pd3dCommandList, CCamera* pCamera)
{
	CShader::Render(pd3dCommandList, pCamera);
	if (m_pStartObejct->m_bActive)
		m_pStartObejct->Render(pd3dCommandList, pCamera);
	else
	{
		for (int j = 0; j < m_nObjects; j++)
		{
			if (m_ppObjects[j])
			{
				m_ppObjects[j]->Render(pd3dCommandList, pCamera);
			}
		}
	}
	

}

CGameObject* CObjectsShader::PickObjectByRayIntersection(XMFLOAT3& xmf3PickPosition,
	XMFLOAT4X4& xmf4x4View, float* pfNearHitDistance)
{
	int nIntersected = 0;
	*pfNearHitDistance = FLT_MAX;
	float fHitDistance = FLT_MAX;
	CGameObject* pSelectedObject = NULL;
	for (int j = 0; j < m_nObjects; j++)
	{
		nIntersected = m_ppObjects[j]->PickObjectByRayIntersection(xmf3PickPosition,
			xmf4x4View, &fHitDistance);
		if ((nIntersected > 0) && (fHitDistance < *pfNearHitDistance))
		{
			*pfNearHitDistance = fHitDistance;
			pSelectedObject = m_ppObjects[j];
		}
	}
	return(pSelectedObject);
}

void CObjectsShader::CheckObjectByBulletCollisions(CPlayer* pPlayer)		//총알이랑 오브젝트 충돌검사.
{
	CBulletObject** ppBullets = ((CAirplanePlayer*)pPlayer)->m_ppBullets;
	for (int i = 0; i < m_nObjects; i++)
	{
		for (int j = 0; j < 50; j++)
		{
			if (ppBullets[j]->m_bActive && m_ppObjects[i]->m_bActive && !m_pStartObejct->m_bActive && m_ppObjects[i]->m_xmBoundingBox.Intersects(ppBullets[j]->m_xmBoundingBox)) //총알 오브젝트 active 상태 이고 충돌시 true 아 총알 오브젝트는 실제로 사라지거나 그런거 x, Reset이 선언되면 충돌판정이 없어지기도 하고 모든
			{																																//값이 모두 초기화된다.
				CExplosiveObject* pExplosiveObject = (CExplosiveObject*)m_ppObjects[i];
				pExplosiveObject->m_bBlowingUp = true;  //오브젝트의 폭발 효과를 구현.

				ppBullets[j]->Reset(); //충돌한 총알은 제거한다.
			}
		}
	}
}
void CObjectsShader::CheckStartByBulletCollisions(CPlayer* pPlayer)
{
	CBulletObject** ppBullets = ((CAirplanePlayer*)pPlayer)->m_ppBullets;
	for (int i = 0; i < 50; i++)
	{
		if (ppBullets[i]->m_bActive && m_pStartObejct->m_bActive && m_pStartObejct->m_xmBoundingBox.Intersects(ppBullets[i]->m_xmBoundingBox))
		{
			m_pStartObejct->m_bActive = FALSE;
			ppBullets[i]->Reset();
		}
	}
}
void CObjectsShader::CheckPlayerByEnemyCollisions(CPlayer* pPlayer)	//플레이어가 오브젝트의 범위 내에 들어가면 따라가게 하는 함수.
{
	for (int i = 0; i < 10; i++)
	{
		CExplosiveObject* pExplosiveObject = (CExplosiveObject*)m_ppObjects[i];
		ContainmentType containType = pExplosiveObject->m_bbox.Contains(pPlayer->m_xmBoundingBox);
		switch (containType)
		{
		case DirectX::DISJOINT:
			m_ppObjects[i]->SetColor(m_ppObjects[i]->m_xmf4DefaultColor);
			m_ppObjects[i]->m_moveActive = true;
			break;
		case DirectX::INTERSECTS:
			m_ppObjects[i]->SetColor(XMFLOAT4(0.5f,0.0f,0.0f,0.0f));
			m_ppObjects[i]->m_moveActive = false;

			XMFLOAT3 x = XMFLOAT3(m_ppObjects[i]->m_xmf4x4World._41, m_ppObjects[i]->m_xmf4x4World._42, m_ppObjects[i]->m_xmf4x4World._43);
			XMVECTOR v = XMVector3Normalize(XMVectorSubtract(XMLoadFloat3(&pPlayer->GetPosition()), XMLoadFloat3(&x)));
			XMStoreFloat3(&m_ppObjects[i]->m_xmTargetDirection, v);

			break;
		case DirectX::CONTAINS:
			m_ppObjects[i]->SetColor(XMFLOAT4(0.5f, 0.0f, 0.0f, 0.0f));
			m_ppObjects[i]->m_moveActive = false;
			XMFLOAT3 x1 = XMFLOAT3(m_ppObjects[i]->m_xmf4x4World._41, m_ppObjects[i]->m_xmf4x4World._42, m_ppObjects[i]->m_xmf4x4World._43);
			XMVECTOR v1 = XMVector3Normalize(XMVectorSubtract(XMLoadFloat3(&pPlayer->GetPosition()), XMLoadFloat3(&x1)));
			XMStoreFloat3(&m_ppObjects[i]->m_xmTargetDirection, v1);

			break;
		default:
			break;
		}
	}
}
void CObjectsShader::CheckPlayerByEnemyBulletCollisions(CPlayer* pPlayer)
{
	CBulletObject** ppBullets;
	for (int i = 0; i < 10; i++)
	{
		ppBullets = ((CExplosiveObject*)m_ppObjects[i])->m_ppBullets;
		for (int j = 0; j < 10; j++)
		{
			if (!pPlayer->ShieldActive && ppBullets[j]->m_bActive && pPlayer->m_bActive && pPlayer->m_xmBoundingBox.Intersects(ppBullets[j]->m_xmBoundingBox))
			{
				if (!pPlayer->m_playerHurtDelay)
				{
					pPlayer->m_playerHurtDelay = true;
				}
				
				ppBullets[j]->Reset();
			}
			else if (pPlayer->ShieldActive && ppBullets[j]->m_bActive && pPlayer->m_bActive && pPlayer->m_xmBoundingBox.Intersects(ppBullets[j]->m_xmBoundingBox))
			{
				pPlayer->SetColor(XMFLOAT4(0.0f,0.0f,1.0f,0.0f));
				ppBullets[j]->Reset();
			}
		}
	}
}
void CObjectsShader::CheckShiledByBulletCollisions(CPlayer* pPlayer)
{
	CBulletObject** ppBullets;
	for (int i = 0; i < 10; i++)
	{
		ppBullets = ((CExplosiveObject*)m_ppObjects[i])->m_ppBullets;
		for (int j = 0; j < 10; j++)
		{
			if (pPlayer->ShieldActive && ppBullets[j]->m_bActive && pPlayer->m_bActive && ((CAirplanePlayer*)pPlayer)->ShiledObject->m_xmBoundingBox.Intersects(ppBullets[j]->m_xmBoundingBox))
			{
				pPlayer->SetColor(XMFLOAT4(0.0f, 0.0f, 1.0f, 0.0f));
				ppBullets[j]->Reset();
			}
		}
	}
}