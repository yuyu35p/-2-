#include "EnemyManager.h"
#include"Collision.h"
#include"EnemySlime.h"


//更新処理
void EnemyManager::Update(float elapsedTime)
{
	for (Enemy* enemy : enemies)
	{
		enemy->Update(elapsedTime);
	}

	//破棄処理
	// enemiesの範囲for文中でerase()すると不具合が発生してしまうため、
	// 更新処理が終わった後に破棄リストに積まれたオブジェクトを削除する
	for (Enemy* enemy : removes)
	{
		//std::vectorから要素を削除する場合はイテレーターで削除しなければならない
		std::vector<Enemy*>::iterator it = std::find(enemies.begin(), enemies.end(), enemy);
		if (it != enemies.end())
		{
			enemies.erase(it);
		}

		//削除
		delete enemy;
	}
	//破棄リストをクリア
	removes.clear();

	//敵同士の衝突処理
	CollisionEnemyVsEnemies();
}

//描画処理
void EnemyManager::Render(const RenderContext& rc, ModelRenderer* renderer)
{
	for (Enemy* enemy : enemies)
	{
		enemy->Render(rc, renderer);
	}
}

//エネミー登録
void EnemyManager::Register(int type, float posx, float posy, float posz)
{
	//敵配列に追加する
	if (type == 0)
	{
		auto& p = enemies.emplace_back(new EnemySlime{});
		p->SetModel(models[type]);
		p->SetPosition(DirectX::XMFLOAT3(posx, posy, posz));
		//モデルが大きいのでスケーリング
		p->SetScale(DirectX::XMFLOAT3(0.01f, 0.01f, 0.01f));
	}

	if (type == 1)
	{
		auto& p = enemies.emplace_back(new EnemySlime{});
		p->SetModel(models[type]);
		p->SetPosition(DirectX::XMFLOAT3(posx, posy, posz));
		//モデルが大きいのでスケーリング
		p->SetScale(DirectX::XMFLOAT3(0.01f, 0.01f, 0.01f));
	}

	if (type == 2)
	{
		auto& p = enemies.emplace_back(new EnemySlime{});
		p->SetModel(models[type]);
		p->SetPosition(DirectX::XMFLOAT3(posx, posy, posz));
		//モデルが大きいのでスケーリング
		p->SetScale(DirectX::XMFLOAT3(0.1f, 0.1f, 0.1f));
	}

}

//エネミー削除
void EnemyManager::Remove(Enemy* enemy)
{
	//破棄リストに追加
	removes.insert(enemy);
}

//エネミー全削除
void EnemyManager::Clear()
{
	for (Enemy* enemy : enemies)
	{
		delete enemy;
	}
	enemies.clear();
}

//デバッグプリミティブ描画
void EnemyManager::RenderDebugPrimitive(const RenderContext& rc, ShapeRenderer* renderer)
{
	for (Enemy* enemy : enemies)
	{
		enemy->RenderDebugPrimitive(rc, renderer);
	}
}

//エネミー同士の衝突処理
void EnemyManager::CollisionEnemyVsEnemies()
{
	size_t enemyCount = enemies.size();
	for (int i = 0; i < enemyCount; ++i)
	{
		Enemy* enemyA = enemies.at(i);
		for (int j = i + 1; j < enemyCount; ++j)
		{
			Enemy* enemyB = enemies.at(j);

			DirectX::XMFLOAT3 outPosition;
			if (Collision::IntersectCylinderVsCylinder(
				enemyA->GetPosition(),
				enemyA->GetRadius(),
				enemyA->GetHeight(),
				enemyB->GetPosition(),
				enemyB->GetRadius(),
				enemyB->GetHeight(),
				outPosition))
			{
				enemyB->SetPosition(outPosition);
			}
		}
	}
}

//3Dモデルの登録
void EnemyManager::RegistModel(string filename)
{
	//3Dモデルを読み込んで配列に追加する
	models.emplace_back(new Model(filename.c_str()));
}

//3Dモデルの全削除
void EnemyManager::ClearModel()
{
	//3Dモデルの配列の全体をループ処理
	for (Model* model : models)
	{
		//3Dモデルが存在したら
		if (model)
		{
			//3Dモデルを破棄する
			delete model;
		}
	}
	//モデル用配列の要素を全て消す
	models.clear();
}
