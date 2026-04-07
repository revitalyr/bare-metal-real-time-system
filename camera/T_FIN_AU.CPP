//		T_Fin_Auto.cpp		(c) T & R (WA) ■ Донецк, 19970
//
//		Конечный автомат
//

#define		__TIMED
#include		"Main.hpp"

#include		"Fin_Auto.hpp"

enum		eCmd
{
	CMD_0, CMD_1, CMD_2, CMD_3, CMD_QNT
};

enum		eState
{
	S_0, S_1, S_2, S_QNT
};


static	char const *
ModeName (clsFinitAuto::eNoteMode NoteMode)
{
		switch ( NoteMode )
		{
			case	clsFinitAuto::PRE_ACTION:		return "PRE_ACTION";
//			case	clsFinitAuto::ACTION:				return "ACTION";
			case	clsFinitAuto::POST_ACTION:	return "POST_ACTION";
		}

		return "Unknown NoteMode";
}


static	Boolean
Action00 (clsFinitAuto::tState OldState, clsFinitAuto::tState NextState,
					uint Cmd, void *Tie)
{
	PutMsg ("\nAction00 OldState %d, NextState %d, Cmd %d, Tie %p)",
					OldState, NextState, Cmd, Tie);

	return TRUE;
}

static	Boolean
Action01 (clsFinitAuto::tState OldState, clsFinitAuto::tState NextState,
					uint Cmd, void *Tie)
{
	PutMsg ("\nAction01 OldState %d, NextState %d, Cmd %d, Tie %p)",
					OldState, NextState, Cmd, Tie);

	return TRUE;
}

static	Boolean
Action02 (clsFinitAuto::tState OldState, clsFinitAuto::tState NextState,
					uint Cmd, void *Tie)
{
	PutMsg ("\nAction02 OldState %d, NextState %d, Cmd %d, Tie %p)",
					OldState, NextState, Cmd, Tie);

	return TRUE;
}

/*
static	Boolean
Action03 (clsFinitAuto::tState OldState, clsFinitAuto::tState NextState,
					uint Cmd, void *Tie)
{
	PutMsg ("\nAction03 OldState %d, NextState %d, Cmd %d, Tie %p)",
					OldState, NextState, Cmd, Tie);

	return TRUE;
}
*/

static	Boolean
Action10 (clsFinitAuto::tState OldState, clsFinitAuto::tState NextState,
					uint Cmd, void *Tie)
{
	PutMsg ("\nAction10 OldState %d, NextState %d, Cmd %d, Tie %p)",
					OldState, NextState, Cmd, Tie);

	return TRUE;
}

static	Boolean
Action11 (clsFinitAuto::tState OldState, clsFinitAuto::tState NextState,
					uint Cmd, void *Tie)
{
	PutMsg ("\nAction11 OldState %d, NextState %d, Cmd %d, Tie %p)",
					OldState, NextState, Cmd, Tie);

	return TRUE;
}

static	Boolean
Action12 (clsFinitAuto::tState OldState, clsFinitAuto::tState NextState,
					uint Cmd, void *Tie)
{
	PutMsg ("\nAction12 OldState %d, NextState %d, Cmd %d, Tie %p)",
					OldState, NextState, Cmd, Tie);

	return TRUE;
}

static	Boolean
Action20 (clsFinitAuto::tState OldState, clsFinitAuto::tState NextState,
					uint Cmd, void *Tie)
{
	PutMsg ("\nAction20 OldState %d, NextState %d, Cmd %d, Tie %p)",
					OldState, NextState, Cmd, Tie);

	return TRUE;
}

static	Boolean
Action21 (clsFinitAuto::tState OldState, clsFinitAuto::tState NextState,
					uint Cmd, void *Tie)
{
	PutMsg ("\nAction21 OldState %d, NextState %d, Cmd %d, Tie %p)",
					OldState, NextState, Cmd, Tie);

	return TRUE;
}

/*
static	Boolean
Action22 (clsFinitAuto::tState OldState, clsFinitAuto::tState NextState,
					uint Cmd, void *Tie)
{
	PutMsg ("\nAction22 OldState %d, NextState %d, Cmd %d, Tie %p)",
					OldState, NextState, Cmd, Tie);

	return TRUE;
}
*/

static	Boolean
Action23 (clsFinitAuto::tState OldState, clsFinitAuto::tState NextState,
					uint Cmd, void *Tie)
{
	PutMsg ("\nAction23 OldState %d, NextState %d, Cmd %d, Tie %p)",
					OldState, NextState, Cmd, Tie);

	return TRUE;
}

static	Boolean
Demon (clsFinitAuto::eNoteMode Mode, clsFinitAuto::tState OldState,
			clsFinitAuto::tState *NextState, uint Cmd, void *Tie)
{
	Boolean								Ok = Boolean (random (2));
	clsFinitAuto::tState	NewState = Ok AND random (2) ? random (S_QNT)
																										 : *NextState;

		PutMsg ("\n%-11.11s %5.5s OldState %d, NextState %d -> %d, Cmd %d, Tie %p)",
						ModeName (Mode), BoolStr (Ok), OldState, *NextState, NewState, Cmd, Tie);

		*NextState = NewState;

		return Ok;
}

clsFinitAuto::sJump			JumpTbl [S_QNT] [CMD_QNT] =
{
	{	//	S_0
		{Action00,	S_0},
		{Action01,	S_1},
		{Action02,	S_2},
		{NULL,			FINAL_STATE}
	},
	{	//	S_1
		{Action10,	S_0},
		{Action11,	S_1},
		{Action12,	S_2},
		{NULL,			FINAL_STATE}
	},
	{	//	S_2
		{Action20,	S_0},
		{Action21, 	S_1},
		{NULL, 			S_2},
		{Action23, 	FINAL_STATE}
	},
};

int
main (/*uint QntArgs, char const *Args []*/)
{
	uint					RetCode = 0;
	uint					State = random (S_QNT);
	clsFinitAuto  FinitAuto (S_QNT, CMD_QNT, &JumpTbl [0] [0], State);

		FinitAuto.SetDemon (clsFinitAuto::PRE_ACTION, Demon, NULL);
		FinitAuto.SetDemon (clsFinitAuto::POST_ACTION, Demon, NULL);

		while ( FinitAuto.Jump (random (CMD_QNT)) != FINAL_STATE )
		{
			PutMsg ("\n  State = %d", FinitAuto.GetState ());					Wait ();
		}

		return RetCode;
}