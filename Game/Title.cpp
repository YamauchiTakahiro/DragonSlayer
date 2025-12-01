#include "stdafx.h"
#include "Title.h"
#include "Flag.h"
#include "Game.h"

Title::Title()
{
	m_spriteRender.Init("Assets/sprite/title.dds", 1920.f, 1080.0f);
}

Title::~Title()
{
}

void Title::Update()
{
	if (g_pad[0]->IsTrigger(enButtonStart))
	{
		NewGO<Flag>(0, "flag");
		NewGO<Game>(0, "game");
		DeleteGO(this);
	}
	m_spriteRender.Update();
}

void Title::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);
}