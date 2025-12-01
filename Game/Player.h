#pragma once

class Flag;
class GrassLandGame;

class Player : public IGameObject
{
public:
	Player();
	~Player();
	void Update();
	void Move();
	void Rotation();
	void PlayerState();
	void PlayAnimation();
	void OnCollision();
	void Hit();

	void SetPosition(const Vector3& pos) 
	{
		m_position = pos; 
		m_characterController.SetPosition(pos);
		m_collisionObject->SetPosition(pos);
	}

	void SetRotation(const Quaternion& rot)
	{
		m_rotation = rot;
	}
	void Render(RenderContext& rc);

private:
	//メンバ変数
	ModelRender m_modelRender;
	enum EnAnimationClip {		//アニメーション。
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Jump,
		enAnimationClip_Run,
		enAnimationClip_Num,
	};
	AnimationClip m_animationClips[enAnimationClip_Num];
	CharacterController m_characterController;
	Flag* m_flag;
	GrassLandGame* m_grassLandGame;
	Vector3 m_moveSpeed;
	Quaternion m_rotation;
	int m_playerState = 0;
	CollisionObject* m_collisionObject = nullptr;

public:
	Vector3 m_position;
};