//		Tmr_SR.cpp		(c) T & R (WA) ş „®­¥æª, 19940

#include		"Tmr_SR.hpp"
#include		"Tmr_SR.inl"

//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  public-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿


//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  protected-¬¥â®¤ë  ³ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  private-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

#ifdef		__DEBUG
	char const *	clsTmrSR::
	NameOf () const
	{
		return ClassN;
	}

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ  pure virtual function  ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ
	#pragma		warn		-rvl

		Boolean	clsTmrSR::
		Action (clsTimeServ::tTime CurTime)
		{
			clsIntServ::FatalError ("%sAction (CurTime %ld) %s", NameOf (), CurTime, PureV);
		}

	#pragma		warn		+rvl
#endif		__DEBUG
