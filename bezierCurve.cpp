//=============================================================================
//
// ミサイル処理 [bezier.cpp]
// Author : 
//
//=============================================================================
#include "BezierCurve.h"
#include "Player.h"
#include "Enemy.h"
#include <iostream>

//*****************************************************************************
// グローバル変数
//*****************************************************************************
std::vector<XMFLOAT3> bezierPoints;
ID3D11Buffer* bezierVertexBuffer = nullptr;

//////////////////////////////
// **ベジェ曲線計算**
//////////////////////////////
void ComputeBezierCurve() {
    bezierPoints.clear();

    //int Pos = 0;
    XMFLOAT3 Playerpos;
    XMFLOAT3 Enemypos;
    //GetPlayer() ->Pos;
    Playerpos = GetPlayer()->pos;
    Enemypos = GetEnemy()->pos;

    // **プレイヤーとエネミーの座標取得**
    BezierCurveData curve{};
    curve.P0 = Playerpos;
    curve.P1 = XMFLOAT3(curve.P0.x, curve.P0.y + 10, curve.P0.z);
    curve.P3 = Enemypos;
    curve.P2 = XMFLOAT3((curve.P0.x + curve.P3.x) / 2, ((curve.P0.y + curve.P3.y) / 2) + 20, (curve.P0.z + curve.P3.z) / 2);

    int numSegments = 50;
    for (int i = 0; i <= numSegments; ++i) {
        float t = i / static_cast<float>(numSegments);
        float u = 1 - t;

        XMFLOAT3 point = {
            u * u * u * curve.P0.x + 3 * u * u * t * curve.P1.x + 3 * u * t * t * curve.P2.x + t * t * t * curve.P3.x,
            u * u * u * curve.P0.y + 3 * u * u * t * curve.P1.y + 3 * u * t * t * curve.P2.y + t * t * t * curve.P3.y,
            u * u * u * curve.P0.z + 3 * u * u * t * curve.P1.z + 3 * u * t * t * curve.P2.z + t * t * t * curve.P3.z
        };

        bezierPoints.push_back(point);
    }
}

//////////////////////////////
// **頂点バッファ作成**
//////////////////////////////
void CreateBezierVertexBuffer(ID3D11Device* device) {
    SAFE_RELEASE(bezierVertexBuffer);

    D3D11_BUFFER_DESC bufferDesc = {};
    bufferDesc.Usage = D3D11_USAGE_DEFAULT;
    bufferDesc.ByteWidth = static_cast<UINT>(sizeof(XMFLOAT3) * bezierPoints.size());
    bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = bezierPoints.data();

    HRESULT hr = device->CreateBuffer(&bufferDesc, &initData, &bezierVertexBuffer);
    if (FAILED(hr)) {
        std::cerr << "Failed to create Bezier vertex buffer! HRESULT: " << hr << std::endl;
    }
}

//////////////////////////////
// **ベジェ曲線初期化**
//////////////////////////////
void InitBezierCurve(ID3D11Device* device) {
    ComputeBezierCurve();
    CreateBezierVertexBuffer(device);
}

//////////////////////////////
// **ベジェ曲線更新**
//////////////////////////////
void UpdateBezierCurve(ID3D11Device* device) {
    ComputeBezierCurve();
    CreateBezierVertexBuffer(device);
}

//////////////////////////////
// **ベジェ曲線描画**
//////////////////////////////
void DrawBezierCurve(ID3D11DeviceContext* context) {
    if (!bezierVertexBuffer) {
        std::cerr << "Vertex buffer is null, skipping rendering." << std::endl;
        return;
    }

    UINT stride = sizeof(XMFLOAT3);
    UINT offset = 0;
    context->IASetVertexBuffers(0, 1, &bezierVertexBuffer, &stride, &offset);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP);
    context->Draw(static_cast<UINT>(bezierPoints.size()), 0);
}

//////////////////////////////
// **終了処理**
//////////////////////////////
void UninitBezierCurve() {
    SAFE_RELEASE(bezierVertexBuffer);
}

