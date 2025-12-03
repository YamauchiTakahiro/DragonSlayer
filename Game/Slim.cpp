#include "stdafx.h"
#include "Slim.h"
#include "Player.h"
#include "Flag.h"

Slim::Slim()
{
	m_animationClips[enAnimationClip_Idle].Load("Assets/animData/Enemy/Slim/Slim_Idle.tka");
	m_animationClips[enAnimationClip_Idle].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Walk].Load("Assets/animData/Enemy/Slim/Slim_Walk.tka");
	m_animationClips[enAnimationClip_Walk].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Run].Load("Assets/animData/Enemy/Slim/Slim_Run.tka");
	m_animationClips[enAnimationClip_Run].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Die].Load("Assets/animData/Enemy/Slim/Slim_Die.tka");
	m_animationClips[enAnimationClip_Die].SetLoopFlag(false);
	m_modelRender.Init("Assets/modelData/GrassLand/Slim.tkm", m_animationClips, enAnimationClip_Num);
	m_characterController.Init(40.0f, 25.0f, m_position);

	m_flag = FindGO<Flag>("flag");
	m_player = FindGO<Player>("player");
	OnCollision();
}

Slim::~Slim()
{
	DeleteGO(m_collisionObject);
}

void Slim::Update()
{
	Time();
	Move();
	Rotate();
	Hit();
	SlimAnimation();
	//モデルを更新する。
	m_collisionObject->SetPosition(m_position);
	m_collisionObject->Update();
	if (m_time >= 3.0f)
	{
		m_collisionObject->SetIsEnable(true);
	}
	if (m_position.y <= -1000)
	{
		DeleteGO(this);
		m_flag->m_enemyCount--;
	}
	if (m_isDie == true)
	{
		SlimDieTime();
	}
	if (m_slimDieTime >= 1.5f)
	{
		m_flag->m_enemyCount--;
		m_flag->m_score += 100;
		Die();
	}
	m_modelRender.Update();
}

void Slim::Move()
{
	Vector3 toPlayer = m_player->m_position - m_position;
	float distToPlayer = toPlayer.Length();
	if (distToPlayer <= 500 && m_slimState != 3)
	{
		toPlayer.Normalize();
		m_moveSpeed = toPlayer * 100.0f;
		m_moveSpeed.y = 0.0f;
		m_slimState = 2;
	}
	else if (distToPlayer > 500 && m_slimState != 3)
	{
		m_moveSpeed = toPlayer * 0.0f;
		m_slimState = 0;
	}

	if (m_characterController.IsOnGround() == false)
	{
		m_moveSpeed.y -= 40.0f;
	}

	m_position = m_characterController.Execute(m_moveSpeed, 2.0f / 60.0f);

	m_modelRender.SetPosition(m_position);
}

void Slim::Rotate()
{
	Vector3 toPlayer = m_player->m_position - m_position;
	float distToPlayer = toPlayer.Length();
	if (distToPlayer <= 500)
	{
		toPlayer.Normalize();
		m_rotation.SetRotationYFromDirectionXZ(toPlayer);
	}
	m_modelRender.SetRotation(m_rotation);
}

void Slim::SlimAnimation()
{
	switch (m_slimState)
	{
	case 0:
		m_modelRender.PlayAnimation(enAnimationClip_Idle);
		break;
	case 1:
		m_modelRender.PlayAnimation(enAnimationClip_Walk);		
		break;
	case 2:
		m_modelRender.PlayAnimation(enAnimationClip_Run);
		break;
	case 3:
		m_modelRender.PlayAnimation(enAnimationClip_Die);
		break;
	}
}

void Slim::OnCollision()
{
	m_collisionObject = NewGO<CollisionObject>(0);

	m_collisionObject->CreateCapsule(m_position, Quaternion::Identity, 50.0f, 70.0f);
	m_collisionObject->SetName("Slim");
	m_collisionObject->SetIsEnable(false);
	m_collisionObject->SetIsEnableAutoDelete(false);
}

void Slim::Hit()
{
	const auto& collisions = g_collisionObjectManager->FindCollisionObjects("Player");
	for (auto collision : collisions)
	{
		if (collision->IsHit(m_characterController) == true)
		{
			g_soundEngine->ResistWaveFileBank(4, "Assets/sound/SE/defeat.wav");
			SoundSource* se = NewGO<SoundSource>(0);
			se->Init(4);
			se->Play(false);
			se->SetVolume(3.5f);
			m_flag->m_jump = true;
			m_flag->m_doubleJump = false;
			m_slimState = 3;
			m_isDie = true;
		}
	}
}

void Slim::Time()
{
	m_time += g_gameTime->GetFrameDeltaTime();
}

void Slim::SlimDieTime()
{
	m_slimDieTime += g_gameTime->GetFrameDeltaTime();
}

void Slim::Die()
{
	DeleteGO(this);
}

void Slim::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}