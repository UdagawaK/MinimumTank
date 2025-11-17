//=============================================================================
//
// マップ処理 [MAP.cpp]
// Author : 
//
//=============================================================================
#include "main.h"
#include "renderer.h"
#include "model.h"
#include "input.h"
#include "debugproc.h"
#include "map.h"
#include "shadow.h"

#include "player.h"    // ★追加: GetPlayer() を使うため
#include <windows.h>   // ★追加: OutputDebugString 用
#include <cassert>     // ★追加
#include <cmath>       // ★追加
#include <cstdio>      // ★追加
using namespace DirectX;

//*****************************************************************************
// マクロ定義
//*****************************************************************************
#define	MODEL_MAP			"data/MODEL/SDK.obj"		// 読み込むモデル名

//*****************************************************************************
// プロトタイプ宣言
//*****************************************************************************


//*****************************************************************************
// グローバル変数
//*****************************************************************************
static MAP			g_Map[MAX_MAP];				// エネミー
static stationery	g_Nori[MAX_OBJ];
static stationery	g_Pen[MAX_OBJ];
static stationery	g_Eraser[MAX_OBJ];

int g_Map_load = 0;
int g_Nori_load = 0;
int g_Pen_load = 0;
int g_Eraser_load = 0;


//static INTERPOLATION_DATA g_MoveTbl0[] = {	// pos, rot, scl, frame
//	{ XMFLOAT3(0.0f, 7.0f,  20.0f), XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT3(1.0f, 1.0f, 1.0f), 60 * 2 },
//	{ XMFLOAT3(-200.0f, 7.0f,  20.0f), XMFLOAT3(0.0f, 6.28f, 0.0f), XMFLOAT3(3.0f, 3.0f, 3.0f), 60 * 1 },
//	{ XMFLOAT3(-200.0f, 7.0f, 200.0f), XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT3(1.0f, 1.0f, 1.0f), 60 * 0.5f },
//
//};


//static INTERPOLATION_DATA* g_MoveTblAdr[] =
//{
//	g_MoveTbl0,
//
//};



//=============================================================================
// 初期化処理
//=============================================================================
HRESULT InitMap(void)
{
	for (int i = 0; i < MAX_MAP; i++)
	{
		LoadModel(MODEL_MAP, &g_Map[i].model);
		g_Map[i].load = TRUE;

		g_Map[i].pos = XMFLOAT3(-50.0f + i * 30.0f, -0.5f, 20.0f);
		g_Map[i].rot = XMFLOAT3(0.0f, 0.0f, 0.0f);
		g_Map[i].scl = XMFLOAT3(1.5f, 1.0f, 1.5f);

		g_Map[i].pos = XMFLOAT3(-50.0f + i * 30.0f, -1300.0f, 20.0f);
		g_Map[i].rot = XMFLOAT3(0.0f, 0.0f, 0.0f);
		g_Map[i].scl = XMFLOAT3(10.0f, 10.0f, 10.0f);

		g_Map[i].spd = 0.0f;			// 移動スピードクリア
		g_Map[i].size = MAP_SIZE;	// 当たり判定の大きさ

		// モデルのディフューズを保存しておく。色変え対応の為。
		GetModelDiffuse(&g_Map[i].model, &g_Map[i].diffuse[0]);

		XMFLOAT3 pos = g_Map[i].pos;
		pos.y -= (7.0f - 0.1f);
		g_Map[i].shadowIdx = CreateShadow(pos, 0.4f, 0.4f);

		g_Map[i].time = 0.0f;			// 線形補間用のタイマーをクリア
		g_Map[i].tblNo = 0;			// 再生する行動データテーブルNoをセット
		g_Map[i].tblMax = 0;			// 再生する行動データテーブルのレコード数をセット

		g_Map[i].use = TRUE;			// TRUE:生きてる

	}

	return S_OK;
}

//=============================================================================
// 終了処理
//=============================================================================
void UninitMap(void)
{

	for (int i = 0; i < MAX_MAP; i++)
	{
		if (g_Map[i].load)
		{
			UnloadModel(&g_Map[i].model);
			g_Map[i].load = FALSE;
		}
	}

	for (int i = 0; i < MAX_OBJ; i++)
	{
		if (g_Nori[i].load)
		{
			UnloadModel(&g_Nori[i].model);
			g_Nori[i].load = FALSE;
		}
	}

}

//=============================================================================
// 更新処理
//=============================================================================
void UpdateMap(void)
{
	for (int i = 0; i < MAX_MAP; i++)
	{
		if (g_Map[i].use == TRUE)
		{								// Yes

		}
	}

	for (int i = 0; i < MAX_OBJ; i++)
	{
		if (g_Nori[i].use == TRUE)
		{								// Yes

		}
	}

	CheckMapCollisions();   //追加: 当たり判定を呼ぶ

#ifdef _DEBUG

#endif
}

//=============================================================================
// 描画処理
//=============================================================================
void DrawMap(void)
{
	XMMATRIX mtxScl, mtxRot, mtxTranslate, mtxWorld;

	// カリング無効
	SetCullingMode(CULL_MODE_NONE);

	for (int i = 0; i < MAX_MAP; i++)//マップ描画
	{
		if (g_Map[i].use == FALSE) continue;

		// ワールドマトリックスの初期化
		mtxWorld = XMMatrixIdentity();

		// スケールを反映
		mtxScl = XMMatrixScaling(g_Map[i].scl.x, g_Map[i].scl.y, g_Map[i].scl.z);
		mtxWorld = XMMatrixMultiply(mtxWorld, mtxScl);

		// 回転を反映
		mtxRot = XMMatrixRotationRollPitchYaw(g_Map[i].rot.x, g_Map[i].rot.y + XM_PI, g_Map[i].rot.z);
		mtxWorld = XMMatrixMultiply(mtxWorld, mtxRot);

		// 移動を反映
		mtxTranslate = XMMatrixTranslation(g_Map[i].pos.x, g_Map[i].pos.y, g_Map[i].pos.z);
		mtxWorld = XMMatrixMultiply(mtxWorld, mtxTranslate);

		// ワールドマトリックスの設定
		SetWorldMatrix(&mtxWorld);

		XMStoreFloat4x4(&g_Map[i].mtxWorld, mtxWorld);


		// モデル描画
		DrawModel(&g_Map[i].model);
	}

	for (int i = 0; i < MAX_OBJ; i++)//遮蔽描画
	{
		if (g_Nori[i].use == FALSE) continue;

		// ワールドマトリックスの初期化
		mtxWorld = XMMatrixIdentity();

		// スケールを反映
		mtxScl = XMMatrixScaling(g_Nori[i].Oscl.x, g_Nori[i].Oscl.y, g_Nori[i].Oscl.z);
		mtxWorld = XMMatrixMultiply(mtxWorld, mtxScl);

		// 回転を反映
		mtxRot = XMMatrixRotationRollPitchYaw(g_Nori[i].Orot.x, g_Nori[i].Orot.y + XM_PI, g_Nori[i].Orot.z);
		mtxWorld = XMMatrixMultiply(mtxWorld, mtxRot);

		// 移動を反映
		mtxTranslate = XMMatrixTranslation(g_Nori[i].Opos.x, g_Nori[i].Opos.y, g_Nori[i].Opos.z);
		mtxWorld = XMMatrixMultiply(mtxWorld, mtxTranslate);

		// ワールドマトリックスの設定
		SetWorldMatrix(&mtxWorld);

		XMStoreFloat4x4(&g_Nori[i].mtxWorld, mtxWorld);


		// モデル描画
		DrawModel(&g_Nori[i].model);
	}

	// カリング設定を戻す
	SetCullingMode(CULL_MODE_BACK);
}

//*****************************************************************************
// 当たり判定処理（追加）
//*****************************************************************************

// 球-球の衝突解消
bool ResolveSphereCollision(const XMFLOAT3& centerA, float radiusA, XMFLOAT3& posB, float radiusB)
{
	XMVECTOR vA = XMLoadFloat3(&centerA);
	XMVECTOR vB = XMLoadFloat3(&posB);
	XMVECTOR v = XMVectorSubtract(vB, vA);

	XMVECTOR lenV = XMVector3Length(v);
	float dist = XMVectorGetX(lenV);

	const float EPS = 1e-6f;
	float minDist = radiusA + radiusB;

	if (dist < EPS)
	{
		XMFLOAT3 out = posB;
		out.y = centerA.y + minDist + 0.01f;
		posB = out;
		return true;
	}

	if (dist < minDist)
	{
		XMVECTOR n = XMVectorScale(v, 1.0f / dist);
		XMVECTOR tgt = XMVectorAdd(vA, XMVectorScale(n, minDist + 0.001f));
		XMStoreFloat3(&posB, tgt);
		return true;
	}

	return false;
}

// プレイヤーとマップ/オブジェクトの衝突をチェック
void CheckMapCollisions(void)
{
	PLAYER* pPlayer = GetPlayer();
	if (!pPlayer) return;

	float playerRadius = pPlayer->size;

	// --- マップとの衝突 ---
	for (int i = 0; i < MAX_MAP; i++)
	{
		if (!g_Map[i].use) continue;

		XMFLOAT3 mapPos = g_Map[i].pos;
		float mapRadius = g_Map[i].size;

		XMFLOAT3 newPlayerPos = pPlayer->pos;
		bool collided = ResolveSphereCollision(mapPos, mapRadius, newPlayerPos, playerRadius);

		if (collided)
		{
			pPlayer->pos = newPlayerPos;
#ifdef _DEBUG
			char buf[256];
			sprintf_s(buf, "Map collision: idx=%d\n", i);
			OutputDebugStringA(buf);
#endif
		}
	}

	// --- 文房具オブジェクトとの衝突 ---
	for (int i = 0; i < MAX_OBJ; i++)
	{
		if (g_Nori[i].use)
		{
			XMFLOAT3 pos = g_Nori[i].Opos;
			float radius = g_Nori[i].size;

			XMFLOAT3 newPlayerPos = pPlayer->pos;
			if (ResolveSphereCollision(pos, radius, newPlayerPos, playerRadius))
			{
				pPlayer->pos = newPlayerPos;
#ifdef _DEBUG
				OutputDebugStringA("Nori collision\n");
#endif
			}
		}
		if (g_Pen[i].use)
		{
			XMFLOAT3 pos = g_Pen[i].Opos;
			float radius = g_Pen[i].size;

			XMFLOAT3 newPlayerPos = pPlayer->pos;
			if (ResolveSphereCollision(pos, radius, newPlayerPos, playerRadius))
			{
				pPlayer->pos = newPlayerPos;
#ifdef _DEBUG
				OutputDebugStringA("Pen collision\n");
#endif
			}
		}
		if (g_Eraser[i].use)
		{
			XMFLOAT3 pos = g_Eraser[i].Opos;
			float radius = g_Eraser[i].size;

			XMFLOAT3 newPlayerPos = pPlayer->pos;
			if (ResolveSphereCollision(pos, radius, newPlayerPos, playerRadius))
			{
				pPlayer->pos = newPlayerPos;
#ifdef _DEBUG
				OutputDebugStringA("Eraser collision\n");
#endif
			}
		}
	}
}