#include "stdafx.h"
#include "GrassLandGame.h"
#include "Player.h"
#include "Slim.h"
#include "GameCamera.h"
#include "GrassLandStage.h"
#include "TurtleShell.h"
#include "Flag.h"
#include "GoalFlag.h"
#include "GameOver.h"
#include "UI.h"
#include "Loading.h"
#include "SoundManager.h"

GrassLandGame::GrassLandGame()
{
	
}

bool GrassLandGame::Start()
{
	m_flag = FindGO<Flag>("flag");
	m_player = NewGO<Player>(0, "player");
	m_player->SetPosition(Vector3(0.0f, 0.0f, 0.0f));
	m_levelRender.Init("Assets/modelData/GrassLand/GrassLandStage.tkl", [&](LevelObjectData& objData)
		{
			if (objData.EqualObjectName(L"GrassLand") == true)
			{
				m_grassLandStage = NewGO<GrassLandStage>(0, "grassLandStage");

				m_grassLandStage->SetPosition(objData.position);

				m_grassLandStage->SetRotation(objData.rotation);

				m_grassLandStage->SetScale(objData.scale);
				return true;
			}
			if (objData.EqualObjectName(L"Slim") == true)
			{
				auto slim = NewGO<Slim>(0, "slim");

				slim->SetPosition(objData.position);

				slim->SetRotation(objData.rotation);

				m_slims.push_back(slim);

				m_flag->m_enemyCount++;
				return true;
			}
			else if (objData.EqualObjectName(L"TurtleShell") == true)
			{
				m_turtleShell = NewGO<TurtleShell>(0, "TurtleShell");

				m_turtleShell->SetPosition(objData.position);

				m_turtleShell->SetRotation(objData.rotation);

				return true;
			}
			else if (objData.EqualObjectName(L"GoalFlag") == true)
			{
				m_goalFlag = NewGO<GoalFlag>(0, "goalFlag");

				m_goalFlag->SetPosition(objData.position);

				m_goalFlag->SetRotation(objData.rotation);

				m_goalFlag->SetScale(objData.scale);
				return true;
			}
		});

	m_gameCamera = NewGO<GameCamera>(0, "gameCamera");
	m_ui = NewGO<UI>(0, "ui");

	SoundManager* sound = FindGO<SoundManager>("soundManager");
	m_gameBGM = sound->PlayingSound(Sound::enSound_GrassLandBGM);

	g_renderingEngine->EnableTonemap();
	return true;
}

GrassLandGame::~GrassLandGame()
{
	const auto& slims = FindGOs<Slim>("slim");
	for (auto slim : slims)
	{
		DeleteGO(slim);
	}
	DeleteGO(m_grassLandStage);

	DeleteGO(m_ui);

	DeleteGO(m_turtleShell);

	DeleteGO(m_goalFlag);

	DeleteGO(m_player);

	DeleteGO(m_gameCamera);

	DeleteGO(m_gameBGM);
	if (m_playerDead == true)
	{
		DeleteGO(m_flag);
	}
}

void GrassLandGame::Update()
{
	
	if (m_flag->m_damageFlag == true)
	{
		m_flag->m_playerLife -= 1;
		m_flag->m_score = 0;
		m_flag->m_enemyCount = 0;
		m_flag->m_loadTime = 0.0f;
		m_flag->m_stageMoveFlag = true;
		g_soundEngine->ResistWaveFileBank(2, "Assets/sound/SE/gameover.wav");
		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(2);
		se->Play(false);
		se->SetVolume(3.5f);
		if (m_flag->m_playerLife != 0)
		{
			MoveLoading();
		}
		if (m_flag->m_playerLife == 0)
		{
			DeadPlayer();
		}
	}
	if (m_flag->m_timeCount <= 0.0f)
	{
		m_flag->m_playerLife -= 1;
		m_flag->m_score = 0;
		m_flag->m_enemyCount = 0;
		m_flag->m_stageMoveFlag = true;
		g_soundEngine->ResistWaveFileBank(2, "Assets/sound/SE/gameover.wav");
		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(2);
		se->Play(false);
		se->SetVolume(3.5f);
		if (m_flag->m_playerLife >= 1)
		{
			MoveLoading();
			m_flag->m_loadTime = 0.0f;
		}
		else if(m_flag->m_playerLife == 0)
		{
			DeadPlayer();
		}
	}
	if (m_player->m_position.y <= -1000)
	{
		m_flag->m_playerLife -= 1;
		m_flag->m_score = 0;
		m_flag->m_enemyCount = 0;
		m_flag->m_stageMoveFlag = true;
		m_flag->m_fallingFlag = true;
		g_soundEngine->ResistWaveFileBank(2, "Assets/sound/SE/gameover.wav");
		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(2);
		se->Play(false);
		se->SetVolume(3.5f);
		if (m_flag->m_playerLife >= 1)
		{
			MoveLoading();
			m_flag->m_loadTime = 0.0f;
		}
		else if (m_flag->m_playerLife == 0)
		{
			DeadPlayer();
		}
	}
	if (m_flag->m_enemyCount == 0)
	{
		m_flag->m_grassLandClearFlag = true;
	}
	if (m_flag->m_clearMove == true)
	{
		m_flag->m_stageMoveFlag = true;
		m_flag->m_score = 0;
		m_flag->m_timeCount = 200.0f;
		m_flag->m_loadTime = 0.0f;
		m_flag->m_clearFlag = true;
		MoveLoading();
	}

	if (m_requestDelete == true)
	{
		DeleteGO(this);
	}
}

void GrassLandGame::MoveLoading()
{
	NewGO<Loading>(0, "loading");
	m_requestDelete = true;
}

void GrassLandGame::DeadPlayer()
{
	NewGO<GameOver>(0, "gameOver");
	m_playerDead = true;
	m_requestDelete = true;
}