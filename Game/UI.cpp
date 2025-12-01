#include "stdafx.h"
#include "UI.h"
#include "Flag.h"

UI::UI()
{
	m_flag = FindGO<Flag>("flag");
}

UI::~UI()
{
}

void UI::Update()
{
	Time();
	Coin();
	Life();
	Score();
}

void UI::Time()
{
	m_flag->m_timeCount -= g_gameTime->GetFrameDeltaTime();
	wchar_t be[129];
	m_timeCountUI.SetPosition(720.0f, 500.0f, 0.0f);
	m_timeCountUI.SetColor(g_vec4White);
	float TimeCount = m_flag->m_timeCount;
	swprintf(be, 129, L"Time:%.2f", TimeCount);
	m_timeCountUI.SetScale(1.2f);
	m_timeCountUI.SetText(be);
}

void UI::Coin()
{
	wchar_t be[129];
	m_coinCount.SetPosition(-896.0f, 400.0f, 0.0f);
	m_coinCount.SetColor(g_vec4White);
	int CoinCount = m_flag->m_coinCount;
	swprintf(be, 129, L"CoinCount:%d", CoinCount);
	m_coinCount.SetScale(1.2f);
	m_coinCount.SetText(be);
}

void UI::Life()
{
	wchar_t be[129];
	m_life.SetPosition(-896.0f, 450.0f, 0.0f);
	m_life.SetColor(g_vec4White);
	float PlayerLife = m_flag->m_playerLife;
	swprintf(be, 129, L"PlayerLife:%.0f", PlayerLife);
	m_life.SetScale(1.2f);
	m_life.SetText(be);
}

void UI::Score()
{
	wchar_t be[129];
	m_scoreCount.SetPosition(650.0f, 450.0f, 0.0f);
	m_scoreCount.SetColor(g_vec4White);
	int ScoreCount = m_flag->m_score;
	swprintf(be, 129, L"Score:%d", ScoreCount);
	m_scoreCount.SetScale(1.2f);
	m_scoreCount.SetText(be);
}

void UI::Render(RenderContext& rc)
{
	m_timeCountUI.Draw(rc);
	m_coinCount.Draw(rc);
	m_life.Draw(rc);
	m_scoreCount.Draw(rc);
}