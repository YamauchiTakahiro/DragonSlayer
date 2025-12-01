#include "stdafx.h"
#include "Player.h"
#include "collision/CollisionObject.h"
#include "Flag.h"

Player::Player()
{
	m_animationClips[enAnimationClip_Idle].Load("Assets/animData/Player/idle.tka");
	m_animationClips[enAnimationClip_Idle].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Walk].Load("Assets/animData/Player/walk.tka");
	m_animationClips[enAnimationClip_Walk].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Jump].Load("Assets/animData/Player/jump.tka");
	m_animationClips[enAnimationClip_Jump].SetLoopFlag(false);
	m_animationClips[enAnimationClip_Run].Load("Assets/animData/Player/run.tka");
	m_animationClips[enAnimationClip_Run].SetLoopFlag(true);
	//モデルを初期化する。
	m_position = Vector3(0.0f, 0.0f, 0.0f);
	m_modelRender.Init("Assets/modelData/unityChan.tkm", m_animationClips, enAnimationClip_Num, enModelUpAxisY);
	m_characterController.Init(25.0f, 75.0f, m_position);
	m_flag = FindGO<Flag>("flag");
	OnCollision();
}

Player::~Player()
{
	DeleteGO(m_collisionObject);
}

void Player::Update()
{
	Move();

	Rotation();

	PlayerState();

	PlayAnimation();

	Hit();

	if (m_characterController.IsOnGround() == true)
	{
		m_collisionObject->SetIsEnable(false);
	}
	m_collisionObject->SetPosition(m_position);
	m_collisionObject->Update();

	//モデルを更新する。
	m_modelRender.Update();
}

void Player::Move()
{
	m_moveSpeed.x = 0.0f;
	m_moveSpeed.z = 0.0f;

	Vector3 stickL;
	stickL.x = g_pad[0]->GetLStickXF();
	stickL.y = g_pad[0]->GetLStickYF();

	Vector3 forward = g_camera3D->GetForward();
	Vector3 right = g_camera3D->GetRight();

	forward.y = 0.0f;
	right.y = 0.0f;

	if (g_pad[0]->IsPress(enButtonY) == false)
	{
		right *= stickL.x * 120.0f;
		forward *= stickL.y * 120.0f;
	}

	if (g_pad[0]->IsPress(enButtonY))
	{
		right *= stickL.x * 240.0f;
		forward *= stickL.y * 240.0f;
	}

	m_moveSpeed += right + forward;

	//二段ジャンプ
	if (m_characterController.IsOnGround())
	{
		m_moveSpeed.y = 0.0f;
		m_flag->m_doubleJump = false;
		if (g_pad[0]->IsTrigger(enButtonB))
		{
			m_moveSpeed.y = 240.0f;
			g_soundEngine->ResistWaveFileBank(3, "Assets/sound/SE/jump.wav");
			SoundSource* se = NewGO<SoundSource>(0);
			se->Init(3);
			se->Play(false);
			se->SetVolume(3.5f);
		}
		else if (g_pad[0]->IsTrigger(enButtonA))
		{
			if (m_flag->m_GrassLandMoveFlag == false && m_flag->m_CastleMoveFlag == false)
			{
				m_moveSpeed.y = 240.0f;
				g_soundEngine->ResistWaveFileBank(3, "Assets/sound/SE/jump.wav");
				SoundSource* se = NewGO<SoundSource>(0);
				se->Init(3);
				se->Play(false);
				se->SetVolume(3.5f);
			}
		}
	}
	if (m_characterController.IsOnGround() == false && m_flag->m_doubleJump == false)
	{
		if (g_pad[0]->IsTrigger(enButtonB))
		{
			m_moveSpeed.y = 240.0f;
			m_flag->m_doubleJump = true;
			g_soundEngine->ResistWaveFileBank(3, "Assets/sound/SE/jump.wav");
			SoundSource* se = NewGO<SoundSource>(0);
			se->Init(3);
			se->Play(false);
			se->SetVolume(3.5f);
		}
		if (g_pad[0]->IsTrigger(enButtonA))
		{
			if (m_flag->m_GrassLandMoveFlag == false && m_flag->m_CastleMoveFlag == false)
			{
				m_moveSpeed.y = 240.0f;
				m_flag->m_doubleJump = true;
				g_soundEngine->ResistWaveFileBank(3, "Assets/sound/SE/jump.wav");
				SoundSource* se = NewGO<SoundSource>(0);
				se->Init(3);
				se->Play(false);
				se->SetVolume(3.5f);
			}
		}
		if (m_flag->m_jump == true)
		{
			m_moveSpeed.y = 240.0f;
			m_flag->m_jump = false;
			g_soundEngine->ResistWaveFileBank(3, "Assets/sound/SE/jump.wav");
			SoundSource* se = NewGO<SoundSource>(0);
			se->Init(3);
			se->Play(false);
			se->SetVolume(3.5f);
		}

	}
	if (m_characterController.IsOnGround() == false)
	{
		m_moveSpeed.y -= 8.0f;
	}

	if(m_characterController.IsOnGround() == false)
	{
		m_collisionObject->SetIsEnable(true);
	}

	m_position = m_characterController.Execute(m_moveSpeed, 2.0f / 60.0f);

	m_modelRender.SetPosition(m_position);
}

void Player::Rotation()
{
	if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
	{
		m_rotation.SetRotationYFromDirectionXZ(m_moveSpeed);

		m_modelRender.SetRotation(m_rotation);
	}
}

void Player::PlayerState()
{
	if (m_characterController.IsOnGround() == false)
	{
		m_playerState = 1;


		return;
	}

	if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
	{
		m_playerState = 2;
		if (g_pad[0]->IsPress(enButtonY))
		{
			m_playerState = 3;
		}
	}

	else
	{
		m_playerState = 0;
	}
}

void Player::PlayAnimation()
{
	switch (m_playerState)
	{
	case 0:
		m_modelRender.PlayAnimation(enAnimationClip_Idle);
		break;
	case 1:
		m_modelRender.PlayAnimation(enAnimationClip_Jump);
		break;
	case 2:
		m_modelRender.PlayAnimation(enAnimationClip_Walk);
		break;
	case 3:
		m_modelRender.PlayAnimation(enAnimationClip_Run);
		break;
	}
}

void Player::Render(RenderContext& rc)
{
	//モデルを表示する。
	m_modelRender.Draw(rc);
}

void Player::OnCollision()
{
	m_collisionObject = NewGO<CollisionObject>(0);

	m_collisionObject->CreateSphere(m_position, Quaternion::Identity, 20.0f);
	m_collisionObject->SetName("Player");
	m_collisionObject->SetIsEnable(false);
	m_collisionObject->SetIsEnableAutoDelete(false);
}

void Player::Hit()
{
	const auto& collisions = g_collisionObjectManager->FindCollisionObjects("Slim");
	for (auto collision : collisions)
	{
		if (collision->IsHit(m_characterController) == true)
		{
			m_flag->m_damageFlag = true;
		}
	}

	const auto& collisions2 = g_collisionObjectManager->FindCollisionObjects("TurtleShell");
	for (auto collision : collisions2)
	{
		if (collision->IsHit(m_characterController) == true)
		{
			m_flag->m_damageFlag = true;
		}
	}

	const auto& collisions3 = g_collisionObjectManager->FindCollisionObjects("Boss");
	for (auto collision : collisions3)
	{
		if (collision->IsHit(m_characterController) == true)
		{
			m_flag->m_damageFlag = true;
		}
	}
}