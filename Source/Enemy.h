#pragma once

#include "System/ModelRenderer.h"
#include "Character.h"

//エネミー
class Enemy :public Character
{
protected:
	//3Dモデル
	Model* model = nullptr;

public:
	Enemy() {}
	~Enemy() override 
	{
		if (model)
		{
			delete model;
			model = nullptr;
		}
	}

	//破棄
	void Destroy();

	//更新処理
	virtual void Update(float elapsedTime) = 0;

	//描画処理
	virtual void Render(const RenderContext& rc, ModelRenderer* renderer) = 0;

	//3Dモデルのコピーをする
	void SetModel(Model* m)
	{
		if (model)
		{
			delete model;
		}
		model = new Model{ *m };
	}
};