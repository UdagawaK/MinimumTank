//=============================================================================
//
// エネミーモデル処理 [bullet.cpp]
// Author : 
//
//=============================================================================
#include "main.h"
#include "renderer.h"
#include "model.h"
#include "input.h"
#include "debugproc.h"
#include "bullet.h"
#include "shadow.h"

//*****************************************************************************
// マクロ定義
//*****************************************************************************
#define	MODEL_BULLET			"data/MODEL/TB.obj"		// 読み込むモデル名

#define	VALUE_MOVE			(5.0f)						// 移動量
#define	VALUE_ROTATE		(XM_PI * 0.02f)				// 回転量
#define	BULLET_SPEED		(50.0f)			// 弾の移動スピード


#define BULLET_SHADOW_SIZE	(0.4f)						// 影の大きさ
#define BULLET_OFFSET_Y		(7.0f)						// エネミーの足元をあわせる


//*****************************************************************************
// プロトタイプ宣言
//*****************************************************************************


//*****************************************************************************
// グローバル変数
//*****************************************************************************
static BULLET			g_Bullet[MAX_BULLET];				// エネミー

int g_Bullet_load = 0;

//=============================================================================
// 初期化処理
//=============================================================================
HRESULT InitBullet(void)
{
	for (int i = 0; i < MAX_BULLET; i++)
	{
		LoadModel(MODEL_BULLET, &g_Bullet[i].model);
		g_Bullet[i].load = TRUE;

		g_Bullet[i].pos = XMFLOAT3(0.0f, 0.0f, 0.0f);
		g_Bullet[i].rot = XMFLOAT3(0.0f, 0.0f, 0.0f);
		g_Bullet[i].scl = XMFLOAT3(1.0f, 1.0f, 1.0f);

		g_Bullet[i].spd = 5.0f;			// 移動スピードクリア
		g_Bullet[i].size = BULLET_SIZE;	// 当たり判定の大きさ

		// モデルのディフューズを保存しておく。色変え対応の為。
		GetModelDiffuse(&g_Bullet[i].model, &g_Bullet[i].diffuse[0]);

		//XMFLOAT3 pos = g_Bullet[i].pos;
		//pos.y -= (BULLET_OFFSET_Y - 0.1f);
		//g_Bullet[i].shadowIdx = CreateShadow(pos, BULLET_SHADOW_SIZE, BULLET_SHADOW_SIZE);

		g_Bullet[i].time = 0.0f;			// 線形補間用のタイマーをクリア
		g_Bullet[i].tblNo = 0;			// 再生する行動データテーブルNoをセット
		g_Bullet[i].tblMax = 0;			// 再生する行動データテーブルのレコード数をセット

		g_Bullet[i].use = FALSE;			// TRUE:生きてる

	}
	return S_OK;
}

//=============================================================================
// 終了処理
//=============================================================================
void UninitBullet(void)
{

	for (int i = 0; i < MAX_BULLET; i++)
	{
		if (g_Bullet[i].load)
		{
			UnloadModel(&g_Bullet[i].model);
			g_Bullet[i].load = FALSE;
		}
	}

}

//=============================================================================
// 更新処理
//=============================================================================
void UpdateBullet(void)
{
	// エネミーを動かく場合は、影も合わせて動かす事を忘れないようにね！
	for (int i = 0; i < MAX_BULLET; i++)
	{
		if (g_Bullet[i].use)
		{
			// 弾の移動処理
			g_Bullet[i].pos.x -= sinf(g_Bullet[i].rot.y) * g_Bullet[i].spd;
			g_Bullet[i].pos.y;
			g_Bullet[i].pos.z -= cosf(g_Bullet[i].rot.y) * g_Bullet[i].spd;
		}

		//if (g_Bullet[i].pos.x < MAP_LEFT
		//	|| g_Bullet[i].pos.x > MAP_RIGHT
		//	|| g_Bullet[i].pos.x < MAP_DOWN
		//	|| g_Bullet[i].pos.z > MAP_TOP)
		//{
		//	g_Bullet[i].use = FALSE;
		//	ReleaseShadow(g_Bullet[i].shadowIdx);
		//}

		if (g_Bullet[i].use == TRUE)		// このエネミーが使われている？
		{								// Yes

			for (int j = 0; j < g_Bullet[4].model.SubsetNum; j++)
			{
				SetModelDiffuse(&g_Bullet[i].model, j, XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f));
			}
			// 移動処理
		}




			// 影もプレイヤーの位置に合わせる
			XMFLOAT3 pos = g_Bullet[i].pos;
			pos.y -= (BULLET_OFFSET_Y - 0.1f);
			SetPositionShadow(g_Bullet[i].shadowIdx, pos);
	}
}

//=============================================================================
// 描画処理
//=============================================================================
void DrawBullet(void)
{
	XMMATRIX mtxScl, mtxRot, mtxTranslate, mtxWorld;

	// カリング無効
	SetCullingMode(CULL_MODE_NONE);

	for (int i = 0; i < MAX_BULLET; i++)
	{
		if (g_Bullet[i].use == FALSE) continue;

		// ワールドマトリックスの初期化
		mtxWorld = XMMatrixIdentity();

		// スケールを反映
		mtxScl = XMMatrixScaling(g_Bullet[i].scl.x, g_Bullet[i].scl.y, g_Bullet[i].scl.z);
		mtxWorld = XMMatrixMultiply(mtxWorld, mtxScl);

		// 回転を反映
		mtxRot = XMMatrixRotationRollPitchYaw(g_Bullet[i].rot.x, g_Bullet[i].rot.y + XM_PI, g_Bullet[i].rot.z);
		mtxWorld = XMMatrixMultiply(mtxWorld, mtxRot);

		// 移動を反映
		mtxTranslate = XMMatrixTranslation(g_Bullet[i].pos.x, g_Bullet[i].pos.y, g_Bullet[i].pos.z);
		mtxWorld = XMMatrixMultiply(mtxWorld, mtxTranslate);

		// ワールドマトリックスの設定
		SetWorldMatrix(&mtxWorld);

		XMStoreFloat4x4(&g_Bullet[i].mtxWorld, mtxWorld);


		// モデル描画
		DrawModel(&g_Bullet[i].model);
	}

	// カリング設定を戻す
	SetCullingMode(CULL_MODE_BACK);
}

//=============================================================================
// 弾のパラメータをセット
//=============================================================================
int SetBullet(XMFLOAT3 pos, XMFLOAT3 rot, XMFLOAT3 scl)
{
	int nIdxBullet = -1;

	for (int nCntBullet = 0; nCntBullet < MAX_BULLET; nCntBullet++)
	{
		if (!g_Bullet[nCntBullet].use)
		{
			g_Bullet[nCntBullet].pos = pos;
			g_Bullet[nCntBullet].rot = rot;
			g_Bullet[nCntBullet].scl = scl;
			g_Bullet[nCntBullet].pos.y += 10.0f;
			g_Bullet[nCntBullet].scl = { 0.7f, 0.7f, 0.7f };
			g_Bullet[nCntBullet].use = TRUE;

			// 影の設定
			g_Bullet[nCntBullet].shadowIdx = CreateShadow(g_Bullet[nCntBullet].pos, 0.5f, 0.5f);

			nIdxBullet = nCntBullet;

			//	PlaySound(SOUND_LABEL_SE_shot000);

			break;
		}
	}

	return nIdxBullet;
}

//=============================================================================
// 弾の取得
//=============================================================================
BULLET* GetBullet()
{
	return &g_Bullet[0];
}
