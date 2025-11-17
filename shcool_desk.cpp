//=============================================================================
//
// マップ処理 [shcool_desk.cpp]
// Author : 
//
//=============================================================================
#include "main.h"
#include "renderer.h"
#include "model.h"
#include "input.h"
#include "debugproc.h"
#include "shcool_desk.h"
#include "shadow.h"

//*****************************************************************************
// マクロ定義
//*****************************************************************************
#define	MODEL_SDK			"data/MODEL/SD.obj"		// 読み込むモデル名

//*****************************************************************************
// プロトタイプ宣言
//*****************************************************************************


//*****************************************************************************
// グローバル変数
//*****************************************************************************
static SDK			g_Shcool_desk[MAX_SDK];				// エネミー

int g_Shcool_desk_load = 0;

//=============================================================================
// 初期化処理
//=============================================================================
HRESULT InitShcool_desk(void)
{
	for (int i = 0; i < MAX_SDK; i++)
	{
		LoadModel(MODEL_SDK, &g_Shcool_desk[i].model);
		g_Shcool_desk[i].load = TRUE;

		g_Shcool_desk[i].pos = XMFLOAT3(-50.0f + i * 30.0f, -0.5f, 20.0f);
		g_Shcool_desk[i].rot = XMFLOAT3(0.0f, 0.0f, 0.0f);
		g_Shcool_desk[i].scl = XMFLOAT3(1.5f, 1.0f, 1.5f);

		g_Shcool_desk[i].spd  = 0.0f;			// 移動スピードクリア
		g_Shcool_desk[i].size = SDK_SIZE;	// 当たり判定の大きさ

		// モデルのディフューズを保存しておく。色変え対応の為。
		GetModelDiffuse(&g_Shcool_desk[i].model, &g_Shcool_desk[i].diffuse[0]);

		XMFLOAT3 pos = g_Shcool_desk[i].pos;
		pos.y -= (7.0f - 0.1f);
		g_Shcool_desk[i].shadowIdx = CreateShadow(pos, 0.4f, 0.4f);
		

	}


	return S_OK;
}

//=============================================================================
// 終了処理
//=============================================================================
void UninitShcool_desk(void)
{

	for (int i = 0; i < MAX_SDK; i++)
	{
		if (g_Shcool_desk[i].load)
		{
			UnloadModel(&g_Shcool_desk[i].model);
			g_Shcool_desk[i].load = FALSE;
		}
	}

}

//=============================================================================
// 更新処理
//=============================================================================
void UpdateShcool_desk(void)
{
	// エネミーを動かく場合は、影も合わせて動かす事を忘れないようにね！
	for (int i = 0; i < MAX_SDK; i++)
	{
		if (g_Shcool_desk[i].use == TRUE)		// このエネミーが使われている？
		{								// Yes


			// 影もプレイヤーの位置に合わせる
			XMFLOAT3 pos = g_Shcool_desk[i].pos;
			pos.y -= (7.0f - 0.1f);
			SetPositionShadow(g_Shcool_desk[i].shadowIdx, pos);
		}
	}




#ifdef _DEBUG
#endif


}

//=============================================================================
// 描画処理
//=============================================================================
void DrawShcool_desk(void)
{
	XMMATRIX mtxScl, mtxRot, mtxTranslate, mtxWorld;

	// カリング無効
	SetCullingMode(CULL_MODE_NONE);

	for (int i = 0; i < MAX_SDK; i++)
	{
		if (g_Shcool_desk[i].use == FALSE) continue;

		// ワールドマトリックスの初期化
		mtxWorld = XMMatrixIdentity();

		// スケールを反映
		mtxScl = XMMatrixScaling(g_Shcool_desk[i].scl.x, g_Shcool_desk[i].scl.y, g_Shcool_desk[i].scl.z);
		mtxWorld = XMMatrixMultiply(mtxWorld, mtxScl);

		// 回転を反映
		mtxRot = XMMatrixRotationRollPitchYaw(g_Shcool_desk[i].rot.x, g_Shcool_desk[i].rot.y + XM_PI, g_Shcool_desk[i].rot.z);
		mtxWorld = XMMatrixMultiply(mtxWorld, mtxRot);

		// 移動を反映
		mtxTranslate = XMMatrixTranslation(g_Shcool_desk[i].pos.x, g_Shcool_desk[i].pos.y, g_Shcool_desk[i].pos.z);
		mtxWorld = XMMatrixMultiply(mtxWorld, mtxTranslate);

		// ワールドマトリックスの設定
		SetWorldMatrix(&mtxWorld);

		XMStoreFloat4x4(&g_Shcool_desk[i].mtxWorld, mtxWorld);


		// モデル描画
		DrawModel(&g_Shcool_desk[i].model);
	}

	// カリング設定を戻す
	SetCullingMode(CULL_MODE_BACK);
}

//=============================================================================
// エネミーの取得
//=============================================================================
SDK *GetShcool_desk()
{
	return &g_Shcool_desk[0];
}
