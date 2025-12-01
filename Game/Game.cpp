#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "BackGround.h"
#include "GameCamera.h"
#include "GrassLand.h"
#include "Castle.h"
#include "Flag.h"
#include "GameUI.h"
#include "Loading.h"
#include "SoundManager.h"

Game::Game()
{
	
}

bool Game::Start()
{
	m_flag = FindGO<Flag>("flag");

	m_player = NewGO<Player>(0, "player");

	m_gameCamera = NewGO<GameCamera>(0, "gameCamera");

	m_gameUI = NewGO<GameUI>(0, "gameUI");
		
	m_levelRender.Init("Assets/modelData/Stage/stage.tkl", [&](LevelObjectData& objData)
		{
			if (objData.EqualObjectName(L"stage") == true)
			{
				m_backGround = NewGO<BackGround>(0, "backGround");

				m_backGround->SetPosition(objData.position);
				return true;
			}
			else if (objData.EqualObjectName(L"GrassLand") == true)
			{
				m_grassLand = NewGO<GrassLand>(0, "grassLand");

				m_grassLand->SetPosition(objData.position);

				m_grassLand->SetRotation(objData.rotation);
				return true;
			}
			else if (objData.EqualObjectName(L"castle") == true)
			{
				m_castle = NewGO<Castle>(0, "castle");

				m_castle->SetPosition(objData.position);

				m_castle->SetRotation(objData.rotation);

				m_castle->SetScale(objData.scale);
				return true;
			}
			return true;
		});
	SkyCube* sky = NewGO<SkyCube>(0);
	sky->SetLuminance(0.2f);
	sky->SetPosition(g_vec3Zero);
	sky->SetScale(2000.0f);

	SoundManager* sound = FindGO<SoundManager>("soundManager");
	m_gameBGM = sound->PlayingSound(Sound::enSound_GrassLandBGM);

	g_renderingEngine->EnableTonemap();
	return true;
}

Game::~Game()
{
	DeleteGO(m_backGround);

	DeleteGO(m_castle);

	DeleteGO(m_grassLand);

	DeleteGO(m_gameUI);

	DeleteGO(m_player);

	DeleteGO(m_gameCamera);

	DeleteGO(m_gameBGM);
}

void Game::Update()
{

	if (m_flag->m_GrassLandMoveFlag == true)
	{
		if (g_pad[0]->IsTrigger(enButtonA))
		{
			MoveLoading();
			m_flag->m_loadTime = 0.0f;
		}
	}

	if (m_flag->m_CastleMoveFlag == true && m_flag->m_clearFlag == true)
	{
		if (g_pad[0]->IsTrigger(enButtonA))
		{
			MoveLoading();
			m_flag->m_loadTime = 0.0f;
		}
	}

	if (m_requestDelete == true)
	{
		DeleteGO(this);
	}

	 g_renderingEngine->DisableRaytracing();
}

void Game::MoveLoading()
{
	NewGO<Loading>(0, "loading");
	m_requestDelete = true;
}
