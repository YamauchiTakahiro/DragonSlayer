#include "stdafx.h"
#include "Castle.h"
#include "Player.h"
#include "Flag.h"

Castle::Castle()
{
	m_modelRender.Init("Assets/modelData/Stage/castle.tkm");

	m_player = FindGO<Player>("player");
	m_flag = FindGO<Flag>("flag");
}

Castle::~Castle()
{

}

void Castle::Update()
{
	Vector3 toPlayer = m_player->m_position - m_position;
	float distToPlayer = toPlayer.Length();
	if (distToPlayer <= 200)
	{
		m_flag->m_CastleMoveFlag = true;
	}
	else if (distToPlayer >= 201)
	{
		m_flag->m_CastleMoveFlag = false;
	}
	Position();
	Rotation();
	m_modelRender.Update();
}

void Castle::Position()
{
	m_modelRender.SetPosition(m_position);
}

void Castle::Rotation()
{
	m_rotation.AddRotationDegY(1.0f);

	m_modelRender.SetRotation(m_rotation);
}

void Castle::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}