#pragma once

#include<vector>
#include"Enemy.h"
#include<set>

using namespace std;

//エネミーマネージャー
class EnemyManager
{
private:
	EnemyManager() {}
	~EnemyManager() {}

public:
	//唯一のインスタンス取得
	static EnemyManager& Instance()
	{
		static EnemyManager instance;
		return instance;
	}

	//更新処理
	void Update(float elapsedTime);

	//描画処理
	void Render(const RenderContext& rc, ModelRenderer* renderer);

	//エネミー登録
	void Register(int type, float posx, float posy, float posz);
	
	//エネミー削除
	void Remove(Enemy* enemy);

	//エネミー全削除
	void Clear();

	//デバッグプリミティブ描画
	void RenderDebugPrimitive(const RenderContext& rc, ShapeRenderer* renderer);

	//エネミー数取得
	int GetEnemyCount()const { return static_cast<int>(enemies.size()); }

	//エネミー取得
	Enemy* GetEnemy(int index) { return enemies.at(index); }

	//3Dモデルの登録
	void RegistModel(std::string filename);

	//3Dモデルの全削除
	void ClearModel();
private:
	//エネミー同士の衝突処理
	void CollisionEnemyVsEnemies();


	//ベクター配列でエネミークラスのポインタ変数を定義
	std::vector<Enemy*> enemies;
	//ベクター配列でモデルクラスのポインタ変数を定義
	std::vector<Model*>models;

	std::set<Enemy*> removes;
};