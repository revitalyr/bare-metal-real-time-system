//		Fin_Auto.cpp		(c) T & R (WA) ş „®­¥æª, 19970

#include		"Fin_Auto.hpp"
#include		"Fin_Auto.inl"

//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  public-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
clsFinitAuto::
clsFinitAuto (uint QntState, uint QntCmd, sJump const *Jumps,
							tState FirstState)
{
	sJump const *	s = Jumps;

		PreAct = PostAct = NULL;						PreTie = PostTie = NULL;
		State = FirstState;									JumpTbl.ReSize (QntState);

		for (uint i = 0; i < JumpTbl.GetDim (); i++)
		{
			sRowToAction	&	Row = JumpTbl [i];

			Row.ReSize (QntCmd);
			for (uint j = 0; j < Row.GetDim (); j++)
				Row [j] = *s++;
		}
}

clsFinitAuto::
~clsFinitAuto ()
{
}

void	clsFinitAuto::
SetDemon (eNoteMode Style, fDemon *Demon, void *Tie)
{
		switch ( Style )
		{
			case	PRE_ACTION:		PreAct = Demon;			PreTie = Tie;			break;
			case	POST_ACTION:	PostAct = Demon;		PostTie = Tie;			break;
			default:
			{	ROOT_STUB3 ("SetDemon (Style %d ???, Demon %p, Tie %p)", Style, Demon, Tie);	}
		}
}

clsFinitAuto::tState	clsFinitAuto::
Jump (uint Cmd)
{
		ROOT_ASSERT3 (State >= JumpTbl.GetDim (), "Jump (Cmd %d) State %d ??? - total %d", Cmd, State, JumpTbl.GetDim ());

		if ( State < JumpTbl.GetDim () )
		{
			sRowToAction	&	Row = JumpTbl [State];

			ROOT_ASSERT3 (Cmd >= Row.GetDim (), "Jump (Cmd %d ??? - total %d) State %d", Cmd, Row.GetDim (), State);

			if ( Cmd < Row.GetDim () )
			{
				fAction		*	Act;
				sNode			&	Node = Row [Cmd];
				tState			Next = Node.NextState;
//				void			* Tie = Item.Tie;
				Boolean			Ok = TRUE;

				Ok = Ok AND (NOT PreAct						OR
										 PreAct (PRE_ACTION, State, &Next, Cmd, PreTie));
				Ok = Ok AND (NOT (Act = Node.Act) OR
										 Act (State, Next, Cmd, Node.ActTie));
				Ok = Ok AND (NOT PostAct					OR
										 PostAct (POST_ACTION, State, &Next, Cmd, PostTie));

				if ( Ok )		State = Next;
			}
		}

		return State;
}

//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  protected-¬¥â®¤ë  ³ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

clsFinitAuto::sRowToAction::
~sRowToAction ()
{
}

clsFinitAuto::sStateToRow::
~sStateToRow ()
{
}
//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  private-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

#ifdef		__DEBUG
	char const *	clsFinitAuto::
	NameOf () const
	{
		return ClassN;
	}

	char const *	clsFinitAuto::sNode::
	NameOf () const
	{
		LOCAL		char		ClassN [] = "clsFinitAuto::sNode::";
		return ClassN;
	}

	char const *	clsFinitAuto::sRowToAction::
	NameOf () const
	{
		LOCAL		char		ClassN [] = "clsFinitAuto::sRowToAction::";
		return ClassN;
	}

	char const *	clsFinitAuto::sStateToRow::
	NameOf () const
	{
		LOCAL		char		ClassN [] = "clsFinitAuto::sStateToRow::";
		return ClassN;
	}

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ  pure virtual function  ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ
	#pragma		warn		-rvl

	//	FatalError ("%s%s %s", ClassN, NameOf (), PureV);

	#pragma		warn		+rvl
#endif		__DEBUG
