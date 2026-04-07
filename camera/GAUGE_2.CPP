//		Gauge_2.cpp		(c) T & R (WA) ş „®­¥æª, 19970

#include		"Gauge_2.hpp"
#include		"Gauge_2.inl"

#include		"Res_Out.hpp"
#include		"Points.hpp"

//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  public-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

clsGauge2::
~clsGauge2 ()
{
}


void	clsGauge2::
SetCur (long _Val)
{
	Val = _Val;
	clsVisiGauge::SetCur (_Val);
}

void	clsGauge2::
ReDraw (sResOut const &Resource)
{
	tWinCoord			Base (Resource.Targ.Base);

		Val.ReDraw (Resource);
		Base.x += LenD + 1;

		clsVisiGauge::ReDraw (sResOut (Resource.Dev,
																	 tTarget (Base, Resource.Targ.Area)));
}

//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  protected-¬¥â®¤ë  ³ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´  private-¬¥â®¤ë  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿

#ifdef		__DEBUG
	char const *	clsGauge2::
	NameOf () const
	{
		return ClassN;
	}

	//ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ  pure virtual function  ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ
	#pragma		warn		-rvl

	//	FatalError ("%s%s %s", ClassN, NameOf (), PureV);

	#pragma		warn		+rvl
#endif		__DEBUG
