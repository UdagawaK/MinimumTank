//=============================================================================
//
// ロックオン処理 [lockon.cpp]
// Author : 
//
//=============================================================================
#include "main.h"
#include "input.h"
#include "camera.h"
#include "debugproc.h"
#include "player.h"
#include "enemy.h"

//*****************************************************************************
//クラス定義
//*****************************************************************************
class lockon
{
public:
	DirectX::XMFLOAT3	pos;				//	「位置(座標)」
	DirectX::XMFLOAT3	target;				//	「注視点」

	// カメラのy座標が0だと地面に埋まるため、1.0fを代入
	//yを高くすると見降ろしになる

	void lockon::Update(DirectX::XMFLOAT3 target_pos, DirectX::XMFLOAT3 player_pos, float distance)	//ロックオンカメラ
	{
		// 単位ベクトル取得
		DirectX::XMFLOAT3 player_to_target = DirectX::XMFLOAT3(target_pos.x - player_pos.x, target_pos.y - player_pos.y, target_pos.z - player_pos.z);
		float length = sqrtf(powf(player_to_target.x, 2.0f) + powf(player_to_target.y, 2.0f) + powf(player_to_target.z, 2.0f));
		DirectX::XMFLOAT3 unitvec_player_to_target = DirectX::XMFLOAT3(player_to_target.x / length, player_to_target.y / length, player_to_target.z / length);

		//カメラ位置取得
		pos = DirectX::XMFLOAT3(player_pos.x - unitvec_player_to_target.x * distance, 1.0f, player_pos.z - unitvec_player_to_target.z * distance);

		//注視点取得
		target = DirectX::XMFLOAT3(target_pos.x + unitvec_player_to_target.x, target_pos.y + unitvec_player_to_target.y, target_pos.z + unitvec_player_to_target.z);
	}
};
/*
Player_to_Target(PtT)
目標の座標からプレイヤーの座標分引く

sqrtf(powf(player_to_target.x, 2.0f)
プレイヤーX座標の二乗の平方根
				 powf　sqrtf


*/