#include "Pch.h"
#include "SpriteObjectBase.h"

#include "Renderer/SpriteRenderer.h"
#include "Texture/Texture.h"
#include "Texture/TextureManager.h"

#include "ShowObject/CShowObject.h"
#include "Transform.h"
#include "C_Mikomoto/Collision/CBoxCollider.h"

#include "DebugSystem/DebugLog.h"

//---------------------------------------------------------
//コンストラクタ
//---------------------------------------------------------
SpriteObjectBase::SpriteObjectBase(const std::string& filePath) : m_filePath(filePath), m_currentTexturePath(filePath)
{
	//OnInit()、シーンからもすぐにを使える
	AddComponent<CShowObject>();
}

//---------------------------------------------------------
//初期化
//---------------------------------------------------------
bool SpriteObjectBase::Initialize()
{
	if (m_currentTexturePath.empty())
	{
		DebugLogWrite("SpriteObjectBaseのファイルパスが空 / The file path for SpriteObjectBase is empty");
		return false;
	}

	//TextureManagerから画像を取得
	m_texture = TextureManager::GetInstance().LoadTexture(m_filePath);
	if (m_texture == nullptr)
	{
		DebugLogWrite("SpriteObjectBaseの画像読み込み失敗 / SpriteObjectBase image load failure");
		return false;
	}

	////サイズが設定されていなければ、読み込んだ画像本来のサイズを使用する
	//if (m_size.x <= 0.0f)
	//{
	//	m_size.x = static_cast<float>(m_texture->GetWidth());
	//}
	//if (m_size.y <= 0.0f)
	//{
	//	m_size.y = static_cast<float>(m_texture->GetHeight());
	//}


	//サイズを指定していなければ、1コマの大きさ(UVが画像全体なら画像の大きさ)にする
	ApplyDefaultSize();

	//当たり判定にも反映(サイズを指定していた場合のため)
	UpdateColliderSize();


	//画像の大きさで決まったサイズを当たり判定にも反映
	UpdateColliderSize();

	OnInit();

	return true;
}

//---------------------------------------------------------
//更新
//---------------------------------------------------------
void SpriteObjectBase::Update()
{
	//先にコンポーネントを更新
	UpdateComponents();

	OnUpdate();
}

//---------------------------------------------------------
//描画
//---------------------------------------------------------
void SpriteObjectBase::Draw()
{
	//ShowObjectComponentが付いているか確認
	std::shared_ptr<CShowObject> showComponent = GetComponent<CShowObject>();

	//コンポーネントが存在して、かつ非表示になっていたら描画しない
	if (showComponent != nullptr && !showComponent->IsVisible())
	{
		return;
	}

	if (m_texture == nullptr)
	{
		return;
	}

	//Transformから位置と回転を取得
	Float3 position = GetTransform().GetPosition();
	Float3 rotation = GetTransform().GetRotation();

	Float4 uvRect = m_uvRect;

	if (m_isFlipX)
	{
		std::swap(uvRect.x, uvRect.z);
	}

	SpriteRenderer::GetInstance().Draw(
		m_texture.get(),
		position.x,
		position.y,
		m_size.x,
		m_size.y,
		m_color,
		m_blendMode,
		rotation.z,
		uvRect);

	OnDraw();
}

void SpriteObjectBase::UnInitialize()
{
	//派生クラスが画像などを使う処理を書いても動くように、解放より前に書く
	OnUnInit();

	//画像の参照を手放す、画像そのものはTextureManagerが解放する
	m_texture.reset();
}

//---------------------------------------------------------
//位置設定(Float3で指定)
//---------------------------------------------------------
void SpriteObjectBase::SetPosition(const Float3& position)
{
	//std::shared_ptr<CTransform> transform = GetComponent<CTransform>();

	//if (transform)
	//{
	//	transform->SetPosition(position);
	//}

	GetTransform().SetPosition(position);

}

//---------------------------------------------------------
//位置設定(数値で指定)
//---------------------------------------------------------
void SpriteObjectBase::SetPosition(float x, float y, float z)
{
	//中身はFloat3のほうに任せる
	SetPosition(Float3(x, y, z));
}

void SpriteObjectBase::SetPosition(const Float2& position, float z)
{
	SetPosition(Float3(position.x, position.y, z));
}

//---------------------------------------------------------
//表示サイズ設定(Float2で指定)
//---------------------------------------------------------
void SpriteObjectBase::SetSize(const Float2& size)
{
	m_size = size;

	//指定した大きさを使う(1コマの大きさで上書きしないようにする)
	m_isSizeSpecified = true;

	//サイズ変更があったら当たり判定も変える
	UpdateColliderSize();
}

//---------------------------------------------------------
//表示サイズ設定(数値で指定)
//---------------------------------------------------------
void SpriteObjectBase::SetSize(float width, float height)
{
	SetSize(Float2(width, height));

	////サイズ変更があったら当たり判定も変える
	//UpdateColliderSize();
}

//---------------------------------------------------------
//色設定(Float4で指定)
//---------------------------------------------------------
void SpriteObjectBase::SetColor(const Float4& color)
{
	m_color = color;
}

//---------------------------------------------------------
//色設定(数値で指定)
//---------------------------------------------------------
void SpriteObjectBase::SetColor(float red, float green, float blue, float alpha)
{
	m_color =
	{
		red,
		green,
		blue,
		alpha
	};
}

//---------------------------------------------------------
//ブレンドステートの型、合成方法設定
//---------------------------------------------------------
void SpriteObjectBase::SetBlendMode(eSpriteBlendMode blendMode)
{
	m_blendMode = blendMode;
}

//---------------------------------------------------------
//画像のどこを描画するか設定
//---------------------------------------------------------
void SpriteObjectBase::SetUVRect(const Float4& uvRect)
{
	//1コマの大きさ(UVの幅・高さ)が変わったときだけ、表示サイズを計算し直す
	//コマが変わるたびに毎フレーム呼ばれるので、同じ大きさのコマなら当たり判定の更新などをしないようにするため
	const float EPSILON = 0.000001f;
	const bool isSpanChanged =
		std::fabs((uvRect.z - uvRect.x) - (m_uvRect.z - m_uvRect.x)) > EPSILON ||
		std::fabs((uvRect.w - uvRect.y) - (m_uvRect.w - m_uvRect.y)) > EPSILON;

	m_uvRect = uvRect;

	if (isSpanChanged)	ApplyDefaultSize();
}

//---------------------------------------------------------
//画像を差し替える
//---------------------------------------------------------
bool SpriteObjectBase::ChangeTexture(const std::string& filePath)
{
	//空ならコンストラクタで指定した画像に戻す
	const std::string& newPath = filePath.empty() ? m_filePath : filePath;

	//同じ画像なら何もしない(アニメーションを切り替えるたびに読み込まないようにするため)
	if (newPath == m_currentTexturePath && m_texture)	return true;

	m_currentTexturePath = newPath;

	//まだ初期化していなければ、Initialize()で読み込む
	if (m_texture == nullptr)	return true;

	//TextureManagerが同じ画像を使い回すので、何度切り替えても読み込みは1回だけ
	std::shared_ptr<Texture> texture = TextureManager::GetInstance().LoadTexture(newPath);

	if (texture == nullptr)
	{
		DebugLogWrite("画像の差し替え失敗 / Failed to change texture");
		return false;
	}

	m_texture = texture;

	//画像の大きさが変わった場合に備えて、1コマの大きさを計算し直す
	ApplyDefaultSize();

	return true;
}

void SpriteObjectBase::UpdateColliderSize()
{
	//当たり判定がついていないオブジェクトでは何もしない
	std::shared_ptr<CBoxCollider> collider = GetComponent<CBoxCollider>();
	if (collider)
	{
		//サイズを変えたら、GetSize()で取り直して当たり判定も変える
		collider->SetCollisionSize(GetSize());
	}
}

//---------------------------------------------------------
//1コマの大きさを表示サイズにする
//---------------------------------------------------------
void SpriteObjectBase::ApplyDefaultSize()
{
	//大きさを指定している、または画像がまだないときは何もしない
	if (m_isSizeSpecified || m_texture == nullptr)	return;

	//UVの幅・高さ(左右反転で負になっても大丈夫なように絶対値)
	const float uvWidth = std::fabs(m_uvRect.z - m_uvRect.x);
	const float uvHeight = std::fabs(m_uvRect.w - m_uvRect.y);

	//画像の大きさ×UVの範囲＝1コマの大きさ
	m_size = Float2(
		static_cast<float>(m_texture->GetWidth()) * uvWidth,
		static_cast<float>(m_texture->GetHeight()) * uvHeight);

	//当たり判定も1コマの大きさにする
	UpdateColliderSize();
}