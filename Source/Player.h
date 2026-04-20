#pragma once

#include"System/ModelRenderer.h"
#include"Character.h"
#include"ProjectileManager.h"


//プレイヤー
class Player :public Character
{
private:
	Player() {};
	~Player() override {};

public:
	//インスタンス取得
	static Player& Instatce()
	{
		static Player Instance;
		return Instance;
	}

	//初期化
	void Initialize();

	//終了化
	void Finalize();

	//更新処理
	void Update(float elapsedTime);

	//描画処理
	void Render(const RenderContext& rc, ModelRenderer* renderer);

	//移動入力処理
	void InputMove(float elapsedTime);

	//デバッグ用GUI描画
	void DrawDebugGUI();

	//デバッグプリミティブ描画
	void RenderDebugPrimitive(const RenderContext& rc, ShapeRenderer*renderer);

	//ジャンプ入力処理
	void InputJump();

protected:
	//着地したときに呼ばれる
	void OnLanding()override;

private:

	ProjectileManager projectileManager;

	float turnSpeed = DirectX::XMConvertToRadians(720);

	Model* model = nullptr;

	//スティック入力値から移動ベクトルを取得
	DirectX::XMFLOAT3 GetMoveVec() const;

	float moveSpeed = 5.0f;

	//プレイヤーとエネミーとの衝突判定
	void CollisionPlayerVsEnemies();

	//弾丸入力処理
	void InputProjectile();

	//弾丸と敵の衝突処理
	void CollisionProjectileVsEnemies();

	float JumpSpeed = 12.0f;

	int jumpCount = 0;
	int jumpLimit = 2;

	float mansis = 9;
};