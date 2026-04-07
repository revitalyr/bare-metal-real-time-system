//		FIN_AUTO.inl		(c) T & R (WA) ş „®­¥æª, 19970

#ifndef		__FIN_AUTO_INL
	#define		__FIN_AUTO_INL

	#ifndef		__FIN_AUTO
		#include		"FIN_AUTO.hpp"
	#endif

	#ifdef		__DEBUG
		#define		__D_FILE
		LOCAL	char			ClassN [] = "clsFinitAuto::";
/*
														NotR   [] = " - ­¥ à¥ «¨§®¢ ­®",
														PureV  [] = " ¡áâà ªâ­ë© ¬¥â®¤";
*/
		#ifndef		__LIBS
			#include		"Libs.hpp"
		#endif

		#define		inline
	#endif

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  public-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
	inline	clsFinitAuto::tState	clsFinitAuto::
	GetState () const
	{
		return State;
	}

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  protected-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  private-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

	inline	clsFinitAuto::sNode::
	sNode ()
	{
		memset (this, NIL, sizeof (*this));
	}

	inline	clsFinitAuto::sNode::
	sNode (sJump const &Jump)
	{
		Act = Jump.Act;											ActTie = Jump.Tie;
		NextState = Jump.NextState;
	}

	inline	clsFinitAuto::sRowToAction::
	sRowToAction ()
							 : clsVectPA <sNode> ()
	{
	}

	inline	clsFinitAuto::sStateToRow::
	sStateToRow ()
							 : clsVectPA <sRowToAction> ()
	{
	}

	#ifdef		__DEBUG
		#undef		inline
	#endif		//__DEBUG
#endif		//__FIN_AUTO_INL