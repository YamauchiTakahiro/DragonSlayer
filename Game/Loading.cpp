#include "stdafx.h"
#include "Loading.h"
#include "Game.h"
#include "GrassLandGame.h"
#include "CastleGame.h"
#include "Flag.h"

Loading::Loading()
{
	m_flag = FindGO<Flag>("flag");
	m_spriteRender.Init("Assets/sprite/Loading.DDS", 1920.0f, 1080.0f);	
}

Loading::~Loading()
{
}

void Loading::Update()
{
	TimeCount();
	if (m_flag->m_grassLandClearFlag == true && m_flag->m_loadTime >= 5.0f || m_flag->m_damageFlag == true && m_flag->m_loadTime >= 5.0f || m_flag->m_timeCount == 0.0f && m_flag->m_loadTime >= 5.0f)
	{
		m_flag->m_grassLandClearFlag = false;
		m_flag->m_castleClearFlag = false;
		m_flag->m_damageFlag = false;
		m_flag->m_timeCount = 50.0f;
		MoveGame();
	}
	if (m_flag->m_GrassLandMoveFlag == true && m_flag->m_loadTime >= 5.0f)
	{
		m_flag->m_clearMove = false;
		m_flag->m_GrassLandMoveFlag = false;
		m_flag->m_CastleMoveFlag = false;
		m_flag->m_timeCount = 50.0f;
		MoveGrassLand();
	}
	if (m_flag->m_CastleMoveFlag == true && m_flag->m_clearFlag == true && m_flag->m_loadTime >= 5.0f)
	{
		m_flag->m_GrassLandMoveFlag = false;
		m_flag->m_CastleMoveFlag = false;
		m_flag->m_timeCount = 50.0f;
		MoveCastle();
	}
	if (m_requestDelete == true)
	{
		DeleteGO(this);
	}
}

void Loading::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);
}

void Loading::MoveGame()
{
	NewGO<Game>(0, "game");
	m_requestDelete = true;
}

void Loading::MoveGrassLand()
{
	NewGO<GrassLandGame>(0, "grassLandGame");
	m_requestDelete = true;
}

void Loading::MoveCastle()
{
	NewGO<CastleGame>(0, "castleGame");
	m_requestDelete = true;
}

void Loading::TimeCount()
{
	m_flag->m_loadTime += g_gameTime->GetFrameDeltaTime();
}