#include "stdafx.h"
#include "Boss.h"
#include "Player.h"
#include "Flag.h"

Boss::Boss()
{

}

Boss::~Boss()
{
	DeleteGO(m_collisionObject);
	//DeleteGO(m_attackCollisionObject);
}

bool Boss::Start()
{
	m_animationClips[enAnimationClip_Idle].Load("Assets/animData/Enemy/Boss/Boss_Idle.tka");
	m_animationClips[enAnimationClip_Idle].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Walk].Load("Assets/animData/Enemy/Boss/Boss_Walk.tka");
	m_animationClips[enAnimationClip_Walk].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Run].Load("Assets/animData/Enemy/Boss/Boss_Run.tka");
	m_animationClips[enAnimationClip_Run].SetLoopFlag(true);
	m_animationClips[enAnimationClip_AttackMouth].Load("Assets/animData/Enemy/Boss/Boss_AttackMouth.tka");
	m_animationClips[enAnimationClip_AttackMouth].SetLoopFlag(true);
	m_animationClips[enAnimationClip_AttackFlame].Load("Assets/animData/Enemy/Boss/Boss_AttackFlame.tka");
	m_animationClips[enAnimationClip_AttackFlame].SetLoopFlag(false);
	m_animationClips[enAnimationClip_Die].Load("Assets/animData/Enemy/Boss/Boss_Die.tka");
	m_animationClips[enAnimationClip_Die].SetLoopFlag(true);
	m_modelRender.Init("Assets/modelData/Castle/Boss.tkm", m_animationClips, enAnimationClip_Num);
	m_characterController.Init(70.0f, 70.0f, m_position);

	m_player = FindGO<Player>("player");
	m_flag = FindGO<Flag>("flag");
	OnCollisiom();
	return true;
}

void Boss::Update()
{
	Time();
	Move();
	Rotation();
	BossState();
	BossAnimation();
	Hit();
	ToPlayer();
	m_collisionObject->SetPosition(m_position);
	m_collisionObject->Update();
	if (m_time >= 3.0f)
	{
		m_collisionObject->SetIsEnable(true);
	}
	if (m_bossHP == 0)
	{
		Dead();
	}
	m_modelRender.Update();
}

void Boss::Move()
{
	if (m_distToPlayer <= 900)
	{
		m_moveSpeed = m_toPlayer * 150.0f;
		m_moveSpeed.y = 0.0f;
	}
	else if (m_distToPlayer <= 1200)
	{
		m_moveSpeed = m_toPlayer * 100.0f;
		m_moveSpeed.y = 0.0f;
	}
	else if (m_distToPlayer > 1200)
	{
		m_moveSpeed = m_toPlayer * 0.0f;
	}

	if (m_characterController.IsOnGround() == false)
	{
		m_moveSpeed.y -= 20.0f;
	}

	m_position = m_characterController.Execute(m_moveSpeed, 2.0f / 60.0f);

	m_modelRender.SetPosition(m_position);
}

void Boss::Rotation()
{
	
	if (m_distToPlayer <= 1200)
	{
		m_rotation.SetRotationYFromDirectionXZ(m_toPlayer);
	}
	m_modelRender.SetRotation(m_rotation);
}



void Boss::BossState()
{
	if (m_distToPlayer <= 900)
	{
		m_bossState = 2;
	}
	else if (m_distToPlayer <= 1200)
	{
		m_bossState = 1;
	}
	else if (m_distToPlayer > 1200)
	{
		m_bossState = 0;
	}
}

void Boss::BossAnimation()
{
	switch (m_bossState)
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
	/*case 3:
		m_modelRender.PlayAnimation(enAnimationClip_AttackMouth);
		break;*/
	//case 4:
	//	//m_modelRender.PlayAnimation(enAnimationClip_AttackFlame);
	//	break;
	case 5:
		m_modelRender.PlayAnimation(enAnimationClip_Die);
		break;
	}
}

void Boss::OnCollisiom()
{
	m_collisionObject = NewGO<CollisionObject>(0);

	m_collisionObject->CreateSphere(m_position, Quaternion::Identity, 100.0f);
	m_collisionObject->SetName("Boss");
	m_collisionObject->SetIsEnable(false);
	m_collisionObject->SetIsEnableAutoDelete(false);
}

void Boss::AttackCollision()
{
	
	m_attackCollisionObject = NewGO<CollisionObject>(0);
	m_attackCollisionObject->CreateSphere(m_position + m_toPlayer, Quaternion::Identity, 150.0f);
	m_attackCollisionObject->SetName("BossAttack");
}

void Boss::Hit()
{
	const auto& collisions = g_collisionObjectManager->FindCollisionObjects("Player");
	for (auto collision : collisions)
	{
		if (collision->IsHit(m_characterController) == true)
		{
			m_bossHP -= 1;
			m_flag->m_jump = true;
			m_flag->m_doubleJump = false;
		}
	}
}

void Boss::Time()
{
	m_time += g_gameTime->GetFrameDeltaTime();
}

void Boss::AttackInterval()
{
	m_attackInterval += g_gameTime->GetFrameDeltaTime();
}

void Boss::HitInterval()
{
	m_hitInterval -= g_gameTime->GetFrameDeltaTime();
}

void Boss::ToPlayer()
{
	m_toPlayer = m_player->m_position - m_position;
	m_distToPlayer = m_toPlayer.Length();
	m_toPlayer.Normalize();
}

void Boss::Dead()
{
	m_flag->m_score += 10000;
	m_flag->m_castleClearFlag = true;
	DeleteGO(this);
}

void Boss::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}