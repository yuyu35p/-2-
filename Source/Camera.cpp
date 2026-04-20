#include "Camera.h"

//指定方向を向く
void Camera::SetLookAt(const DirectX::XMFLOAT3& eye, const DirectX::XMFLOAT3& focus, 
	const DirectX::XMFLOAT3& up)
{
	//視点、注視点、上方向からビュー行列を作成
	//カメラの位置のfloatの配列からベクトルへ変換
	DirectX::XMVECTOR Eye = DirectX::XMLoadFloat3(&eye);
	//カメラの注視点のfloatの配列からベクトルへ変換
	DirectX::XMVECTOR Focus = DirectX::XMLoadFloat3(&focus);
	//上向きfloatの配列からベクトルへ変換
	DirectX::XMVECTOR Up = DirectX::XMLoadFloat3(&up);
	//3つのベクトルからビュー行列を生成
	DirectX::XMMATRIX View = DirectX::XMMatrixLookAtLH(Eye, Focus, Up);

	DirectX::XMStoreFloat4x4(&view, View);

	//カメラの方向を取り出す
	this->right.x = view._11;
	this->right.y = view._21;
	this->right.z = view._31;

	this->up.x = view._12;
	this->up.y = view._22;
	this->up.z = view._32;

	this->front.x = view._13;
	this->front.y = view._23;
	this->front.z = view._33;

	//視点、注視点を保存
	this->eye = eye;
	this->focus = focus;


}

//パースペクティブ設定
void Camera::SetPerspectiveFov(float fovY, float aspect, float nearZ, float farZ)
{
	//上の値を使ってパースペクティブ設定
	DirectX::XMMATRIX Projection = DirectX::XMMatrixPerspectiveFovLH(fovY, aspect, nearZ, farZ);
	//プロジェクション行列を設定
	DirectX::XMStoreFloat4x4(&projection, Projection);
}