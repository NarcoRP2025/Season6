#pragma once

#define WIN32_LEAN_AND_MEAN

#define _WIN32_WINNT _WIN32_WINNT_WINXP

#define GAMESERVER_STATUS "STANDBY MODE"

#define GAMESERVER_STATUS_MODE "ACTIVE MODE"

#define ISPREMIUN 1

#define HWID_VPS "687997F2-A86C0F95-F45B3BB2-9F45D8E7"

#define CheckLicHWID 1 //Check License

//extern int Conectar;

#define GAMESERVER_NOMBRE 1

#if(GAMESERVER_NOMBRE == 0)
	#define GAMESERVER_CLIENT "..:Betell Host-Free:.."
#elif(GAMESERVER_NOMBRE == 1)
	#define GAMESERVER_CLIENT "..:Betell Host-Premium:.."
#else
#define GAMESERVER_CLIENT "..:Betell Host-Free:.."
#endif

#define UPDATE_GAMING 10
#define GAMESERVER_CLIENTE_UPDATE 17
#define GAMESERVER_CLIENTE_PREMIUM 0


#if(GAMESERVER_TYPE==0)
#define GAMESERVER_VERSION "GS"
#else
#define GAMESERVER_VERSION "GSCS"
#endif

#ifndef GAMESERVER_TYPE
#define GAMESERVER_TYPE 0
#endif

#ifndef GAMESERVER_EXTRA
#define GAMESERVER_EXTRA 1
#endif

#ifndef GAMESERVER_UPDATE
#define GAMESERVER_UPDATE 803
#endif

#if(GAMESERVER_UPDATE==401)
#define GAMESERVER_SEASON "SEASON 4"
#endif

#if(GAMESERVER_UPDATE==603)
#define GAMESERVER_SEASON "SEASON 6"

#if(GAMESERVER_UPDATE==803)
#define GAMESERVER_SEASON "SEASON 8"
#endif
#endif
#define VERSION "1.0.0.0"
#ifndef GAMESERVER_LANGUAGE
#define GAMESERVER_LANGUAGE 1
#endif

#ifndef PROTECT_STATE
#define PROTECT_STATE 1
#endif

#ifndef ENCRYPT_STATE
#define ENCRYPT_STATE 1
#endif

#if(PROTECT_STATE==1)
#define GAMESERVER_NAME "Premium"
#else
#define GAMESERVER_NAME "Cambiar el De Arriba"
#endif
#define THANMA           1 // ON

#define MOCNAP           1 // ON

#define RANKINGGOC  					0

#define RANKING_NEW 					1

#define HIDE_HDC						0

#define TAT_1							0

#define FIXEPSOCKET						1

//=============================================================================================>
#define CUSTOM_PET						1

#define OFFLINE_MODE					1

#define PC_POINT						2

#define PARTYSEARCH          			1

#define GuardMessage 					1

#define DANHHIEU_NEW					1

#define TULUYEN_NEW						1

#define OFFLINE_MODE_NEW        1 // ON

#define GHRS_TOP1_NEW					1 // ON 

#define	FIX_DUPE_DUEL					1 

#define FIX_DAME_SOI_HK					1 

#define CHANGE_FIX_POINT				0 

#define FIX_TELE_KHONG_DUNG_SKILL		1 

#define FIX_CHOANG_MUI_TEN_BANG			1 

#define FIX_ELF_KHONG_MAT_TEN			1 

#define DROP_ITEMBAG					1 

#define TAT_NHIEM_VU_ELF_BUFFER			1 

#define POST_HIEN_SUB					1 

#define CHECK_ELF_BUFF_KHONG_QUA_2_LAN	1 

#define PARTYSETPASS					1 

#define	CUSTOM_MIX_WING_CUSTOM			1 

#define	CUSTOM_MIX_WING_SEASON13		1 

#define	CUSTOM_MIX_WING_SEASON8			1 

#define	CUSTOM_MIX_WING_VIP				1 

#define	CUSTOM_MIX_PET_CAP2				1 

#define	CUSTOM_MIX_PET_CAP3				1 

#define	CUSTOM_MIX_PET_CAP4				1 

#define	CUSTOM_MIX_PET_CAP5				1 

#define	CUSTOM_MIX_PET_CAP6				1 

#define	CUSTOM_MIX_PET_CAP7				1 

#define	CUSTOM_MIX_PET_CAP8				1 

#define	CUSTOM_MIX_PET_CAP9				1 

#define	CUSTOM_MIX_PET_CAP10		    1 

#define	CUSTOM_MIX_PET_CAP11		    1 

#define SOIITEM							1 

#define	MEMBER_ONLINE				    1 

#define VONGQUAY_NEW                    1 

#define NGAN_HANG_NGOC                  1 

#define BUFF_VUKHI_ICON					1 

#define BUFF_SET_ICON     				1 

#define CHIEN_TRUONG_CO					1 

#define BOSS_GUILD						0 

#define NEWBOSSGUILD					0 

#define SKY_EVENT						1 

#define	FixDupeItem  					1 

#define	MOVE_ITEM  						1 

#define BUY_TINH_NANG_NEW				1 

#define CHECK_USER						1 

#define CTCMINI							1 

#define MOVETAP 						1 

#define TEAMVSTEAM						1 

#define HONCHIENCLASS					1 

#define FIXVT   						1 

#define Fix_Dupe						1

#define ANTIHACKGS						1

#define SACHTHUOCTINH_NEW				1 

#define EVENT_MAPBAOTIEU   				1

#define Delay_Skill_Custom				0	//CustomAttackDelay Custom.ini ( 1: Custom | 0: Gốc )
//=============================================================================================>
#define HAISLOTRING      1 // ON

#define USE_FAKE_ONLINE						TRUE



#define FLAG					1

#define CHONPHEDOILAP		1

#define WINDOWS_QUEST        1
#define MULTICHARACTER		        1
//=============================================================================================>
//-- Need All Types
#define PG_CUSTOM			 1
#define ALLBOTSSTRUC		 1

#define BOT_BUFFER			 1

#ifndef BOTHUMUADORAC
#define BOTHUMUADORAC		 1

#ifndef BOTCONGHUONG
#define BOTCONGHUONG		1
#endif
#endif

#ifndef BOT_STATUE
#define BOT_STATUE 1
#endif

#define BOT_STORE            1

#define BOT_ONLINE           1

#define BOT_ATTACK   		 1


#ifndef OANTUTI
#define OANTUTI 1
#endif

#define B_HON_HOAN	1
#define B_BUFF_PHE	1
#define CUSTOM_EVENTBOSS_BB	1
#define EVENT_END_LESS    1

#define FLAG_SKIN							1
//=============================================================================================>



#include <windows.h>
#include <winsock2.h>
#include <mswSock.h>
#include <commctrl.h>
#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <map>
#include <vector>
#include <queue>
#include <random>
#include <Rpc.h>
#include <algorithm>
#include <string>
#include <atltime.h>
#include <dbghelp.h>
#include <Psapi.h>
#include "pugixml.hpp"

#pragma comment(lib,"ws2_32.lib")
#pragma comment(lib,"Rpcrt4.lib")
#pragma comment(lib,"dbghelp.lib")
#pragma comment(lib,"Psapi.lib")

#if(GAMESERVER_UPDATE>=701)
#if(NDEBUG==0)
#pragma comment(lib,"..\\..\\Util\\cryptopp\\Debug\\cryptlib.lib")
#else
#pragma comment(lib,"..\\..\\Util\\cryptopp\\Release\\cryptlib.lib")
#endif
#pragma comment(lib,"..\\..\\Util\\mapm\\mapm.lib")
#endif

typedef char chr;

typedef float flt;

typedef short shrt;

typedef unsigned __int64 QWORD;
