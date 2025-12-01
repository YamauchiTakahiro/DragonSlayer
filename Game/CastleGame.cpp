#include "stdafx.h"
#include "CastleGame.h"
#include "CastleStage.h"
#include "Player.h"
#include "GoalFlag.h"
#include "Boss.h"
#include "GameCamera.h"
#include "Flag.h"
#include "GameClear.h"
#include "UI.h"
#include "Loading.h"
#include "GameOver.h"
#include "SoundManager.h"

CastleGame::CastleGame()
{
	
}

bool CastleGame::Start()
{
	m_flag = FindGO<Flag>("flag");
	m_player = NewGO<Player>(0, "player");
	m_gameCamera = NewGO<GameCamera>(0, "gameCamera");
	m_ui = NewGO<UI>(0, "ui");
	m_levelRender.Init("Assets/modelData/Castle/castleStage.tkl", [&](LevelObjectData& objData)
		{
			if (objData.EqualObjectName(L"castle") == true)
			{
				m_castleStage = NewGO<CastleStage>(0, "castle");

				m_castleStage->SetPosition(objData.position);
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
			else if (objData.EqualObjectName(L"Boss") == true)
			{
				m_boss = NewGO<Boss>(0, "boss");

				m_boss->SetPosition(objData.position);

				m_boss->SetRotation(objData.rotation);

				m_boss->SetScale(objData.scale);
				return true;
			}
			return true;
		});
	SkyCube* sky = NewGO<SkyCube>(0);
	sky->SetLuminance(0.2f);
	sky->SetPosition(g_vec3Zero);
	sky->SetScale(2000.0f);
	sky->SetType(enSkyCubeType_Night);

	SoundManager* sound = FindGO<SoundManager>("soundManager");
	m_gameBGM = sound->PlayingSound(Sound::enSound_CastleBGM);
	g_renderingEngine->DisableTonemap();
	return true;
}

CastleGame::~CastleGame()
{
	DeleteGO(m_castleStage);

	DeleteGO(m_goalFlag);

	DeleteGO(m_boss);

	DeleteGO(m_player);

	DeleteGO(m_gameCamera);

	DeleteGO(m_gameBGM);

	DeleteGO(m_ui);
	if (m_playerDead == true || m_flag->m_gameClearFlag == true)
	{
		DeleteGO(m_flag);
	}
}

void CastleGame::Update()
{
	if (m_flag->m_damageFlag == true)
	{
		m_flag->m_playerLife -= 1;
		m_flag->m_score = 0;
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
		else if (m_flag->m_playerLife == 0)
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
	if (m_flag->m_gameClearFlag == true)
	{
		Clear();
	}
	if (m_requestDelete == true)
	{
		DeleteGO(this);
	}
}

void CastleGame::Clear()
{
	NewGO<GameClear>(0, "gameClear");
	DeleteGO(this);
}

void CastleGame::MoveLoading()
{
	NewGO<Loading>(0, "loading");
	m_requestDelete = true;
}

void CastleGame::DeadPlayer()
{
	NewGO<GameOver>(0, "gameOver");
	m_playerDead = true;
	m_requestDelete = true;
}