#include "stdafx.h"
#include "GameUI.h"
#include "Flag.h"

GameUI::GameUI()
{
	m_flag = FindGO<Flag>("flag");
}

GameUI::~GameUI()
{
}

void GameUI::Update()
{
	Coin();
	Life();
	StageMove();
}

void GameUI::Coin()
{
	wchar_t be[129];
	m_coinCount.SetPosition(-896.0f, 400.0f, 0.0f);
	m_coinCount.SetColor(g_vec4White);
	int CoinCount = m_flag->m_coinCount;
	swprintf(be, 129, L"CoinCount:%d", CoinCount);
	m_coinCount.SetScale(1.2f);
	m_coinCount.SetText(be);
}

void GameUI::Life()
{
	wchar_t be[129];
	m_life.SetPosition(-896.0f, 450.0f, 0.0f);
	m_life.SetColor(g_vec4White);
	float PlayerLife = m_flag->m_playerLife;
	swprintf(be, 129, L"PlayerLife:%.0f", PlayerLife);
	m_life.SetScale(1.2f);
	m_life.SetText(be);
}

void GameUI::StageMove()
{
	wchar_t be[129];
	if (m_flag->m_GrassLandMoveFlag == true || m_flag->m_CastleMoveFlag == true)
	{
		
	}
}

void GameUI::Render(RenderContext& rc)
{
	m_coinCount.Draw(rc);
	m_life.Draw(rc);
}

