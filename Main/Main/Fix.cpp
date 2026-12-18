#include "stdafx.h"
#include "Fix.h"
#include "User.h"
#include "Defines.h"
#include "Object.h"
#include "Util.h"
#include "TMemory.h"

static DWORD ATTACK_RET = 0x00550A16;
static WORD CLASS = 0;
static WORD STR_SPEED = 0;
static WORD MAG_SPEED = 0;

__declspec(naked) void FixAttackSpeed()
{
	_asm
	{
		MOV EAX, DWORD PTR DS : [0x8128AC8]
			MOVZX ECX, WORD PTR DS : [EAX + 0xB]
			MOV CLASS, CX
			MOVZX ECX, WORD PTR DS : [EAX + 0x54]
			MOV STR_SPEED, CX
			MOVZX ECX, WORD PTR DS : [EAX + 0x60]
			MOV MAG_SPEED, CX
	}
	// --------------------------------------------

	gObjUser.MagickAttack = gObjUser.GetActiveSkill();

	// -> Elf
	if (CLASS == Elf || CLASS == MuseElf || CLASS == HightElf)
	{
		if (gObjUser.MagickAttack == 52 ||
			gObjUser.MagickAttack == 51 ||
			gObjUser.MagickAttack == 424 ||
			gObjUser.MagickAttack == 416)
		{
			if (STR_SPEED > 400)
			{
				STR_SPEED = 400;
			}
		}

		if (gObjUser.MagickAttack == 24 ||   //Fix Skill Triple Shot
			gObjUser.MagickAttack == 414)
		{
			if (STR_SPEED > 600)
			{
				STR_SPEED = 600;
			}
		}
	}
	// -> Magic Gladiator

	if (gObjUser.MagickAttack == 55 ||
		gObjUser.MagickAttack == 490)
	{
		if (STR_SPEED > 1368)
		{
			STR_SPEED = 1368;
		}
	}

	if (gObjUser.MagickAttack == 56 ||
		gObjUser.MagickAttack == 482)
	{
		if (STR_SPEED > 801)
		{
			STR_SPEED = 801;
		}
	}

	if (gObjUser.MagickAttack == 262 ||
		gObjUser.MagickAttack == 558 ||
		gObjUser.MagickAttack == 264 ||
		gObjUser.MagickAttack == 560)
	{
		if (STR_SPEED > 5002)
		{
			STR_SPEED = 5002;
		}
	}

	if (gObjUser.MagickAttack == 265)
	{
		if (STR_SPEED > 4502)
		{
			STR_SPEED = 4502;
		}
	}

	// --------------------------------------------
	_asm
	{
		MOVZX ECX, WORD PTR DS : [STR_SPEED]
			MOV DWORD PTR SS : [EBP - 0x28], ECX
			FILD DWORD PTR SS : [EBP - 0x28]
			FMUL QWORD PTR DS : [0x0D27C88]; FLOAT 0.0010007200189989805
			FSTP DWORD PTR SS : [EBP - 0x10]
			MOVZX EAX, WORD PTR DS : [MAG_SPEED]
			MOV DWORD PTR SS : [EBP - 0x2C], EAX
			FILD DWORD PTR SS : [EBP - 0x2C]
			FMUL QWORD PTR DS : [0x0D27C88]; FLOAT 0.0010007200189989805
			FSTP DWORD PTR SS : [EBP - 0x0C]
			MOVZX EDX, WORD PTR DS : [MAG_SPEED]
			MOV DWORD PTR SS : [EBP - 0x30], EDX
			FILD DWORD PTR SS : [EBP - 0x30]
			FMUL QWORD PTR DS : [0x0D281C0]; FLOAT 0.002000000094994903
			FSTP DWORD PTR SS : [EBP - 0x4]
			FLD DWORD PTR SS : [EBP - 0x10]

			JMP ATTACK_RET
	}
}
// --------------------------------------------------------------------------------------------   
static DWORD RETURN_attack2 = 0x0055157D;

__declspec(naked) void FixAttackSpeed2()
{
	_asm
	{
		MOVZX EDX, WORD PTR DS : [STR_SPEED]
			JMP RETURN_attack2
	}
}

PET_INFO* GetPetInfo(int pItem)
{
	PET_INFO* pPetInfo = ((PET_INFO * (__cdecl*)(int)) 0x004F9930)(pItem);
	if (pPetInfo->m_dwPetType == -1) {
		PET_INFO Petinfo;
		ZeroMemory(&Petinfo, sizeof(PET_INFO));

		Petinfo.m_dwPetType = *(WORD*)pItem == 6661;
		Petinfo.m_wLevel = 1;
		Petinfo.m_wLife = 255;
		Petinfo.m_dwExp1 = 0;
		((void(__cdecl*)(BYTE, BYTE, PET_INFO*)) 0x004F97C0)(0, 0, &Petinfo);

	}
	return pPetInfo;
}

_declspec(naked) void ItemExplanation()
{
	static DWORD jmp = 0x007E0F75;

	
	switch(pWindowWidth)
	{
	case 640:
		_asm
		{
			MOV DWORD PTR SS:[EBP-0x08],0x5A
			MOV DWORD PTR SS:[EBP-0x14],0x26
			MOV DWORD PTR SS:[EBP-0x0C],0x34
		}
		break;
	case 800:
		_asm
		{
			MOV DWORD PTR SS:[EBP-0x08],0x5A
			MOV DWORD PTR SS:[EBP-0x14],0x21
			MOV DWORD PTR SS:[EBP-0x0C],0x2F
		}
		break;
	case 1024:
		_asm
		{
			MOV DWORD PTR SS:[EBP-0x08],0x67
			MOV DWORD PTR SS:[EBP-0x14],0x1C
			MOV DWORD PTR SS:[EBP-0x0C],0x28
		}
		break;
	case 1280:
		_asm
		{
			MOV DWORD PTR SS:[EBP-0x08],0x7B
			MOV DWORD PTR SS:[EBP-0x14],0x16
			MOV DWORD PTR SS:[EBP-0x0C],0x20
		}
		break;
	default:
		_asm
		{
			MOV DWORD PTR SS:[EBP-0x08],0x7B
			MOV DWORD PTR SS:[EBP-0x14],0x16
			MOV DWORD PTR SS:[EBP-0x0C],0x20
		}
	}

	_asm
	{
		JMP jmp
	}
}

void CSErrorShadow(float PosX, float PosY, float Width, float Height, float Arg5, int Arg6)
{
	Height = 480;

	pDrawBarForm(PosX, PosY, Width, Height, Arg5, Arg6);
}

__declspec(naked) void PositionGuildMakeCreate() 
{
	static float PositionXUpdateEditGuildMark = 35.00000000000000;
	static DWORD m_UpdateEditGuildMark = 0x007D00BF;

	_asm {
		FADD DWORD PTR DS:[PositionXUpdateEditGuildMark]
		JMP[m_UpdateEditGuildMark]
	}

}

void InitAttackSpeed()
{
	SetByte((PVOID)(0x00841FDF+2),0x10D);	//(Buyer) 
	SetByte((PVOID)(0x0084F585+2),0x10D);	//(Seller)
	SetFloat(0xD477AC,0.0);
	SetByte(0x00649E24 + 3, 14);   //-> Test 1
	SetByte(0x00556C32 + 6, 2);   //-> Test 2
	SetByte(0x005C9A8D + 2, 0x05);
	SetByte(0x004D128F, 0x1D);
	SetOp((LPVOID)0x005509CE, (LPVOID)FixAttackSpeed, ASM::JMP);
	SetOp((LPVOID)0x00551573, (LPVOID)FixAttackSpeed2, ASM::JMP);
	SetCompleteHook(0xE8, 0x004F9CBD, GetPetInfo);
	SetCompleteHook(ASM::JMP, 0x007E0EE2, &ItemExplanation);
	SetCompleteHook(0xE8, 0x008240A9, &CSErrorShadow);
	SetByte((PVOID)(0x007D14E5+2),25);// NAME guild create
	SetByte((PVOID)(0x007D157D+2),30); // textura marco del los colores del guild
	SetByte((PVOID)(0x007CFEB8+3),35);//MouseX
	SetCompleteHook(0xE9, 0x007D00B9, &PositionGuildMakeCreate);
}