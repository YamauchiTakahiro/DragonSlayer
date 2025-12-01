#include "stdafx.h"
#include "GoalFlag.h"
#include "Flag.h"

GoalFlag::GoalFlag()
{
	m_modelRender.Init("Assets/modelData/GrassLand/GoalFlag.tkm");
	m_flag = FindGO<Flag>("flag");
	OnCollision();
}

GoalFlag::~GoalFlag()
{
	DeleteGO(m_collisionObject);
}

void GoalFlag::Update()
{
	m_collisionObject->SetPosition(m_position);
	m_collisionObject->Update();
	Hit();
	m_modelRender.Update();
}

void GoalFlag::OnCollision()
{
	m_collisionObject = NewGO<CollisionObject>(0);
	m_collisionObject->CreateCapsule(m_position, m_rotation, 100.0f, 300.0f);
	m_collisionObject->SetName("GoalFlag");
	m_collisionObject->SetIsEnableAutoDelete(false);
}

void GoalFlag::Hit()
{
	const auto collisions = g_collisionObjectManager->FindCollisionObjects("Player");
	for (auto collision : collisions)
	{
		if (collision->IsHit(m_collisionObject) == true)
		{
			if (m_flag->m_grassLandClearFlag == true) 
			{
				m_flag->m_clearMove = true;
			}
			else if (m_flag->m_castleClearFlag == true)
			{
				m_flag->m_gameClearFlag = true;
			}
		}
	}
}

void GoalFlag::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}