#pragma once

#define pWindowWidth									*(GLsizei*)0x00E61E58
#define pDrawBarForm				((void(__cdecl*)(float PosX, float PosY, float Width, float Height, float Arg5, int Arg6)) 0x006378A0)

typedef struct
{
	DWORD		m_dwPetType;
	DWORD       m_dwExp1;
	DWORD       m_dwExp2;
	WORD        m_wLevel;
	WORD        m_wLife;
	WORD        m_wDamageMin;
	WORD        m_wDamageMax;
	WORD        m_wAttackSpeed;
	WORD        m_wAttackSuccess;
} PET_INFO;

void InitAttackSpeed();