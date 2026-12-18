#include "StdAfx.h"
#if (WINDOWS_QUEST == 1)
#include "WindowsQuest.h"
#include "user.h"
#include "GameMain.h"
#include "DSProtocol.h"
#include "Path.h"
#include "Log.h"
#include "MemScript.h"
#include "Util.h"
#include "ItemManager.h"
#include "Item.h"
#include "Map.h"
#include "Monster.h"
#include "ItemOptionRate.h"
#include "Notice.h"
#include "CommandManager.h"
#include "CashShop.h"
#include "ObjectManager.h"
#include "Party.h"
#include "User.h"


bool CheckOptionItem(int Item1, int Item2, int iType)
{
	if (iType)
	{
		if (Item1 == Item2)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else
	{
		if (Item1 && Item2)
		{
			return true;
		}
		else if (!Item1 && !Item2)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}
// ----------------------------------------------------------------------------------------------

WinQuestSystem gWinQuestSystem;
// ----------------------------------------------------------------------------------------------

WinQuestSystem::WinQuestSystem()
{
	this->Init();
}
// ----------------------------------------------------------------------------------------------

WinQuestSystem::~WinQuestSystem()
{
	// ----
}
// ----------------------------------------------------------------------------------------------

void WinQuestSystem::Init()
{
	ZeroMemory(&this->ewdata, sizeof(this->ewdata));

	this->Enable = true;
	this->NPC_Class = 0;
	this->NPC_Map = 0;
	this->NPC_X = 0;
	this->NPC_Y = 0;
	this->iDropLoaded = 0;
}
// ----------------------------------------------------------------------------------------------

void WinQuestSystem::Load()
{
	this->Init();

	this->Read(gPath.GetFullPath("Custom\\WinQuest\\CreationQuestSystem.ini"));
	this->ReadQuest(0, gPath.GetFullPath("Custom\\WinQuest\\CreationQuestData_1.ini"));
	this->ReadQuest(1, gPath.GetFullPath("Custom\\WinQuest\\CreationQuestData_2.ini"));
	this->ReadDrop(gPath.GetFullPath("Custom\\WinQuest\\CreationQuestDrop.ini"));
}
// ----------------------------------------------------------------------------------------------

void WinQuestSystem::Read(char* File)
{
	this->Enable = GetPrivateProfileInt("Common", "Enable", 1, File);
	this->NPC_Class = GetPrivateProfileInt("Common", "NPC_Class", 0, File);
	this->NPC_Map = GetPrivateProfileInt("Common", "NPC_Map", 0, File);
	this->NPC_X = GetPrivateProfileInt("Common", "NPC_X", 0, File);
	this->NPC_Y = GetPrivateProfileInt("Common", "NPC_Y", 0, File);
}
// ----------------------------------------------------------------------------------------------

void WinQuestSystem::ReadQuest(int a, char* File)
{
	CMemScript* lpMemScript = new CMemScript;

	if (lpMemScript == 0)
	{
		printf(MEM_SCRIPT_ALLOC_ERROR, File);
		return;
	}

	if (lpMemScript->SetBuffer(File) == 0)
	{
		printf(lpMemScript->GetLastError());
		delete lpMemScript;
		return;
	}

	try
	{
		int n = 0;

		while (true)
		{
			if (lpMemScript->GetToken() == TOKEN_END)
			{
				break;
			}

			if (strcmp("end", lpMemScript->GetString()) == 0)
			{
				break;
			}

			this->ewdata[a][n].NeedLevel = lpMemScript->GetNumber();
			this->ewdata[a][n].NeedReset = lpMemScript->GetAsNumber();
			this->ewdata[a][n].NeedGrand = lpMemScript->GetAsNumber();
			strncpy(this->ewdata[a][n].NameQuest, lpMemScript->GetAsString(), 25);

			for (int m = 0; m < EW_MAX_MISSION; m++)
			{
				this->ewdata[a][n].MissionType[m] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].MissionID[m] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].MissionIndex[m] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].MissionLevel[m] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].MissionLuck[m] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].MissionOpt[m] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].MissionExl[m] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].MissionProcent[m] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].MissionCount[m] = lpMemScript->GetAsNumber();
			}

			for (int r = 0; r < EW_MAX_REWARD; r++)
			{
				this->ewdata[a][n].RewardType[r] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].RewardItemType[r] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].RewardItemIndex[r] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].RewardItemLevel[r] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].RewardItemLuck[r] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].RewardItemOpt[r] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].RewardItemExl[r] = lpMemScript->GetAsNumber();
				this->ewdata[a][n].RewardCount[r] = lpMemScript->GetAsNumber();
			}

			n++;
		}

		this->iLoaded[a] = n;
	}
	catch (...)
	{
		printf(lpMemScript->GetLastError());
	}

	gLog.AddLog(1, "[WinQuestSystem][ReadQuestEx] Item loaded from list");

	delete lpMemScript;
}
// ----------------------------------------------------------------------------------------------

void WinQuestSystem::ReadDrop(char* File)
{
	CMemScript* lpMemScript = new CMemScript;

	if (lpMemScript == 0)
	{
		printf(MEM_SCRIPT_ALLOC_ERROR, File);
		return;
	}

	if (lpMemScript->SetBuffer(File) == 0)
	{
		printf(lpMemScript->GetLastError());
		delete lpMemScript;
		return;
	}

	try
	{
		while (true)
		{
			if (lpMemScript->GetToken() == TOKEN_END)
			{
				break;
			}

			if (strcmp("end", lpMemScript->GetString()) == 0)
			{
				break;
			}

			this->m_Drop[this->iDropLoaded].iAct = lpMemScript->GetNumber();
			this->m_Drop[this->iDropLoaded].iNeedQuest = lpMemScript->GetAsNumber();
			this->m_Drop[this->iDropLoaded].ItemType = lpMemScript->GetAsNumber();
			this->m_Drop[this->iDropLoaded].ItemIndex = lpMemScript->GetAsNumber();
			this->m_Drop[this->iDropLoaded].ItemMinLevel = lpMemScript->GetAsNumber();
			this->m_Drop[this->iDropLoaded].ItemMaxLevel = lpMemScript->GetAsNumber();
			this->m_Drop[this->iDropLoaded].ItemMaxOption = lpMemScript->GetAsNumber();
			this->m_Drop[this->iDropLoaded].ItemLuck = lpMemScript->GetAsNumber();
			this->m_Drop[this->iDropLoaded].ItemSkill = lpMemScript->GetAsNumber();
			this->m_Drop[this->iDropLoaded].ItemExcellent = lpMemScript->GetAsNumber();
			this->m_Drop[this->iDropLoaded].ItemDur = lpMemScript->GetAsNumber();
			this->m_Drop[this->iDropLoaded].ItemDropRate = lpMemScript->GetAsNumber();
			this->m_Drop[this->iDropLoaded].MonsterMinLevel = lpMemScript->GetAsNumber();
			this->m_Drop[this->iDropLoaded].MonsterMaxLevel = lpMemScript->GetAsNumber();
			this->m_Drop[this->iDropLoaded].MonsterMap = lpMemScript->GetAsNumber();

		}
	}
	catch (...)
	{
		printf(lpMemScript->GetLastError());
	}

	gLog.AddLog(1, "[WinQuestSystem][ReadDrop]Item loaded from list");

	delete lpMemScript;
}
// ----------------------------------------------------------------------------------------------

bool WinQuestSystem::Dialog(int aIndex, int aNpcIndex)
{
	if (!this->Enable)
	{
		return false;
	}

	if (!gObjIsConnectedEx(aIndex))
	{
		return false;
	}

	LPOBJ lpUser = &gObj[aIndex];
	LPOBJ lpNpc = &gObj[aNpcIndex];

	if (lpNpc->Class == this->NPC_Class
		&& lpNpc->Map == this->NPC_Map
		&& lpNpc->X == this->NPC_X
		&& lpNpc->Y == this->NPC_Y)
	{
		this->GC_OpenWindow(aIndex);
		return true;
	}
	// ----
	return false;
}
//// ----------------------------------------------------------------------------------------------
void WinQuestSystem::GC_MainInfo(int aIndex, bool isOpenWindow)
{
	LPOBJ lpUser = &gObj[aIndex];

	int n = 0;

	GC_MainPacket pReq;
	pReq.h.set(0xFB, 0x14, sizeof(pReq));

	pReq.isOpenWindow = isOpenWindow;

	for (int a = 0; a < EW_MAX_ACT; a++)
	{
		bool sb_accept = true;
		bool sb_done = true;

		bool sb_level = true;
		bool sb_reset = true;
		bool sb_grand = true;

		bool b_mission[EW_MAX_MISSION];

		for (int i = 0; i < EW_MAX_MISSION; i++)
		{
			b_mission[i] = true;
		}

		n = lpUser->WQuestNum[a];

		if (n >= this->iLoaded[a])
		{
			pReq.xQuest[a].b_End = true;
		}
		else
		{
			pReq.xQuest[a].b_End = false;
		}
		// -> user send
		strncpy(pReq.xQuest[a].NameQuest, this->ewdata[a][n].NameQuest, 25);
		pReq.xQuest[a].Start = lpUser->WQuestStart[a];
		pReq.xQuest[a].Number = lpUser->WQuestNum[a];

		for (int m = 0; m < EW_MAX_MISSION; m++)
		{
			if (this->ewdata[a][n].MissionType[m] == Searching)
			{
				pReq.xQuest[a].Count[m] = this->SearchItem(aIndex, a, m);
			}
			else
			{
				if (lpUser->WQuestCount[a][m] > this->ewdata[a][n].MissionCount[m])
				{
					lpUser->WQuestCount[a][m] = this->ewdata[a][n].MissionCount[m];
				}

				pReq.xQuest[a].Count[m] = lpUser->WQuestCount[a][m];
			}
		}
		// -> need send
		if (this->ewdata[a][n].NeedLevel > lpUser->Level)
		{
			sb_level = false;
		}

		pReq.xQuest[a].NeedLevel = this->ewdata[a][n].NeedLevel;

		if (this->ewdata[a][n].NeedReset > lpUser->Reset)
		{
			sb_reset = false;
		}

		pReq.xQuest[a].NeedReset = this->ewdata[a][n].NeedReset;

		if (this->ewdata[a][n].NeedGrand > lpUser->MasterReset)
		{
			sb_grand = false;
		}
		pReq.xQuest[a].NeedGrand = this->ewdata[a][n].NeedGrand;
		// -> mission send
		for (int m = 0; m < EW_MAX_MISSION; m++)
		{
			if (this->ewdata[a][n].MissionType[m] == Hunting || this->ewdata[a][n].MissionType[m] == Droping)
			{
				if (this->ewdata[a][n].MissionCount[m] > lpUser->WQuestCount[a][m])
				{
					b_mission[m] = false;
					sb_done = false;
				}
			}
			else if (this->ewdata[a][n].MissionType[m] == Searching)
			{
				if (!this->SearchItem(aIndex, a, m))
				{
					b_mission[m] = false;
					sb_done = false;
				}
			}
			pReq.xQuest[a].b_Mission[m] = b_mission[m];

			pReq.xQuest[a].MissionType[m] = this->ewdata[a][n].MissionType[m];
			pReq.xQuest[a].MissionID[m] = this->ewdata[a][n].MissionID[m];
			pReq.xQuest[a].MissionIndex[m] = this->ewdata[a][n].MissionIndex[m];
			pReq.xQuest[a].MissionLevel[m] = this->ewdata[a][n].MissionLevel[m];
			pReq.xQuest[a].MissionLuck[m] = this->ewdata[a][n].MissionLuck[m];
			pReq.xQuest[a].MissionOpt[m] = this->ewdata[a][n].MissionOpt[m];
			pReq.xQuest[a].MissionExl[m] = this->ewdata[a][n].MissionExl[m];
			pReq.xQuest[a].MissionCount[m] = this->ewdata[a][n].MissionCount[m];
			pReq.xQuest[a].MissionProcent[m] = this->ewdata[a][n].MissionProcent[m];
		}
		// -> reward send
		for (int r = 0; r < EW_MAX_REWARD; r++)
		{
			pReq.xQuest[a].RewardType[r] = this->ewdata[a][n].RewardType[r];
			pReq.xQuest[a].RewardCount[r] = this->ewdata[a][n].RewardCount[r];
			pReq.xQuest[a].RewardItemType[r] = this->ewdata[a][n].RewardItemType[r];
			pReq.xQuest[a].RewardItemIndex[r] = this->ewdata[a][n].RewardItemIndex[r];
			pReq.xQuest[a].RewardItemLevel[r] = this->ewdata[a][n].RewardItemLevel[r];
			pReq.xQuest[a].RewardItemLuck[r] = this->ewdata[a][n].RewardItemLuck[r];
			pReq.xQuest[a].RewardItemOpt[r] = this->ewdata[a][n].RewardItemOpt[r];
			pReq.xQuest[a].RewardItemExl[r] = this->ewdata[a][n].RewardItemExl[r];
		}

		if (lpUser->WQuestStart[a] == FALSE)
		{
			if (sb_level == false || sb_reset == false || sb_grand == false)
			{
				sb_accept = false;
			}
		}

		pReq.xQuest[a].b_done = sb_done;
		pReq.xQuest[a].b_accept = sb_accept;

		pReq.xQuest[a].b_Level = sb_level;
		pReq.xQuest[a].b_Reset = sb_reset;
		pReq.xQuest[a].b_Grand = sb_grand;
	}

	DataSend(aIndex, (LPBYTE)& pReq, sizeof(pReq));
}
//// ----------------------------------------------------------------------------------------------
//
void WinQuestSystem::GC_OpenWindow(int aIndex)
{
	if (!gObjIsConnectedEx(aIndex))
	{
		return;
	}

	this->GC_MainInfo(aIndex, true);

}
//// ----------------------------------------------------------------------------------------------
//
void WinQuestSystem::GC_MiniInfo(int aIndex)
{
	LPOBJ lpUser = &gObj[aIndex];

	GC_WinMiniInfo pReq = { 0 };

	pReq.h.set(0xFB, 0x13, sizeof(pReq));

	int n = 0;

	for (int a = 0; a < EW_MAX_ACT; a++)
	{
		n = lpUser->WQuestNum[a];
		strncpy(pReq.xQuest[a].NameQuest, this->ewdata[a][n].NameQuest, 25);
		pReq.xQuest[a].Start = lpUser->WQuestStart[a];

		for (int m = 0; m < EW_MAX_MISSION; m++)
		{
			if (this->ewdata[a][n].MissionType[m] == Hunting || this->ewdata[a][n].MissionType[m] == Droping)
			{
				pReq.xQuest[a].WQuestCount[m] = lpUser->WQuestCount[a][m];
			}
			else if (this->ewdata[a][n].MissionType[m] == Searching)
			{
				pReq.xQuest[a].WQuestCount[m] = this->SearchItem(aIndex, a, m);
			}

			pReq.xQuest[a].MissionType[m] = this->ewdata[a][n].MissionType[m];
			pReq.xQuest[a].MissionID[m] = this->ewdata[a][n].MissionID[m];
			pReq.xQuest[a].MissionIndex[m] = this->ewdata[a][n].MissionIndex[m];
			pReq.xQuest[a].MissionLevel[m] = this->ewdata[a][n].MissionLevel[m];
			pReq.xQuest[a].MissionLuck[m] = this->ewdata[a][n].MissionLuck[m];
			pReq.xQuest[a].MissionOpt[m] = this->ewdata[a][n].MissionOpt[m];
			pReq.xQuest[a].MissionExl[m] = this->ewdata[a][n].MissionExl[m];
			pReq.xQuest[a].MissionCount[m] = this->ewdata[a][n].MissionCount[m];
		}
	}

	DataSend(aIndex, (LPBYTE)& pReq, sizeof(pReq));
}
//// ----------------------------------------------------------------------------------------------
//
void WinQuestSystem::GC_MiniInfoEx(int aIndex, int a, int m)
{
	if (!gObjIsConnectedEx(aIndex))
	{
		return;
	}

	GC_WinMiniInfox exSend = { 0 };
	exSend.h.set(0xFB, 0x10, sizeof(exSend));

	exSend.a = a;
	exSend.m = m;

	DataSend(aIndex, (LPBYTE)& exSend, exSend.h.size);
}
//// ----------------------------------------------------------------------------------------------
//
void WinQuestSystem::CG_AcceptQuest(int aIndex, CG_Accept_Done* aRecv)
{
	if (!gObjIsConnectedEx(aIndex))
	{
		return;
	}

	if (aRecv->Result != 0 && aRecv->Result != 1 && aRecv->Result != 2)
	{
		return;
	}

	LPOBJ lpUser = &gObj[aIndex];

	int a = aRecv->Result;
	int n = lpUser->WQuestNum[a];

	if (!lpUser->WQuestStart[a])
	{
		if (this->ewdata[a][n].NeedLevel > lpUser->Level ||
			this->ewdata[a][n].NeedReset > lpUser->Reset ||
			this->ewdata[a][n].NeedGrand > lpUser->MasterReset)
		{
			gLog.AddLog(2, "[WinQuestSystem] Error CG_AcceptQuest Result");
			return;
		}

		lpUser->WQuestStart[a] = true;

		this->GC_Start(aIndex, a, true);
	}
	else
	{
		this->RewardQuest(aIndex, a);
	}
}
//// ----------------------------------------------------------------------------------------------
//
void WinQuestSystem::GC_Start(int aIndex, int a, int s)
{
	GC_WinStart pReq = { 0 };
	pReq.h.set(0xFB, 0x11, sizeof(pReq));
	pReq.Act = a;
	pReq.Start = s;
	DataSend(aIndex, (LPBYTE)& pReq, pReq.h.size);

}
//// ----------------------------------------------------------------------------------------------
//

bool WinQuestSystem::MonsterKiller(int aIndexMonster, int aIndexUser)
{
	bool Result = false;

	if (!this->Enable)
	{
		return Result;
	}


	LPOBJ mainObj = &gObj[aIndexUser];
	LPOBJ monsterObj = &gObj[aIndexMonster];
	PARTY_INFO* lpParty = &gParty.m_PartyInfo[mainObj->PartyNumber];

	if (OBJECT_RANGE(mainObj->PartyNumber) != 0) //if user in party
	{
		for (int j = 0; j < MAX_PARTY_USER; j++)
		{
			LPOBJ lpTarget = &gObj[gParty.m_PartyInfo[mainObj->PartyNumber].Index[j]];

			if (OBJECT_RANGE(lpTarget->Index) != 0)
			{
				if (monsterObj->Map == mainObj->Map && gObjCalcDistance(monsterObj, &gObj[lpParty->Index[j]]) < MAX_PARTY_DISTANCE)
				{
					bool res = this->MonsterKill(aIndexMonster, lpTarget->Index);
					if (res == true)
					{
						Result = res;
					}
				}
				else
				{
					Result = false;
				}
			}

		}
	}

	else
	{
		Result = this->MonsterKill(aIndexMonster, aIndexUser);
	}


#if(EW_NEW_DROP==TRUE)
	if (this->NewDrop(aIndexUser, aIndexMonster))
	{
		Result = true;
	}
#endif

	return Result;
}

bool WinQuestSystem::MonsterKill(int aIndexMonster, int aIndexUser)
{
	bool Result = false;

	if (!this->Enable)
	{
		return Result;
	}

	LPOBJ lpUser = &gObj[aIndexUser];
	LPOBJ lpMonster = &gObj[aIndexMonster];

	int n = 0;

	for (int a = 0; a < EW_MAX_ACT; a++)
	{
		n = lpUser->WQuestNum[a];

		if (lpUser->WQuestStart[a] == TRUE)
		{
			for (int m = 0; m < EW_MAX_MISSION; m++)
			{
				// -> Monster Mission
				if (this->ewdata[a][n].MissionType[m] == Hunting)
				{
					if (this->ewdata[a][n].MissionCount[m] > lpUser->WQuestCount[a][m])
					{
						if (this->ewdata[a][n].MissionLuck[m] == lpMonster->Map || this->ewdata[a][n].MissionLuck[m] == -1)
						{
							if (this->ewdata[a][n].MissionID[m] == lpMonster->Class)
							{
								lpUser->WQuestCount[a][m]++;
								this->GC_MiniInfoEx(aIndexUser, a, m);
							}
							else if (this->ewdata[a][n].MissionID[m] == -1)
							{
								if (lpMonster->Level >= this->ewdata[a][n].MissionOpt[m] && lpMonster->Level <= this->ewdata[a][n].MissionExl[m])
								{
									lpUser->WQuestCount[a][m]++;
									this->GC_MiniInfoEx(aIndexUser, a, m);
								}
							}
						}
					}
				}
				// -> Drop Mission
				if (this->ewdata[a][n].MissionType[m] == Droping)
				{
					if (this->ewdata[a][n].MissionCount[m] > lpUser->WQuestCount[a][m])
					{
						if (this->ewdata[a][n].MissionLuck[m] == lpMonster->Map || this->ewdata[a][n].MissionLuck[m] == -1)
						{
							if (lpMonster->Level >= this->ewdata[a][n].MissionOpt[m] && lpMonster->Level <= this->ewdata[a][n].MissionExl[m])
							{
								if ((rand() % 100) < this->ewdata[a][n].MissionProcent[m])
								{
									int ItemType = GET_ITEM(this->ewdata[a][n].MissionID[m], this->ewdata[a][n].MissionIndex[m]);
									GDCreateItemSend(aIndexUser, lpMonster->Map, (BYTE)lpMonster->X, (BYTE)lpMonster->Y, ItemType, 0, 0, 0, 0, 0, aIndexUser, 0, 0, 0, 0, 0, 0xFF, 0);
									Result = true;
								}
							}
						}
					}
				}
			}
		}
	}

#if(EW_NEW_DROP==TRUE)
	if (this->NewDrop(aIndexUser, aIndexMonster))
	{
		Result = true;
	}
#endif

	return Result;
}
//// ----------------------------------------------------------------------------------------------
//
int WinQuestSystem::PickUpItem(int aIndex, int ItemType)
{
	if (!this->Enable)
	{
		return 0;
	}

	int n = 0;
	LPOBJ lpUser = &gObj[aIndex];

	for (int a = 0; a < EW_MAX_ACT; a++)
	{
		n = lpUser->WQuestNum[a];

		if (lpUser->WQuestStart[a] == TRUE)
		{
			for (int m = 0; m < EW_MAX_MISSION; m++)
			{
				if (this->ewdata[a][n].MissionType[m] == Droping &&
					GET_ITEM(this->ewdata[a][n].MissionID[m], this->ewdata[a][n].MissionIndex[m]) == ItemType)
				{
					if (this->ewdata[a][n].MissionCount[m] > lpUser->WQuestCount[a][m])
					{
						lpUser->WQuestCount[a][m]++;
						this->GC_MiniInfoEx(aIndex, a, m);
						return 1;
					}
					else if (lpUser->WQuestCount[a][m] >= this->ewdata[a][n].MissionCount[m])
					{
						return 2;
					}
				}
			}
		}
	}

	return 0;
}
//// ----------------------------------------------------------------------------------------------
//
bool WinQuestSystem::SearchItem(int aIndex, int a, int m)
{
	int ItemOK;
	int Qtd;

	LPOBJ lpUser = &gObj[aIndex];

	int n = lpUser->WQuestNum[a];

		ItemOK = 0;
		Qtd = 0;

		if (this->ewdata[a][n].MissionID[m] >= 0 && this->ewdata[a][n].MissionIndex[m] >= 0)
		{
			for (int x = 12; x < INVENTORY_MAIN_SIZE; x++)
			{
				if (lpUser->Inventory[x].IsItem() == TRUE)
				{
					if (lpUser->Inventory[x].m_Index == GET_ITEM(this->ewdata[a][n].MissionID[m], this->ewdata[a][n].MissionIndex[m]))
					{
						ItemOK = 0;
						if (this->ewdata[a][n].MissionLevel[m] >= 0)
						{
							if (lpUser->Inventory[x].m_Level == this->ewdata[a][n].MissionLevel[m])
							{
								ItemOK++;
							}
						}
						else
						{
							ItemOK++;
						}

						if (this->ewdata[a][n].MissionLuck[m] >= 0)
						{
							if (lpUser->Inventory[x].m_Option2 == this->ewdata[a][n].MissionLuck[m])
							{
								ItemOK++;
							}
						}
						else
						{
							ItemOK++;
						}

						if (this->ewdata[a][n].MissionOpt[m] >= 0)
						{
							if (lpUser->Inventory[x].m_Option1 == this->ewdata[a][n].MissionOpt[m])
							{
								ItemOK++;
							}
						}
						else
						{
							ItemOK++;
						}

						if (this->ewdata[a][n].MissionExl[m] >= 0)
						{
							if (lpUser->Inventory[x].m_Option1 == this->ewdata[a][n].MissionExl[m])
							{
								ItemOK++;
							}
						}
						else
						{
							ItemOK++;
						}

						if (ItemOK >= 3)
						{
							Qtd++;
						}
					}
				}
			}

			if (Qtd < this->ewdata[a][n].MissionCount[m])
			{
				char text[100];
				char level[10];
				wsprintf(level, "+%d", this->ewdata[a][n].MissionLevel[m]);

				return 0;
			}
		}

	
	return 1;
}
//// ----------------------------------------------------------------------------------------------
//
void WinQuestSystem::DeleteItem(int aIndex, int a, int m)
{
	LPOBJ lpUser = &gObj[aIndex];

	int n = lpUser->WQuestNum[a];

	short iType = GET_ITEM(this->ewdata[a][n].MissionID[m], this->ewdata[a][n].MissionIndex[m]);
	short iLevel = this->ewdata[a][n].MissionLevel[m];
	short iLuck = this->ewdata[a][n].MissionLuck[m];
	short iOpt = this->ewdata[a][n].MissionOpt[m];
	short iExl = this->ewdata[a][n].MissionExl[m];
	short iQtd = this->ewdata[a][n].MissionCount[m];

	int ItemOK;
	int QtdRemove;

	if (iQtd > 0)
	{
		if (this->ewdata[a][n].MissionID[m] >= 0 && this->ewdata[a][n].MissionIndex[m] >= 0)
		{
			QtdRemove = 0;

			for (int x = 12; x < INVENTORY_MAIN_SIZE; x++)
			{
				if (lpUser->Inventory[x].IsItem() == TRUE)
				{
					if (lpUser->Inventory[x].m_Index == GET_ITEM(this->ewdata[a][n].MissionID[m], this->ewdata[a][n].MissionIndex[m]))
					{
						ItemOK = 0;

						if (iLevel >= 0)
						{
							if (lpUser->Inventory[x].m_Level == iLevel)
							{
								ItemOK++;
							}
						}
						else
						{
							ItemOK++;
						}

						if (iLuck >= 0)
						{
							if (lpUser->Inventory[x].m_Option2 == iLuck)
							{
								ItemOK++;
							}
						}
						else
						{
							ItemOK++;
						}

						if (iOpt >= 0)
						{
							if (lpUser->Inventory[x].m_Option3 == iOpt)
							{
								ItemOK++;
							}
						}
						else
						{
							ItemOK++;
						}

						if (iExl >= 0)
						{
							if (lpUser->Inventory[x].m_NewOption == iExl)
							{
								ItemOK++;
							}
						}
						else
						{
							ItemOK++;
						}

						if (ItemOK >= 3)
						{
							gItemManager.InventoryDelItem(lpUser->Index, x);
							gItemManager.GCItemDeleteSend(lpUser->Index, x, 1);

							QtdRemove++;

							if (QtdRemove >= iQtd)
							{
								break;
							}
						}
					}
				}
			}
		}
	}
}
//// ----------------------------------------------------------------------------------------------
//
bool WinQuestSystem::CheckMission(int aIndex, int a)
{
	LPOBJ lpUser = &gObj[aIndex];

	int n = lpUser->WQuestNum[a];

	for (int m = 0; m < EW_MAX_MISSION; m++)
	{
		if (this->ewdata[a][n].MissionType[m] == Hunting || this->ewdata[a][n].MissionType[m] == Droping)
		{
			if (this->ewdata[a][n].MissionCount[m] > lpUser->WQuestCount[a][m])
			{
				return false;
			}
		}
		else if (this->ewdata[a][n].MissionType[m] == Searching)
		{
			if (!this->SearchItem(aIndex, a, m))
			{
				return false;
			}
		}
	}

	return true;
}
//// ----------------------------------------------------------------------------------------------
//
void WinQuestSystem::UserConnect(int aIndex)
{
	LPOBJ lpUser = &gObj[aIndex];

	this->GC_MiniInfo(aIndex);

	for (int a = 0; a < EW_MAX_ACT; a++)
	{
		if (lpUser->WQuestNum[a] >= 0 && lpUser->WQuestStart[a] == TRUE)
		{
			return;
		}
	}
}
//// ----------------------------------------------------------------------------------------------
//
void WinQuestSystem::RewardQuest(int aIndex, int Act)
{
	if (!gObjIsConnectedEx(aIndex))
	{
		return;
	}

	LPOBJ lpUser = &gObj[aIndex];

	int a = Act;
	int n = lpUser->WQuestNum[a];

	if (!this->CheckMission(aIndex, a))
	{
		gLog.AddLog(2, "[WinQuestSystem] RewardQuest ERROR");
		LogAdd(LOG_RED, "reward error");
		return;
	}

	int rewCount = 0;
	int X = 0;
	int Y = 0;

	for (int i = 0; i < EW_MAX_REWARD; i++)
	{
		if (this->ewdata[a][n].RewardType[i] == ewItem)
		{
			int iItemIndex = this->ewdata[a][n].RewardItemIndex[i];
			int iItemType = this->ewdata[a][n].RewardItemType[i];

			ITEM_INFO ItemInfo;

			gItemManager.GetInfo(GET_ITEM(iItemType, iItemIndex), &ItemInfo);

			X += ItemInfo.Width;

			if (Y < ItemInfo.Height)
			{
				Y = ItemInfo.Height;
			}
		}
	}

if (gItemManager.CheckItemInventorySpace(&gObj[aIndex], 4, 4) == 0)
	{
		gNotice.GCNoticeSend(aIndex, 1, 0, 0, 0, 0, 0, "Your inventory is full");
		return;
	}

	int UserMap = lpUser->Map;
	int UserX = lpUser->X;
	int UserY = lpUser->Y;

	int rType = 0;
	int rItemType = 0;
	int rItemIndex = 0;
	int rItemLevel = 0;
	int rItemLuck = 0;
	int rItemOpt = 0;
	int rItemExcl = 0;
	int rCount = 0;

	for (int m = 0; m < EW_MAX_MISSION; m++)
	{
		lpUser->WQuestCount[a][m] = 0;

		if (this->ewdata[a][n].MissionType[m] == Searching)
		{
			this->DeleteItem(aIndex, a, m);
		}
	}

	for (int r = 0; r < EW_MAX_REWARD; r++)
	{
		rType = this->ewdata[a][n].RewardType[r];
		rItemType = this->ewdata[a][n].RewardItemType[r];
		rItemIndex = this->ewdata[a][n].RewardItemIndex[r];
		rItemLevel = this->ewdata[a][n].RewardItemLevel[r];
		rItemLuck = this->ewdata[a][n].RewardItemLuck[r];
		rItemOpt = this->ewdata[a][n].RewardItemOpt[r];
		rItemExcl = this->ewdata[a][n].RewardItemExl[r];
		rCount = this->ewdata[a][n].RewardCount[r];

		if (rType == ewZen)
		{
			if (!MAP_RANGE(UserMap))
			{
				return;
			}

			if (lpUser->Money + rCount > MAX_MONEY)
			{
				lpUser->Money = MAX_MONEY;
			}
			else
			{
				lpUser->Money += rCount;
			}

			GCMoneySend(lpUser->Index, lpUser->Money);
		}
		if (rType == ewFreePoint)
		{
			lpUser->LevelUpPoint += rCount;

			gObjectManager.CharacterCalcAttribute(lpUser->Index);

			GCNewCharacterInfoSend(lpUser);

			GDCharacterInfoSaveSend(lpUser->Index);
		}

		if (rType == ewItem)
		{
			int level, skill, luck, option, exc, set, socket;

			BYTE ItemSocketOption[MAX_SOCKET_OPTION] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

			ITEM_INFO TargetItem;
			gItemManager.GetInfo(GET_ITEM(rItemType, rItemIndex), &TargetItem);

			level = rItemLevel;
			skill = TargetItem.Skill;
			luck = rItemLuck;
			option = rItemOpt;
			exc = rItemExcl;
			set = 0;
			socket = 0;

			for (int n = 0; n < socket && socket <= MAX_SOCKET_OPTION; n++)
			{
				ItemSocketOption[n] = 0xFF;
			}

			for (int d = 0; d < rCount; d++)
			{
				GDCreateItemSend(aIndex, 0xEB, 0, 0, GET_ITEM(rItemType, rItemIndex), level, 0, skill, luck, option, -1, exc, set, 0, 0, ItemSocketOption, 0xFF, 0);
			}
		}
		if (rType == ewBonus)
		{
			gCashShop.GDCashShopAddPointSaveSend(aIndex, 0, +(rCount), 0, 0, 0);
		}

		LPOBJ lpObj = &gObj[aIndex];

		if (rType == ewBuff)
		{
			gEffectManager.AddEffect(lpObj, 1, rItemType, rCount * 60, 0, 0, 0, 0);
		}
	}

	lpUser->WQuestNum[a]++;
	lpUser->WQuestStart[a] = false;
	this->GC_MainInfo(aIndex, true);
}
//// ----------------------------------------------------------------------------------------------
//
bool WinQuestSystem::NewDrop(int aIndexMob, int aIndexUser)
{
	LPOBJ lpUser = &gObj[aIndexUser];
	LPOBJ lpMonster = &gObj[aIndexMob];

	switch (lpMonster->Class)
	{
	case 78:
	case 53:
	case 79:
	case 80:
	case 82:
	case 502:
	case 493:
	case 494:
	case 495:
	case 496:
	case 497:
	case 498:
	case 499:
	case 500:
	case 501:
	{
		return false;
	}
	break;
	}

	for (int i = 0; i < this->iDropLoaded; i++)
	{
		int a = this->m_Drop[i].iAct;

		if (a < 0 || a >= EW_MAX_ACT)
		{
			continue;
		}

		if (lpUser->WQuestNum[a] >= this->m_Drop[i].iNeedQuest)
		{
			if (lpMonster->Level >= this->m_Drop[i].MonsterMinLevel && lpMonster->Level <= this->m_Drop[i].MonsterMaxLevel)
			{
				if (lpMonster->Map == this->m_Drop[i].MonsterMap || this->m_Drop[i].MonsterMap == -1)
				{
					if (rand() % 10000 < this->m_Drop[i].ItemDropRate)
					{
						int iLuck = 0;
						int iSkill = 0;
						int iOption = 0;
						int iLevel = 0;

						// ----
						if (this->m_Drop[i].ItemMaxLevel == this->m_Drop[i].ItemMinLevel)
						{
							iLevel = this->m_Drop[i].ItemMinLevel;
						}
						else
						{
							iLevel = this->m_Drop[i].ItemMinLevel + (rand() % (this->m_Drop[i].ItemMaxLevel - this->m_Drop[i].ItemMinLevel + 1));
						}

						// ----
						if (this->m_Drop[i].ItemLuck == 1)
						{
							if (rand() % 100 < 50)
							{
								iLuck = 1;
							}
						}
						// ----
						if (this->m_Drop[i].ItemSkill == 1)
						{
							if (rand() % 100 < 50)
							{
								iSkill = 1;
							}
						}
						// ----
						if (this->m_Drop[i].ItemMaxOption != 0)
						{
							if (rand() % 100 < 50)
							{
								iOption = rand() % this->m_Drop[i].ItemMaxOption + 1;
							}
						}

						GDCreateItemSend(lpUser->Index, lpMonster->Map, (BYTE)lpMonster->X, (BYTE)lpMonster->Y, GET_ITEM(this->m_Drop[i].ItemType, this->m_Drop[i].ItemIndex), iLevel, this->m_Drop[i].ItemDur, iOption, iLuck, iSkill, gObjMonsterGetTopHitDamageUser(lpMonster), this->m_Drop[i].ItemExcellent, 0, 0, 0, 0, 0xFF, 0);

						return true;
					}
				}
			}
		}
	}

	return false;
}
//// ----------------------------------------------------------------------------------------------
//
void WinQuestSystem::SaveQuest(int aIndex, LPBYTE buf)
{
	return;
	LPOBJ lpUser = &gObj[aIndex];

	int n = 0;
	BYTE Start = 0;
	WORD Number = 0;
	WORD Count = 0;

	for (int a = 0; a < EW_MAX_ACT; a++)
	{
		Start = lpUser->WQuestStart[a];
		buf[n] = Start;
		n++;
		WORD Number = lpUser->WQuestNum[a];
		buf[n] = SET_NUMBERHB(Number);
		n++;
		buf[n] = SET_NUMBERLB(Number);
		n++;
		for (int m = 0; m < EW_MAX_MISSION; m++)
		{
			Count = lpUser->WQuestCount[a][m];
			buf[n] = SET_NUMBERHB(Count);
			n++;
			buf[n] = SET_NUMBERLB(Count);
			n++;
		}
	}
}
//// ----------------------------------------------------------------------------------------------
//
void WinQuestSystem::LoadQuest(int aIndex, LPBYTE buf)
{
	return;
	LPOBJ lpUser = &gObj[aIndex];
	int n = 0;

	for (int a = 0; a < EW_MAX_ACT; a++)
	{
		lpUser->WQuestStart[a] = buf[n];
		n++;
		lpUser->WQuestNum[a] = MAKE_NUMBERW(buf[n], buf[n + 1]);
		n += 2;
		for (int m = 0; m < EW_MAX_MISSION; m++)
		{
			lpUser->WQuestCount[a][m] = MAKE_NUMBERW(buf[n], buf[n + 1]);
			n += 2;
		}
	}

}
//// ----------------------------------------------------------------------------------------------
#endif