#pragma once
/////////////////////////
#define JOA_ATTEND 0   // 참석여부
#define JOA_SEX 1   //  남여
#define JOA_PLAYING 2   //게임중
////////////////////////
#define MALE 1
#define FEMALE 0

#define SEL_DIRECT 0
#define BEFORE_MONTH 1
#define TOP_GRADE 2
#define NONE_GAME 3

#define MAX_PLAYER 10
typedef struct tag_NAME_TT_LEAGUE
{
	short league[MAX_PLAYER][MAX_PLAYER];
}TT_LEAGUE;

typedef struct tag_NAME_TT_GAME
{
	unsigned int	Game_No;			// Entity type
	unsigned int	My_ID,Partner_ID;			// Entity type
	unsigned short Mode; // 단식,복식,단체단식 단체복식
	unsigned short Lebel; //1,2,....회전
	unsigned short Grade;
	unsigned short Score; // 0-4; 승점 5-8 패
	unsigned short no_Team; //리그팀번호
	double RateWin;
} NAME_TT_GAME, *PNAME_TT_GAME;

typedef struct tag_NAME_TT_GAME_GROUP
{
	unsigned short no_Team; //리그팀수
	unsigned int	Game_No;			// Entity type
	unsigned short Year;
	unsigned short Month,Day;
	unsigned short Type; // 정기전,이벤트
	unsigned short Player_List_ID[20][MAX_PLAYER];
	short grade;
	TCHAR Title[128];   // 회사명
} NAME_TT_GAME_GROUP, *PNAME_TT_GAME_GROUP;

typedef struct tag_NAME_TT
{
	unsigned int	ID;			// Entity type
	unsigned int	License,attend;			// Entity type
	unsigned short Year;
	unsigned short Month,Day;
	short Grade;
	TCHAR name[6];   // 회사명
	TCHAR name_club[16];   // 회사명
	TCHAR mobile[16];   // 회사명
} NAME_TT, *PNAME_TT;


// CJoaList 명령 대상입니다.

class CJoaList : public CObject
{
public:
	CJoaList();
	virtual ~CJoaList();

public:
	NAME_TT m_Namestr;
	CPtrList m_Name;
	CPtrList m_Game;
	CPtrList m_Game_Group;

public:
	NAME_TT * GetID(int id);
	NAME_TT * GetID_NAME(LPCTSTR  * pStr);
	void SetSex(int id,int sex);
	void SetSex(NAME_TT *pData ,int sex);
	void SetAttend(NAME_TT *pData ,int sex);
	BOOL IsPlaying(NAME_TT* pData);
	void SetPlaying(NAME_TT * pData,BOOL bAtt);
	BOOL IsAttend(int id);
	BOOL IsAttend(NAME_TT* pData);
	BOOL GetSex(int id);
	int GetNoSex(int sex); // 0 = female, 1 = male
	CString GetSexName(NAME_TT* pData);
	void ReadName();
	void WriteData();
	int Find_Grade(int grade);
	int Find_Grade_Name(int grade,CPtrArray * parr);
	void RemoveAll();
	void FillterPlayer(int method,CPtrArray * parr);
	NAME_TT_GAME_GROUP *  Regist_Group(int method,int nPlayer,CPtrArray * pAr);
	void SaveLeague(NAME_TT_GAME_GROUP * group);
	int GetLeagueCount(){return m_Game_Group.GetCount();}
	NAME_TT_GAME_GROUP * FindLeague(int year,int month,int day);
};


