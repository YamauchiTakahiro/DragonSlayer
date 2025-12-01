#include "stdafx.h"
#include "GrassLand.h"
#include "Player.h"
#include "Flag.h"

GrassLand::GrassLand()
{
	m_modelRender.Init("Assets/modelData/Stage/GrassLand.tkm");

	m_player = FindGO<Player>("player");
	m_flag = FindGO<Flag>("flag");
}

GrassLand::~GrassLand()
{

}

void GrassLand::Update()
{
	Vector3 toPlayer = m_player->m_position - m_position;
	float distToPlayer = toPlayer.Length();
	if (distToPlayer <= 550)
	{
		m_flag->m_GrassLandMoveFlag = true;
	}
	else if (distToPlayer >= 551)
	{
		m_flag->m_GrassLandMoveFlag = false;
	}
	m_modelRender.Update();
}

void GrassLand::Position()
{
	m_modelRender.SetPosition(m_position);
}

void GrassLand::Rotation()
{
	m_modelRender.SetRotation(m_rotation);
}

void GrassLand::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}