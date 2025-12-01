#include "stdafx.h"
#include "TurtleShell.h"
#include "Player.h"
#include "Flag.h"

TurtleShell::TurtleShell()
{
	m_animationClips[enAnimationClip_Idle].Load	("Assets/animData/Enemy/TurtleShell/TurtleShell_Idle.tka");
	m_animationClips[enAnimationClip_Idle].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Walk].Load("Assets/animData/Enemy/TurtleShell/TurtleShell_Walk.tka"); 
	m_animationClips[enAnimationClip_Walk].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Run].Load("Assets/animData/Enemy/TurtleShell/TurtleShell_Run.tka");
	m_animationClips[enAnimationClip_Run].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Die].Load("Assets/animData/Enemy/TurtleShell/TurtleShell_Die.tka"); 
	m_animationClips[enAnimationClip_Die].SetLoopFlag(false);
	m_modelRender.Init("Assets/modelData/GrassLand/TurtleShell.tkm", m_animationClips, enAnimationClip_Num);
	m_characterController.Init(45.0f, 75.0f, m_position);

	m_player = FindGO<Player>("player");
	m_flag = FindGO<Flag>("flag");
	OnCollision();
}

TurtleShell::~TurtleShell()
{
	DeleteGO(m_collisionObject);
}

void TurtleShell::Update()
{
	Time();
	Move();
	Rotation();
	TurtleShellAnimation();
	Hit(); 
	if (m_time >= 3.0f)
	{
		m_collisionObject->SetIsEnable(true);
	}
	m_collisionObject->SetPosition(m_position);
	m_collisionObject->Update();
	m_modelRender.Update();
}

void TurtleShell::Move()
{
	Vector3 toPlayer = m_player->m_position - m_position;
	float distToPlayer = toPlayer.Length();
	if (distToPlayer <= 500)
	{
		toPlayer.Normalize();
		m_moveSpeed = toPlayer * 100.0f;
		m_moveSpeed.y = 0.0f;
		m_turtleShellState = 2;
	}
	else if (distToPlayer > 500)
	{
		m_moveSpeed = toPlayer * 0.0f;
		m_turtleShellState = 0;
	}

	if (m_characterController.IsOnGround() == false)
	{
		m_moveSpeed.y -= 40.0f;
	}

	m_position = m_characterController.Execute(m_moveSpeed, 2.0f / 60.0f);

	m_modelRender.SetPosition(m_position);
}

void TurtleShell::Rotation()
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

void TurtleShell::TurtleShellAnimation()
{
	switch (m_turtleShellState)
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

void TurtleShell::OnCollision()
{
	m_collisionObject = NewGO<CollisionObject>(0);

	m_collisionObject->CreateCapsule(m_position, Quaternion::Identity, 70.0f, 70.0f);
	m_collisionObject->SetName("TurtleShell");
	m_collisionObject->SetIsEnable(false);
	m_collisionObject->SetIsEnableAutoDelete(false);

}

void TurtleShell::Hit()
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
			m_flag->m_score += 200;
			m_flag->m_jump = true;
			m_flag->m_doubleJump = false;
			DeleteGO(this);
		}
	}
}

void TurtleShell::Time()
{
	m_time += g_gameTime->GetFrameDeltaTime();
}

void TurtleShell::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}
